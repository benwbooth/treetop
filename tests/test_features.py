#!/usr/bin/env python3
"""End-to-end feature test suite for treetop (CLI + retained BenUI via UIPROBE_SCRIPT)."""

import json
import os
import stat
import subprocess
import sys
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
BIN_CANDIDATES = [
    REPO_ROOT / "out" / "treetop",
    Path.home() / ".local" / "bin" / "treetop",
]


def find_binary() -> Path:
    for cand in BIN_CANDIDATES:
        if cand.exists() and os.access(cand, os.X_OK):
            return cand
    raise FileNotFoundError(f"treetop binary not found in {BIN_CANDIDATES}")


def make_env(tmp_root: Path, extra: dict[str, str] | None = None) -> dict[str, str]:
    env = os.environ.copy()
    for drop in ("UIPROBE_SCRIPT", "UIPROBE_OUT", "BENUI_SCREENSHOT", "BENUI_TEST_SCALE"):
        env.pop(drop, None)
    for key, sub in (
        ("XDG_CONFIG_HOME", "cfg"),
        ("XDG_DATA_HOME", "data"),
        ("XDG_CACHE_HOME", "cache"),
        ("XDG_STATE_HOME", "state"),
    ):
        d = tmp_root / sub
        d.mkdir(parents=True, exist_ok=True)
        env[key] = str(d)
    env["BEN_NO_CRASH_UI"] = "1"
    env["BEN_UI_PERF"] = "1"
    env["BENUI_WIDTH"] = "1280"
    env["BENUI_HEIGHT"] = "860"
    if extra:
        env.update(extra)
    return env


def walk_nodes(node: dict, acc: list[dict]) -> None:
    acc.append(node)
    for child in node.get("c", []):
        walk_nodes(child, acc)


def load_dump(out_dir: Path, name: str) -> tuple[list[dict], list[dict]]:
    p = out_dir / f"{name}.json"
    if not p.exists():
        return [], []
    windows = json.loads(p.read_text(encoding="utf-8"))
    nodes: list[dict] = []
    if windows and "root" in windows[0]:
        walk_nodes(windows[0]["root"], nodes)
    return windows, nodes


def load_clickables(out_dir: Path, name: str) -> list[dict]:
    p = out_dir / f"{name}.json"
    if not p.exists():
        return []
    return json.loads(p.read_text(encoding="utf-8"))


def all_texts(nodes: list[dict]) -> list[str]:
    return [n["text"] for n in nodes if isinstance(n.get("text"), str) and n["text"]]


def find_node(nodes: list[dict], *, node_id: str | None = None, node_type: str | None = None) -> dict | None:
    for n in nodes:
        if node_id is not None and n.get("id") != node_id:
            continue
        if node_type is not None and n.get("t") != node_type:
            continue
        return n
    return None


def list_text_items(nodes: list[dict]) -> list[str]:
    lv = find_node(nodes, node_id="list", node_type="ListView")
    if not lv:
        return []
    sub: list[dict] = []
    walk_nodes(lv, sub)
    return [n["text"] for n in sub if n.get("t") == "Text" and n.get("text")]


def run_uiprobe(binary: Path, tmp_root: Path, run_name: str, lines: list[str], timeout: int = 120) -> tuple[int, Path, str]:
    run_dir = tmp_root / f"probe_{run_name}"
    out_dir = run_dir / "out"
    out_dir.mkdir(parents=True, exist_ok=True)
    script_path = run_dir / "script.txt"
    script_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    env = make_env(
        tmp_root,
        {
            "UIPROBE_SCRIPT": str(script_path),
            "UIPROBE_OUT": str(out_dir),
        },
    )
    proc = subprocess.run(
        [str(binary)],
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        timeout=timeout,
    )
    return proc.returncode, out_dir, proc.stderr


def main() -> int:
    binary = find_binary()
    results: list[tuple[str, bool, str]] = []

    def record(name: str, ok: bool, detail: str) -> None:
        results.append((name, ok, detail))
        tag = "PASS" if ok else "FAIL"
        print(f"[{tag}] {name}: {detail}")

    with tempfile.TemporaryDirectory(prefix="treetop_features_") as tmp_str:
        tmp_root = Path(tmp_str)
        base_env = make_env(tmp_root)

        # 1. CLI --help
        try:
            r = subprocess.run([str(binary), "--help"], env=base_env, capture_output=True, text=True, timeout=15)
            out = r.stdout + r.stderr
            ok = (
                r.returncode == 0
                and "treetop [--hidden] [--toggle]" in out
                and "--hidden" in out
                and "--toggle" in out
            )
            record("CLI --help", ok, f"rc={r.returncode}, len={len(out)}")
        except Exception as exc:
            record("CLI --help", False, str(exc))

        # 2. CLI --inspect 1
        try:
            r = subprocess.run([str(binary), "--inspect", "1"], env=base_env, capture_output=True, text=True, timeout=15)
            parsed = json.loads(r.stdout) if r.returncode == 0 and r.stdout.strip() else {}
            ok = r.returncode == 0 and isinstance(parsed, dict) and "environ" in parsed and "files" in parsed
            record("CLI --inspect 1", ok, f"rc={r.returncode}, keys={sorted(parsed.keys())[:8]}")
        except Exception as exc:
            record("CLI --inspect 1", False, str(exc))

        # 3. CLI --self-test
        try:
            r = subprocess.run([str(binary), "--self-test"], env=base_env, capture_output=True, text=True, timeout=30)
            out = r.stdout + r.stderr
            ok = (
                r.returncode == 0
                and "CPU " in out
                and "MEM " in out
                and "Disk R " in out
                and "processes in " in out
                and "rows" in out
            )
            summary_line = [ln for ln in out.splitlines() if "processes in" in ln]
            record("CLI --self-test", ok, f"rc={r.returncode}, {summary_line[0] if summary_line else out[:80]}")
        except Exception as exc:
            record("CLI --self-test", False, str(exc))

        # Pass 1: Discover live UI structure, resources, clickables, and menu coordinates
        rc1, out1, err1 = run_uiprobe(
            binary,
            tmp_root,
            "discover",
            [
                "wait 600",
                "dump init",
                "clickables init_clickables",
                "shot init",
                "quit",
            ],
        )
        _, init_nodes = load_dump(out1, "init")
        init_clickables = load_clickables(out1, "init_clickables")
        init_shot = out1 / "init.png"

        # 4. Resources section (8 StatCards + 24 CPU core bars)
        stat_cards = [n for n in init_nodes if n.get("t") == "StatCard"]
        core_grid = find_node(init_nodes, node_id="coreGrid")
        core_meters: list[dict] = []
        if core_grid:
            sub: list[dict] = []
            walk_nodes(core_grid, sub)
            core_meters = [n for n in sub if n.get("t") == "Meter"]
        expected_cores = os.cpu_count() or 1
        init_texts = all_texts(init_nodes)
        has_res_header = any("Resources" in t for t in init_texts)
        shot_ok = init_shot.exists() and init_shot.stat().st_size > 1024
        res_ok = (
            rc1 == 0
            and has_res_header
            and len(stat_cards) == 8
            and len(core_meters) == expected_cores
            and shot_ok
        )
        record(
            "Resources section (8 StatCards + CPU core bars)",
            res_ok,
            f"stat_cards={len(stat_cards)}, core_bars={len(core_meters)}/{expected_cores}, shot_bytes={init_shot.stat().st_size if init_shot.exists() else 0}",
        )

        # Locate interactive controls dynamically from init_clickables
        def find_clickable(label: str | None = None, path_contains: str | None = None) -> dict | None:
            for c in init_clickables:
                if label is not None and c.get("label") != label:
                    continue
                if path_contains is not None and path_contains not in c.get("path", ""):
                    continue
                return c
            return None

        menu_btn = find_clickable(label="Menu")
        view_btn = find_clickable(label="Tree  ▾")
        hold_btn = find_clickable(label="Hold")
        filter_box = find_clickable(path_contains="TextField#control")
        win_controls = [c for c in init_clickables if "WindowControls#wc" in c.get("path", "")]
        win_controls.sort(key=lambda c: c["x"])
        close_btn = win_controls[-1] if win_controls else None

        lv_node = find_node(init_nodes, node_id="list", node_type="ListView")
        lv_cx = int(lv_node["x"] + lv_node["w"] / 2) if lv_node else 640
        lv_cy = int(lv_node["y"] + lv_node["h"] / 2) if lv_node else 720

        # Empty draggable toolbar coordinate (between Kernel threads checkbox and right-hand lock/window buttons)
        kernel_cb = find_clickable(label="Kernel threads")
        drag_x = int(kernel_cb["x"] + 150) if kernel_cb else 950
        drag_y = int(kernel_cb["y"]) if kernel_cb else 20

        if not all([menu_btn, view_btn, hold_btn, filter_box, close_btn, lv_node]):
            missing = [
                k
                for k, v in (
                    ("menu_btn", menu_btn),
                    ("view_btn", view_btn),
                    ("hold_btn", hold_btn),
                    ("filter_box", filter_box),
                    ("close_btn", close_btn),
                    ("ListView#list", lv_node),
                )
                if v is None
            ]
            record("Control discovery", False, f"missing controls: {missing}")
        else:
            # Pass 2: Exercise AppMenu, Hold toggle, ProcessTable + Filter typing, Scrolling, Titlebar drag, Close
            rc2, out2, err2 = run_uiprobe(
                binary,
                tmp_root,
                "interactive",
                [
                    "wait 600",
                    "dump s0_init",
                    # AppMenu
                    f"click {menu_btn['x']} {menu_btn['y']}",
                    "wait 200",
                    "dump s1_appmenu",
                    "clickables c1_appmenu",
                    "shot s1_appmenu",
                    "key Escape",
                    "wait 150",
                    # Hold toggle ON
                    f"click {hold_btn['x']} {hold_btn['y']}",
                    "wait 200",
                    "dump s2_held",
                    "clickables c2_held",
                    # Hold toggle OFF
                    f"click {hold_btn['x']} {hold_btn['y']}",
                    "wait 200",
                    "dump s3_unheld",
                    "clickables c3_unheld",
                    # Open View menu (Tree / List / Containers / GPU)
                    f"click {view_btn['x']} {view_btn['y']}",
                    "wait 200",
                    "dump s4_viewmenu",
                    "clickables c4_viewmenu",
                    "key Escape",
                    "wait 150",
                    # Scroll ListView down then back up
                    f"wheel {lv_cx} {lv_cy} -240",
                    "wait 200",
                    "dump s5_scrolled_down",
                    f"wheel {lv_cx} {lv_cy} 240",
                    "wait 200",
                    "dump s5_scrolled_up",
                    # Filter typing
                    f"click {filter_box['x']} {filter_box['y']}",
                    "wait 150",
                    "type systemd",
                    "wait 400",
                    "dump s6_filtered",
                    "shot s6_filtered",
                    "key Escape",
                    "wait 300",
                    "dump s7_cleared",
                    # Titlebar drag
                    f"press {drag_x} {drag_y}",
                    f"move {drag_x + 60} {drag_y + 15}",
                    f"release {drag_x + 60} {drag_y + 15}",
                    "wait 200",
                    "dump s8_after_drag",
                    # Close button
                    f"click {close_btn['x']} {close_btn['y']}",
                    "wait 200",
                    "dump s9_after_close",
                    "quit",
                ],
            )

            _, n0 = load_dump(out2, "s0_init")
            _, n1 = load_dump(out2, "s1_appmenu")
            c1 = load_clickables(out2, "c1_appmenu")
            _, n2 = load_dump(out2, "s2_held")
            c2 = load_clickables(out2, "c2_held")
            _, n3 = load_dump(out2, "s3_unheld")
            c3 = load_clickables(out2, "c3_unheld")
            c4 = load_clickables(out2, "c4_viewmenu")
            _, n5d = load_dump(out2, "s5_scrolled_down")
            _, n5u = load_dump(out2, "s5_scrolled_up")
            _, n6 = load_dump(out2, "s6_filtered")
            _, n7 = load_dump(out2, "s7_cleared")
            _, n8 = load_dump(out2, "s8_after_drag")

            # 5. ProcessTable rows + Filter typing
            init_rows = list_text_items(n0)
            filt_rows = list_text_items(n6)
            clr_rows = list_text_items(n7)
            filt_fields = [n.get("text", "") for n in n6 if n.get("t") in ("TextField", "TextInput")]
            clr_fields = [n.get("text", "") for n in n7 if n.get("t") in ("TextField", "TextInput")]
            filt_ok = (
                rc2 == 0
                and len(init_rows) >= 20
                and "systemd" in filt_fields
                and 0 < len(filt_rows) < len(init_rows)
                and any("systemd" in t.lower() for t in filt_rows)
                and "systemd" not in clr_fields
                and len(clr_rows) > len(filt_rows)
            )
            record(
                "ProcessTable rows + Filter typing",
                filt_ok,
                f"init_texts={len(init_rows)}, filtered={len(filt_rows)}, cleared={len(clr_rows)}, field={filt_fields}",
            )

            # 6. Hold toggle
            held_labels = [c.get("label") for c in c2]
            unheld_labels = [c.get("label") for c in c3]
            held_status = [t for t in all_texts(n2) if "Held:" in t]
            unheld_status = [t for t in all_texts(n3) if "Live again" in t]
            hold_ok = (
                rc2 == 0
                and "Held" in held_labels
                and len(held_status) > 0
                and "Hold" in unheld_labels
                and len(unheld_status) > 0
            )
            record(
                "Hold toggle",
                hold_ok,
                f"on_label={'Held' if 'Held' in held_labels else '?'}, off_label={'Hold' if 'Hold' in unheld_labels else '?'}, status_ok={bool(held_status and unheld_status)}",
            )

            # 7. AppMenu (treetop >, Edit >, View >, Process >, Help >)
            expected_menus = ["treetop", "Edit", "View", "Process", "Help"]
            c1_labels = {c.get("label") for c in c1}
            submenu_nodes = [n for n in n1 if n.get("subMenu") is True]
            appmenu_ok = (
                rc2 == 0
                and all(m in c1_labels for m in expected_menus)
                and len(submenu_nodes) >= 5
            )
            record(
                "AppMenu (treetop/Edit/View/Process/Help)",
                appmenu_ok,
                f"found={[m for m in expected_menus if m in c1_labels]}, subMenu_items={len(submenu_nodes)}",
            )

            # 8. Scrolling (wheel scroll changes contentY)
            lv0 = find_node(n0, node_id="list", node_type="ListView")
            lv_down = find_node(n5d, node_id="list", node_type="ListView")
            lv_up = find_node(n5u, node_id="list", node_type="ListView")
            cy0 = lv0.get("contentY", -1) if lv0 else -1
            cyd = lv_down.get("contentY", -1) if lv_down else -1
            cyu = lv_up.get("contentY", -1) if lv_up else -1
            scroll_ok = rc2 == 0 and cy0 == 0 and cyd > 0 and cyu < cyd
            record(
                "Scrolling (wheel changes contentY)",
                scroll_ok,
                f"init={cy0}, after_down={cyd}, after_up={cyu}",
            )

            # 9. Titlebar drag
            tb_after = find_node(n8, node_type="ToolBar")
            drag_ok = rc2 == 0 and tb_after is not None and len(n8) > 100
            record(
                "Titlebar drag",
                drag_ok,
                f"rc={rc2}, nodes_after_drag={len(n8)}",
            )

            # 10. Tree/List toggle (click ViewMenu -> List, verify button changes to 'List  ▾', then back to 'Tree  ▾')
            list_item = next((c for c in c4 if c.get("label") == "List"), None)
            tree_item = next((c for c in c4 if c.get("label") == "Tree"), None)
            if not list_item or not tree_item:
                record("Tree/List toggle", False, f"ViewMenu items missing: {[c.get('label') for c in c4]}")
            else:
                rc3, out3, err3 = run_uiprobe(
                    binary,
                    tmp_root,
                    "view_toggle",
                    [
                        "wait 600",
                        "clickables c0_tree",
                        f"click {view_btn['x']} {view_btn['y']}",
                        "wait 200",
                        f"click {list_item['x']} {list_item['y']}",
                        "wait 300",
                        "clickables c1_list",
                        "shot s1_list",
                        f"click {view_btn['x']} {view_btn['y']}",
                        "wait 200",
                        f"click {tree_item['x']} {tree_item['y']}",
                        "wait 300",
                        "clickables c2_tree",
                        "quit",
                    ],
                )
                c0_t = load_clickables(out3, "c0_tree")
                c1_l = load_clickables(out3, "c1_list")
                c2_t = load_clickables(out3, "c2_tree")
                l0 = {c.get("label") for c in c0_t}
                l1 = {c.get("label") for c in c1_l}
                l2 = {c.get("label") for c in c2_t}
                toggle_ok = (
                    rc3 == 0
                    and "Tree  ▾" in l0
                    and "Collapse all" in l0
                    and "List  ▾" in l1
                    and "Collapse all" not in l1
                    and "Tree  ▾" in l2
                    and "Collapse all" in l2
                )
                record(
                    "Tree/List toggle",
                    toggle_ok,
                    f"init={'Tree  ▾' in l0}, list={'List  ▾' in l1} (collapse_hidden={'Collapse all' not in l1}), back_to_tree={'Tree  ▾' in l2}",
                )

            # 11. Close (WindowControls close button + Ctrl+Q clean exit)
            rc4, out4, err4 = run_uiprobe(
                binary,
                tmp_root,
                "close",
                [
                    "wait 400",
                    f"click {close_btn['x']} {close_btn['y']}",
                    "wait 200",
                    "key q ctrl",
                    "wait 100",
                    "quit",
                ],
            )
            close_ok = rc2 == 0 and rc4 == 0
            record(
                "Close",
                close_ok,
                f"close_click_rc={rc2}, close_and_quit_rc={rc4}",
            )

    passed = sum(1 for _, ok, _ in results if ok)
    total = len(results)
    print(f"\nSummary: {passed}/{total} feature tests passed")
    return 0 if passed == total else 1


if __name__ == "__main__":
    sys.exit(main())
