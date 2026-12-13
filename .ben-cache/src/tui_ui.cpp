#include "ben_common.hpp"

ben::String tui_ui__render_frame(TuiApp& a, int64_t cols, int64_t rows) {
  BEN_TRACE_FN("tui_ui__render_frame", "src/tui_ui.ben", 12);
  BEN_TRACE_LINE(13);
  auto s = a.snap.sys;
  BEN_TRACE_LINE(14);
  auto n = a.snap.net;
  BEN_TRACE_LINE(15);
  auto out = ben::String("");
  BEN_TRACE_LINE(16);
  int64_t used_lines = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(19);
  auto hold_tag = ben::String("");
  BEN_TRACE_LINE(20);
  if (a.held) {
    hold_tag = ben::String(" [HELD]");
  }
  BEN_TRACE_LINE(22);
  auto title = (ben::String(" treetop (") + ben::to_str(a.cfg.view) + ben::String(")") + ben::to_str(hold_tag) + ben::String("  ·  load ") + ben::to_str(s.load_1) + ben::String(" ") + ben::to_str(s.load_5) + ben::String(" ") + ben::to_str(s.load_15) + ben::String("  ·  up ") + ben::to_str(core_format__uptime_human(s.uptime_secs)) + ben::String("  ·  tasks ") + ben::to_str(a.snap.total_tasks) + ben::String(" (") + ben::to_str(a.snap.running_tasks) + ben::String(" run)"));
  BEN_TRACE_LINE(23);
  out += (ben::to_str(tui_theme__hdr_bg()) + ben::to_str(tui_theme__bold()) + ben::to_str(core_format__pad_right(title, cols)) + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
  BEN_TRACE_LINE(24);
  used_lines += static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(27);
  if (a.cfg.show_resources) {
    auto cpu_sp = tui_widgets__sparkline(a.eng.hist_cpu, static_cast<int64_t>(18LL), static_cast<int64_t>(100LL), tui_theme__green());
    auto mem_sp = tui_widgets__sparkline(a.eng.hist_mem, static_cast<int64_t>(18LL), static_cast<int64_t>(100LL), tui_theme__yellow());
    auto cpu_info = (ben::to_str(s.cpu_pct) + ben::String("% (") + ben::to_str(s.cpu_cores) + ben::String("c)"));
    if ((s.cpu_temp_c > static_cast<int64_t>(0LL))) {
      cpu_info += (ben::String(" ") + ben::to_str(s.cpu_temp_c) + ben::String("°C"));
    }
    out += (ben::String("  ") + ben::to_str(tui_widgets__meter_bar(ben::String("CPU "), s.cpu_pct, static_cast<int64_t>(22LL), tui_theme__green(), cpu_info)) + ben::String("  ") + ben::to_str(cpu_sp) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
    out += (ben::String("  ") + ben::to_str(tui_widgets__meter_bar(ben::String("MEM "), SystemSample__mem_pct(s), static_cast<int64_t>(22LL), tui_theme__yellow(), (ben::to_str(core_format__kib_human(s.mem_used_kib)) + ben::String("/") + ben::to_str(core_format__kib_human(s.mem_total_kib)) + ben::String(" (") + ben::to_str(SystemSample__mem_pct(s)) + ben::String("%)")))) + ben::String("  ") + ben::to_str(mem_sp) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
    used_lines += static_cast<int64_t>(2LL);
    { auto __ben_iter = a.snap.gpus;
    for (const auto& g : __ben_iter) {
      if (g.shown) {
        auto gd = (ben::to_str(g.busy_pct) + ben::String("% VRAM ") + ben::to_str(core_format__bytes_human(g.vram_used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(g.vram_total_bytes)));
        if ((g.temp_c > static_cast<int64_t>(0LL))) {
          gd += (ben::String(" ") + ben::to_str(g.temp_c) + ben::String("°C"));
        }
        if ((g.power_w > static_cast<int64_t>(0LL))) {
          gd += (ben::String(" ") + ben::to_str(g.power_w) + ben::String("W"));
        }
        out += (ben::String("  ") + ben::to_str(tui_widgets__meter_bar(ben::String("GPU "), g.busy_pct, static_cast<int64_t>(22LL), tui_theme__magenta(), gd)) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        used_lines += static_cast<int64_t>(1LL);
      }
    } }
    out += (ben::String("  ") + ben::to_str(tui_theme__cyan()) + ben::String("DISK") + ben::to_str(tui_theme__reset()) + ben::String(" R ") + ben::to_str(core_format__rate_human(s.disk_read_bps)) + ben::String("  W ") + ben::to_str(core_format__rate_human(s.disk_write_bps)) + ben::String("   ") + ben::to_str(tui_theme__blue()) + ben::String("NET") + ben::to_str(tui_theme__reset()) + ben::String(" ↓ ") + ben::to_str(core_format__rate_human(n.rx_bps)) + ben::String("  ↑ ") + ben::to_str(core_format__rate_human(n.tx_bps)) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
    used_lines += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(48);
  if ((a.filter_mode || (!a.filter_text.empty()))) {
    auto cur = ben::String("");
    if (a.filter_mode) {
      cur = ben::String("_");
    }
    out += (ben::String("  ") + ben::to_str(tui_theme__yellow()) + ben::String("Filter:") + ben::to_str(tui_theme__reset()) + ben::String(" ") + ben::to_str(a.filter_text) + ben::to_str(cur) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
    used_lines += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(55);
  a.table_top_row = (used_lines + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(58);
  if (a.show_help) {
    out += (ben::String("\r\n") + ben::to_str(tui_theme__bold()) + ben::String("  treetop TUI Keys") + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
    { auto __ben_iter = ben::RsValue::field_or_lines(core_keys__help_text());
    for (const auto& hl : __ben_iter) {
      out += (ben::String("  ") + ben::to_str(hl) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
    } }
    out += (ben::String("\r\n  ") + ben::to_str(tui_theme__dim()) + ben::String("Press h, ?, or Esc to close help") + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
  } else {
    if (a.show_signal_menu) {
      auto pid = TuiApp__tui_selected_pid(a);
      auto sigs = core_actions__signal_list();
      out += (ben::String("\r\n") + ben::to_str(tui_theme__bold()) + ben::String("  Send Signal to PID ") + ben::to_str(pid) + ben::String(" (↑↓ select, Enter send, Esc cancel)") + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
      int64_t si = static_cast<int64_t>(0LL);
      while ((si < __ben_field_or_len(sigs))) {
        auto sg = sigs[si];
        auto line = (ben::String("  ") + ben::to_str(core_format__pad_left(ben::to_str(sg.num), static_cast<int64_t>(3LL))) + ben::String("  SIG") + ben::to_str(core_format__pad_right(sg.name, static_cast<int64_t>(6LL))) + ben::String("  ") + ben::to_str(sg.desc));
        if ((si == a.signal_idx)) {
          out += (ben::to_str(tui_theme__sel_bg()) + ben::to_str(core_format__pad_right(line, cols)) + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        } else {
          out += (ben::to_str(line) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        }
        si += static_cast<int64_t>(1LL);
      }
    } else {
      if ((a.detail_pid > static_cast<int64_t>(0LL))) {
        auto d = a.detail;
        out += (ben::String("\r\n") + ben::to_str(tui_theme__bold()) + ben::String("  Process Details — PID ") + ben::to_str(d.pid) + ben::String(": ") + ben::to_str(d.name) + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        out += (ben::String("  State: ") + ben::to_str(d.state) + ben::String("  ·  Threads: ") + ben::to_str(d.threads) + ben::String("  ·  RSS: ") + ben::to_str(core_format__kib_human(d.rss_kib)) + ben::String("  ·  Unit: ") + ben::to_str(d.unit) + ben::String("  ·  FDs: ") + ben::to_str(d.fd_count) + ben::String("  ·  Env: ") + ben::to_str(d.env_count) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        if ((!d.exe.empty())) {
          out += (ben::String("  Exe: ") + ben::to_str(d.exe) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        }
        if ((!d.cmdline.empty())) {
          out += (ben::String("  Cmd: ") + ben::to_str(core_format__trunc(d.cmdline, (cols - static_cast<int64_t>(8LL)))) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        }
        if (((d.io_read_bytes > static_cast<int64_t>(0LL)) || (d.io_write_bytes > static_cast<int64_t>(0LL)))) {
          out += (ben::String("  I/O: read ") + ben::to_str(core_format__bytes_human(d.io_read_bytes)) + ben::String("  ·  write ") + ben::to_str(core_format__bytes_human(d.io_write_bytes)) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        }
        if ((!d.fds.empty())) {
          out += (ben::to_str(tui_theme__bold()) + ben::String("  Open file descriptors:") + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
          int64_t fi = static_cast<int64_t>(0LL);
          while (((fi < __ben_field_or_len(d.fds)) && (fi < static_cast<int64_t>(8LL)))) {
            auto f = d.fds[fi];
            out += (ben::String("    fd ") + ben::to_str(f.fd) + ben::String(" [") + ben::to_str(f.kind) + ben::String("] ") + ben::to_str(core_format__trunc(f.target, (cols - static_cast<int64_t>(20LL)))) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
            fi += static_cast<int64_t>(1LL);
          }
        }
        out += (ben::String("\r\n  ") + ben::to_str(tui_theme__dim()) + ben::String("Press Enter, q, or Esc to close Details") + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
      } else {
        auto hdr = (ben::String(" ") + ben::to_str(core_format__pad_left(ben::String("PID"), static_cast<int64_t>(7LL))) + ben::String("  ") + ben::to_str(core_format__pad_right(ben::String("USER"), static_cast<int64_t>(10LL))) + ben::String("  S  ") + ben::to_str(core_format__pad_left(ben::String("CPU%"), static_cast<int64_t>(6LL))) + ben::String("  ") + ben::to_str(core_format__pad_left(ben::String("MEM%"), static_cast<int64_t>(6LL))) + ben::String("  ") + ben::to_str(core_format__pad_left(ben::String("RES"), static_cast<int64_t>(9LL))) + ben::String("  COMMAND"));
        out += (ben::to_str(tui_theme__hdr_bg()) + ben::to_str(tui_theme__bold()) + ben::to_str(core_format__pad_right(hdr, cols)) + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
        used_lines += static_cast<int64_t>(1LL);
        auto table_rows = ((rows - used_lines) - static_cast<int64_t>(2LL));
        if ((table_rows < static_cast<int64_t>(4LL))) {
          table_rows = static_cast<int64_t>(4LL);
        }
        if ((a.selected_idx < a.scroll_offset)) {
          a.scroll_offset = a.selected_idx;
        }
        if ((a.selected_idx >= (a.scroll_offset + table_rows))) {
          a.scroll_offset = ((a.selected_idx - table_rows) + static_cast<int64_t>(1LL));
        }
        if ((a.scroll_offset < static_cast<int64_t>(0LL))) {
          a.scroll_offset = static_cast<int64_t>(0LL);
        }
        auto cmd_w = (cols - static_cast<int64_t>(50LL));
        if ((cmd_w < static_cast<int64_t>(16LL))) {
          cmd_w = static_cast<int64_t>(16LL);
        }
        int64_t drawn = static_cast<int64_t>(0LL);
        auto idx = a.scroll_offset;
        while (((drawn < table_rows) && (idx < __ben_field_or_len(a.snap.procs)))) {
          auto p = a.snap.procs[idx];
          auto cmd_disp = (ben::to_str(p.prefix) + ben::to_str(p.cmd));
          if (((a.cfg.view == ben::String("tree")) && p.has_children)) {
            if (p.collapsed) {
              auto fold_tag = ben::String("");
              if ((p.fold_count > static_cast<int64_t>(0LL))) {
                fold_tag = (ben::String(" (×") + ben::to_str(p.fold_count) + ben::String(")"));
              }
              cmd_disp = (ben::to_str(p.prefix) + ben::String("▸ ") + ben::to_str(p.cmd) + ben::to_str(fold_tag));
            } else {
              cmd_disp = (ben::to_str(p.prefix) + ben::String("▾ ") + ben::to_str(p.cmd));
            }
          }
          auto line = (ben::String(" ") + ben::to_str(core_format__pad_left(ben::to_str(p.pid), static_cast<int64_t>(7LL))) + ben::String("  ") + ben::to_str(core_format__pad_right(p.user, static_cast<int64_t>(10LL))) + ben::String("  ") + ben::to_str(p.state) + ben::String("  ") + ben::to_str(core_format__pad_left((ben::to_str(p.cpu) + ben::String("%")), static_cast<int64_t>(6LL))) + ben::String("  ") + ben::to_str(core_format__pad_left((ben::to_str(p.mem) + ben::String("%")), static_cast<int64_t>(6LL))) + ben::String("  ") + ben::to_str(core_format__pad_left(core_format__kib_human(p.rss_kib), static_cast<int64_t>(9LL))) + ben::String("  ") + ben::to_str(core_format__trunc(cmd_disp, cmd_w)));
          if ((idx == a.selected_idx)) {
            out += (ben::to_str(tui_theme__sel_bg()) + ben::to_str(core_format__pad_right(line, cols)) + ben::to_str(tui_theme__reset()) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
          } else {
            out += (ben::to_str(line) + ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
          }
          idx += static_cast<int64_t>(1LL);
          drawn += static_cast<int64_t>(1LL);
        }
        while ((drawn < table_rows)) {
          out += (ben::to_str(tui_theme__clr_eol()) + ben::String("\r\n"));
          drawn += static_cast<int64_t>(1LL);
        }
      }
    }
  }
  BEN_TRACE_LINE(139);
  auto foot = ben::String(" F1:Help  /:Filter  Space:Hold  t:Tree  c:Ctr  g:GPU  F7/F8:Nice  F9:Kill  Enter:Details  q:Quit");
  BEN_TRACE_LINE(140);
  if ((!a.status_msg.empty())) {
    foot = (ben::String(" ") + ben::to_str(a.status_msg) + ben::String("   |   ") + ben::to_str(foot));
  }
  BEN_TRACE_LINE(142);
  out += (ben::to_str(tui_theme__hdr_bg()) + ben::to_str(core_format__pad_right(foot, cols)) + ben::to_str(tui_theme__reset()));
  BEN_TRACE_LINE(143);
  return out;
}

