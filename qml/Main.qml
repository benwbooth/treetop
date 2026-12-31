import QtQuick
import QtQuick.Controls
import QtQuick.Controls.impl
import QtQuick.Layouts
import QtCore as QtCore
import Qt.labs.platform as Platform
import com.benwbooth.treetop
import GlobalMenu
import "Fmt.js" as Fmt

ApplicationWindow {
    id: win
    property bool startHidden: false
    // Shown by C++ after the saved size/position are applied (wantVisible).
    visible: false
    property bool wantVisible: !startHidden
    property bool restoreMaximized: false
    width: 1280
    height: 860
    minimumWidth: 720
    minimumHeight: 480
    title: "treetop"
    // A unified title bar, as in Ben's other apps: the toolbar *is* the title
    // bar. macOS keeps its traffic lights inside it; elsewhere the window has
    // no system frame (so arbor/KWin draw no second bar above the toolbar) and
    // the toolbar moves the window and draws the window buttons.
    readonly property bool macOS: Qt.platform.os === "osx"
    flags: macOS ? (Qt.Window | Qt.ExpandedClientAreaHint | Qt.NoTitleBarBackgroundHint)
                 : (Qt.Window | Qt.FramelessWindowHint)
    function toggleMaximized() { visibility === Window.Maximized ? showNormal() : showMaximized() }
    // Menus are drawn inside this window, so a click in another window never
    // reaches them (the compositor doesn't know about them): close them when
    // the window loses focus.
    onActiveChanged: if (!active) { appMenu.close(); viewMenu.close(); resMenu.close(); gpuChooser.close(); gpuMenu.close() }

    // ---- theme -----------------------------------------------------------
    SystemPalette { id: pal; colorGroup: SystemPalette.Active }
    readonly property bool dark: pal.window.hslLightness < 0.5
    readonly property color textColor: pal.windowText
    readonly property color dimColor: dark ? pal.placeholderText : "#606870"
    readonly property color trackColor: dark ? Qt.rgba(1, 1, 1, 0.07) : Qt.rgba(0, 0, 0, 0.07)
    readonly property font mono: Qt.font({
        family: typeof systemFixedFont !== "undefined" ? systemFixedFont.family : "monospace",
        styleHint: Font.Monospace,
        pointSize: Math.max(6, (typeof systemFixedFont !== "undefined" ? systemFixedFont.pointSize : 10) - 1.5 + settings.fontDelta),
    })
    // htop's palette, nudged for light themes.
    readonly property color cGreen: dark ? "#43c96b" : "#1f9d48"
    readonly property color cBlue: dark ? "#4f8fe0" : "#2a64c4"
    readonly property color cRed: dark ? "#e05a4f" : "#c63a2f"
    readonly property color cYellow: dark ? "#d6b23e" : "#b58a10"
    readonly property color cCyan: dark ? "#4fb3d9" : "#1b84ad"
    readonly property color cMagenta: dark ? "#c06fd8" : "#9440ae"
    readonly property color cOrange: dark ? "#e0894f" : "#c2621f"
    // VRAM gets its own colour (pink), shared with the panel widget.
    readonly property color cPink: dark ? "#d070a8" : "#a8407a"
    color: pal.window

    // ---- state -----------------------------------------------------------
    property var snap: ({ cpu: { cores: [] }, mem: {}, gpus: [], disk: { filesystems: [] }, net: {}, load: [0, 0, 0], procs: {} })
    readonly property int historyLength: 90
    property var hist: ({ cpu: [], mem: [], rx: [], tx: [], rd: [], wr: [], gpu: [], vram: [] })
    // GPUs the user hid (by PCI address), and the rest with their numbers.
    readonly property var hiddenGpus: settings.hiddenGpus.split(",").filter(x => x.length > 0)
    readonly property var pinnedGpus: settings.pinnedGpus.split(",").filter(x => x.length > 0)
    // Which GPUs are shown (hidden by you, or idle for a minute and not
    // driving a display) comes from the shared core.
    readonly property var allGpus: {
        const sgs = snap.gpus || []
        const gs = JSON.parse(mon.gpu_state(settings.hiddenGpus, settings.pinnedGpus))
        return gs.map(e => Object.assign({}, sgs[e.index] || {}, e))
    }
    readonly property var gpus: allGpus.filter(g => g.shown)
    readonly property int shownGpuCount: gpus.length
    readonly property bool rootActive: !!(win.snap && win.snap.root)
    readonly property bool rootStarting: !!(win.snap && win.snap.rootStarting)
    readonly property string gpuMenuKey: JSON.stringify(allGpus.map(g => ({ pdev: g.pdev || "", name: g.name || "", shown: !!g.shown, idle: !!g.idle })))
    readonly property var collapsed: settings.collapsedSections.split(",").filter(x => x.length > 0)
    function sectionOpen(key) { return collapsed.indexOf(key) < 0 }
    function toggleSection(key) {
        const c = collapsed.slice(), i = c.indexOf(key)
        if (i >= 0) c.splice(i, 1); else c.push(key)
        settings.collapsedSections = c.join(",")
    }
    // Packs the meter sections into columns: tries 1..5 columns and keeps
    // the arrangement with the fewest lines (ties: fewer columns).
    function updatePlan() {
        const w = meterArea.width
        if (w <= 0) return
        const plan = JSON.parse(mon.plan(w, meterArea.gap, mono.pointSize, settings.cpuCombined, settings.collapsedSections, shownGpuCount))
        if (plan && JSON.stringify(plan) !== JSON.stringify(meterArea.plan)) meterArea.plan = plan
    }
    onShownGpuCountChanged: Qt.callLater(updatePlan)
    Connections {
        target: settings
        function onCpuCombinedChanged() { Qt.callLater(win.updatePlan) }
        function onCollapsedSectionsChanged() { Qt.callLater(win.updatePlan) }
    }
    readonly property var focusInfo: snap.procs && snap.procs.focus ? snap.procs.focus : null
    // Temperatures and fans cleanly grouped and normalized for scannable display:
    // [{dev, rawDev, order, items: [{label, rawLabel, kind, value}]}].
    readonly property var sensorGroups: {
        if (!sectionOpen("sensors")) return []
        const byKey = {}
        const list = []
        function cleanDev(raw) {
            const d = String(raw || "")
            if (/^RAM\s+\d+$/i.test(d)) return { key: "RAM", name: "RAM", order: 30 }
            if (d === "CPU") return { key: "CPU", name: "CPU", order: 10 }
            if (/^GPU\d*$/i.test(d)) return { key: d, name: d, order: 20 }
            if (/prom\d*_xhci|xhci|pch|chipset/i.test(d)) return { key: "Chipset", name: "Chipset", order: 55 }
            if (/^Motherboard$/i.test(d)) return { key: "Motherboard", name: "Board", order: 50 }
            if (/Samsung SSD\s+980\s+PRO/i.test(d)) return { key: d, name: "980 PRO", order: 40 }
            if (/Samsung SSD\s+990\s+PRO/i.test(d)) return { key: d, name: "990 PRO", order: 40 }
            if (/Samsung SSD\s+(.+)/i.test(d)) {
                const m = d.match(/Samsung SSD\s+(.+)/i)
                return { key: d, name: m[1].replace(/\s+\d+[TG]B$/i, ""), order: 40 }
            }
            if (/GIGABYTE\s+GP-ASM/i.test(d)) return { key: d, name: "Gigabyte", order: 40 }
            if (/CORELIQUID|KRAKEN|AIO|COOLER/i.test(d)) return { key: "Cooling", name: "Cooling", order: 60 }
            if (/Lian Li|Uni AL|Commander|FAN/i.test(d)) return { key: "Cooling", name: "Cooling", order: 60 }
            return { key: d, name: d, order: 45 }
        }
        function cleanLabel(rawDev, rawLabel, idxInGroup) {
            const d = String(rawDev || "")
            const l = String(rawLabel || "")
            const ramM = d.match(/^RAM\s+(\d+)$/i)
            if (ramM) return "DIMM " + ramM[1]
            if (/prom\d*_xhci/i.test(d) && /^temp$/i.test(l)) return "USB " + (idxInGroup + 1)
            if (/^Composite$/i.test(l)) return "Drive"
            if (/^Sensor\s+(\d+)$/i.test(l)) return "S" + l.match(/^Sensor\s+(\d+)$/i)[1]
            if (/^CPU socket$/i.test(l)) return "Socket"
            if (/^SMBus master$/i.test(l)) return "SMBus"
            if (/^Radiator fan\s+(\d+)\s*/i.test(l)) return l.replace(/^Radiator fan\s+(\d+)\s*/i, "Rad$1 ")
            if (/^Waterblock fan\s*/i.test(l)) return l.replace(/^Waterblock fan\s*/i, "Block ")
            if (/Lian Li/i.test(d) && /^Fan\s+/i.test(l)) return "Case" + l.replace(/^Fan\s+/i, "")
            return l
        }
        for (const x of (snap.sensors || [])) {
            const info = cleanDev(x.dev)
            if (!byKey[info.key]) {
                const g = { dev: info.name, rawDev: x.dev, order: info.order, items: [] }
                byKey[info.key] = g
                list.push(g)
            }
            const g = byKey[info.key]
            if (g.rawDev.indexOf(x.dev) < 0) g.rawDev += ", " + x.dev
            g.items.push({
                label: cleanLabel(x.dev, x.label, g.items.length),
                rawLabel: x.label,
                kind: x.kind,
                value: x.value
            })
        }
        list.sort((a, b) => a.order - b.order)
        return list
    }
    function tempColor(t) { return t >= 80 ? cRed : (t >= 60 ? cYellow : cGreen) }
    function setGpuShown(pdev, show) {
        const r = JSON.parse(mon.set_gpu_shown(settings.hiddenGpus, settings.pinnedGpus, pdev, show))
        settings.hiddenGpus = r.hidden
        settings.pinnedGpus = r.pinned
    }
    // GPUs not shown (hidden by you, or idle), each leaving a "+ show" behind.
    readonly property var hiddenGpuList: allGpus.filter(g => !g.shown)
    function hideGpu(pdev) { setGpuShown(pdev, false) }
    property string status: ""
    property int collapsedCount: 0
    property string view: settings.view

    // The window works on its own copy of the shared settings (C++ sets
    // settingsUrl); what you change here is merged into the shared file
    // when treetop exits, so the terminal version sees it on its next start.
    QtCore.Settings {
        location: typeof settingsUrl !== "undefined" ? settingsUrl : ""
        id: settings
        property int interval: 1000
        property string view: "tree"
        property bool showMeters: true
        property bool showCards: true
        property bool showKernel: false
        property real fontDelta: 0
        property string hiddenColumns: "pri,ni,shr,gpus,engines,container,time"
        property int columnsVersion: 0
        property bool shortenStorePaths: true
        property bool tintColumns: true
        property string storeStyle: "compact"
        property bool showResources: true
        property bool cpuCombined: false
        property string hiddenGpus: ""
        property string pinnedGpus: ""
        // Restart detection: a --hidden start soon after an instance was
        // alive (devloop rebuild) restores the window instead of hiding it.
        property bool ownTrayIcon: false
        property string collapsedSections: ""
        // The view as you left it.
        property string sortKey: "cpu"
        property bool sortDesc: true
        property string filterText: ""
        property string selectedKey: ""
        property real scrollY: 0
        property real scrollX: 0
        property bool rootMode: false
        property string columnWidths: "{}"
        property string columnOrder: "[]"
    }

    Monitor {
        id: mon
        onUpdated: (json) => win.apply(JSON.parse(json))
    }
    // Hold: the list keeps its rows (new processes at the bottom, exited
    // ones struck out) until you release it. Z or the toolbar button.
    property bool held: false
    onHeldChanged: { mon.set_held(held); showStatus(held ? "Held: new processes go at the bottom, exited ones are struck out (Space resumes)" : "Live again") }
    property bool booted: false
    property bool autostart: false
    onVisibleChanged: {
        mon.set_rows_enabled(visible)
        if (booted) mon.mark_alive(visible)
        // The menu's address goes on the window's surface, which exists
        // only while the window is shown.
        if (visible) Qt.callLater(globalMenu.attach)
    }
    Timer {
        interval: 5000; running: true; repeat: true
        onTriggered: mon.mark_alive(win.visible)
    }
    function setAutostart(on) {
        showStatus(mon.set_autostart(on))
        autostart = mon.autostart_enabled()
    }
    Connections {
        target: settings
        function onIntervalChanged() { mon.set_interval(settings.interval) }
    }

    function push(arr, v) {
        const a = arr.slice(arr.length >= historyLength ? 1 : 0)
        a.push(Number(v) || 0)
        return a
    }

    // Called for every update the sampler thread posts.
    // ---- live tray icon ----------------------------------------------------
    property string trayIconUrl: ""
    property real trayPeakNet: 1
    Connections {
        target: mon
        function onTray_icon_ready(url) { win.trayIconUrl = url }
    }
    function updateTrayIcon(s) {
        if (!tray.visible) return
        // The main card: the GPU with the most VRAM.
        let g = null
        for (const x of s.gpus) if (!g || x.vramTotal > g.vramTotal) g = x
        const net = (s.net.rx || 0) + (s.net.tx || 0)
        trayPeakNet = Math.max(trayPeakNet * 0.995, net, 1)
        const v = [s.cpu.total / 100, s.mem.used / Math.max(1, s.mem.total),
                   g ? g.busy / 100 : 0, g ? g.vramUsed / Math.max(1, g.vramTotal) : 0,
                   net / trayPeakNet]
        const c = ["#43c96b", "#d6b23e", "#c06fd8", "#d070a8", "#4f8fe0"]
        const n = 64, gap = 4, w = (n - gap * 4) / 5
        let svg = '<svg xmlns="http://www.w3.org/2000/svg" width="64" height="64" viewBox="0 0 64 64">'
        for (let i = 0; i < 5; i++) {
            const x = i * (w + gap)
            const h = Math.max(2, Math.min(1, v[i] || 0) * n)
            svg += '<rect x="' + x + '" y="0" width="' + w + '" height="64" rx="2" fill="#ffffff" fill-opacity="0.15"/>'
            svg += '<rect x="' + x + '" y="' + (n - h) + '" width="' + w + '" height="' + h + '" rx="2" fill="' + c[i] + '"/>'
        }
        mon.write_tray_icon(svg + '</svg>')
    }

    property var pendingSnap: null
    Timer {
        id: snapFlushTimer
        interval: 160
        onTriggered: {
            if (!win.pendingSnap) return
            if (table.scrollingActive) { snapFlushTimer.restart(); return }
            const s = win.pendingSnap
            win.pendingSnap = null
            win.applyNow(s)
        }
    }
    function apply(s) {
        if (table.scrollingActive && table.restored && !s.rowsOnly) {
            pendingSnap = s
            snapFlushTimer.restart()
            return
        }
        applyNow(s)
    }
    function applyNow(s) {
        if (!s.rowsOnly) {
            const h = hist
            const g = h.gpu.slice(), vr = h.vram.slice()
            for (let i = 0; i < s.gpus.length; i++) {
                g[i] = push(g[i] || [], s.gpus[i].busy)
                vr[i] = push(vr[i] || [], s.gpus[i].vramUsed / Math.max(1, s.gpus[i].vramTotal) * 100)
            }
            hist = {
                cpu: push(h.cpu, s.cpu.total),
                mem: push(h.mem, s.mem.used / s.mem.total * 100),
                rx: push(h.rx, s.net.rx), tx: push(h.tx, s.net.tx),
                rd: push(h.rd, s.disk.read), wr: push(h.wr, s.disk.write),
                gpu: g, vram: vr,
            }
            const recount = !snap.cpu || snap.cpu.cores.length !== s.cpu.cores.length
                || (snap.disk.filesystems || []).length !== s.disk.filesystems.length
                || snap.gpus.length !== s.gpus.length
            snap = s
            updateTrayIcon(s)
            if (s.top) top = s.top
            if (recount) Qt.callLater(updatePlan)
            for (const n of s.notices) showStatus(n)
        }
        if (s.collapsedCount !== undefined) collapsedCount = s.collapsedCount
        if (s.rows) table.applyDiff(s.rows, !!s.rowsOnly)
    }

    function showStatus(text) {
        if (!text) return
        status = text
        statusTimer.restart()
    }
    Timer { id: statusTimer; interval: 6000; onTriggered: if (!statusHover.hovered) win.status = "" }
    // Scroll position and selection, saved shortly after they settle.
    Timer {
        id: viewSave
        interval: 500
        onTriggered: {
            settings.scrollY = table.scrollY
            settings.scrollX = table.scrollX
            settings.sync()
        }
    }

    Component.onCompleted: {
        // Restarted by a rebuild (an instance was alive moments ago): come
        // back the way it was. A real login start stays in the tray.
        const alive = JSON.parse(mon.last_alive())
        if (startHidden && alive.visible && Date.now() - alive.t < 30000) win.wantVisible = true
        booted = true
        // One-time: TIME+ is now hidden by default; apply that to saved settings too.
        if (settings.columnsVersion < 1) {
            const h = settings.hiddenColumns.split(",").filter(x => x.length > 0)
            if (h.indexOf("time") < 0) h.push("time")
            settings.hiddenColumns = h.join(",")
            settings.columnsVersion = 1
        }
        mon.mark_alive(win.wantVisible)
        autostart = mon.autostart_enabled()
        mon.set_interval(settings.interval)
        mon.set_rows_enabled(win.visible)
        mon.set_view(settings.view)
        mon.set_show_kernel(settings.showKernel)
        table.sortKey = settings.sortKey
        table.sortDesc = settings.sortDesc
        mon.set_sort(table.sortKey, table.sortDesc)
        filterField.text = settings.filterText
        table.restoreKey = settings.selectedKey
        table.restoreY = settings.scrollY
        table.restoreX = settings.scrollX
        if (settings.rootMode) mon.set_root_mode(true)
    }

    function setView(v) {
        settings.view = v
        mon.set_view(v)
        if (v === "gpu" && table.sortKey !== "gpu") { table.sortKey = ""; table.sortBy("gpu") }
    }

    // ---- window/tray plumbing (called from C++ for single-instance) -----
    // Minimized, as KWin tells us (Wayland doesn't tell apps).
    property bool minimizedByWm: false
    function showWindow() {
        // A minimized toplevel ignores show(); a fresh one comes back where
        // it was (the KWin placement script puts it there).
        if (minimizedByWm) { win.hide(); minimizedByWm = false }
        if (win.restoreMaximized) win.showMaximized(); else win.show()
        win.raise()
        win.requestActivate()
    }
    function hideWindow() { win.hide() }
    // For the D-Bus Top() call (panel widget tooltips).
    property var top: ({})
    function topJson() { return JSON.stringify(Object.assign({ sensors: snap.sensors || [] }, top)) }
    // Open (and not minimized) -> hide; otherwise show. Not "focused": a
    // click on the panel widget or tray takes focus away first.
    function toggleWindow() {
        if (win.visible && win.visibility !== Window.Minimized && !minimizedByWm) win.hide(); else showWindow()
    }
    onClosing: (close) => {
        // Closing hides to the tray (our icon or the tray widget).
        if (tray.available || win.widgetInTray) { close.accepted = false; win.hide() }
    }

    // The Resources line and each section's header summary (shared core).
    readonly property var summaries: { allGpus; return JSON.parse(mon.summaries(settings.hiddenGpus, settings.pinnedGpus)) }
    readonly property string summary: summaries.summary

    // The treetop widget in the Plasma tray replaces the app's own icon.
    property bool widgetInTray: false
    Timer {
        interval: 15000; running: true; repeat: true; triggeredOnStart: true
        onTriggered: win.widgetInTray = mon.tray_widget_present()
    }
    Platform.SystemTrayIcon {
        id: tray
        visible: available && (!win.widgetInTray || settings.ownTrayIcon)
        // Five live bars (CPU, memory, GPU, VRAM, network), like the tray
        // widget; the plain icon until the first reading.
        icon.source: win.trayIconUrl || Qt.resolvedUrl("treetop.svg")
        tooltip: win.summary
        onActivated: (reason) => {
            if (reason === Platform.SystemTrayIcon.Trigger || reason === Platform.SystemTrayIcon.Unknown)
                Qt.callLater(win.toggleWindow)
        }
        menu: Platform.Menu {
            Platform.MenuItem { text: win.visible ? "Hide treetop" : "Show treetop"; onTriggered: Qt.callLater(win.toggleWindow) }
            Platform.MenuSeparator {}
            Platform.MenuItem { text: "Process tree"; checkable: true; checked: win.view === "tree"; onTriggered: { win.setView("tree"); win.showWindow() } }
            Platform.MenuItem { text: "Containers"; checkable: true; checked: win.view === "containers"; onTriggered: { win.setView("containers"); win.showWindow() } }
            Platform.MenuItem { text: "GPU"; checkable: true; checked: win.view === "gpu"; onTriggered: { win.setView("gpu"); win.showWindow() } }
            Platform.MenuSeparator {}
            Platform.MenuItem { text: "Start at login"; checkable: true; checked: win.autostart; onTriggered: win.setAutostart(!win.autostart) }
            Platform.MenuSeparator {}
            Platform.MenuItem { text: "Quit"; onTriggered: Qt.quit() }
        }
    }

    // ---- shortcuts (htop keys) ------------------------------------------
    Shortcut { sequences: ["F3", "Ctrl+F"]; onActivated: filterField.forceActiveFocus() }
    Shortcut { sequence: "F5"; onActivated: win.setView(win.view === "tree" ? "flat" : "tree") }
    Shortcut { sequence: "F10"; onActivated: win.hide() }
    Shortcut { sequence: "Ctrl+Q"; onActivated: Qt.quit() }
    Shortcut {
        sequence: "Escape"
        onActivated: {
            if (filterField.text) { filterField.text = ""; table.forceActiveFocus() }
            else if (win.focusInfo) mon.set_focus(0)
            else win.hide()
        }
    }
    // Single-letter htop keys only act while the process list has focus,
    // so typing in the filter box doesn't trigger them.
    function letterKey(t) {
        switch (t) {
        case "/": filterField.forceActiveFocus(); return true
        case " ": case "Z": win.held = !win.held; return true
        case "t": win.setView(win.view === "tree" ? "flat" : "tree"); return true
        case "c": win.setView(win.view === "containers" ? "tree" : "containers"); return true
        case "K": settings.showKernel = !settings.showKernel; mon.set_show_kernel(settings.showKernel); table.refreshRows(); return true
        case "P": table.sortKey = "pid"; table.sortBy("cpu"); return true
        case "M": table.sortKey = "cpu"; table.sortBy("mem"); return true
        case "T": table.sortKey = "cpu"; table.sortBy("time"); return true
        case "g": win.setView(win.view === "gpu" ? "tree" : "gpu"); return true
        case "1": settings.cpuCombined = !settings.cpuCombined; return true
        case "r": settings.showResources = !settings.showResources; return true
        case "q": win.hide(); return true
        case "h": case "?": helpDialog.open(); return true
        }
        return false
    }
    Shortcut { sequence: "F1"; onActivated: helpDialog.open() }
    Shortcut { sequences: ["Ctrl+=", "Ctrl++"]; onActivated: settings.fontDelta = Math.min(8, settings.fontDelta + 0.5) }
    Shortcut { sequence: "Ctrl+-"; onActivated: settings.fontDelta = Math.max(-4, settings.fontDelta - 0.5) }
    Shortcut { sequence: "Ctrl+0"; onActivated: settings.fontDelta = 0 }

    // ---- menus -------------------------------------------------------------
    // Defined once: exported to the desktop's global menu bar (GlobalMenuBar:
    // hearth's top bar, Plasma's Global Menu) and shown by the toolbar's ☰
    // button (AppMenu). Shortcuts are only shown there: the keys above (and
    // the process list's htop keys) do the work.
    readonly property bool hasProcess: table.currentPid > 0 || Object.keys(table.tagged).length > 0
    readonly property bool treeView: win.view === "tree" || win.view === "containers"
    readonly property var menuModel: {
        const gpus = JSON.parse(win.gpuMenuKey || "[]")
        return [
            { title: "treetop", icon: "utilities-system-monitor", items: [
                { id: "about", icon: "help-about", text: "About treetop" },
                { separator: true },
                { id: "autostart", icon: "system-run-symbolic", text: "Start at Login (in the Tray)", checkable: true, checked: win.autostart },
                { id: "own-tray", icon: "preferences-desktop-notification-symbolic", text: "Separate Tray Icon (besides the tray widget)", checkable: true,
                  checked: settings.ownTrayIcon, enabled: win.widgetInTray },
                { id: "root", icon: win.rootActive ? "object-unlocked-symbolic" : "object-locked-symbolic", text: win.rootStarting ? "Root Access (waiting for polkit…)" : "Root Access (polkit)",
                  checkable: true, checked: win.rootActive, enabled: !win.rootStarting },
                { id: "interval", icon: "chronometer-symbolic", text: "Update Every", items: [250, 500, 1000, 2000, 5000].map(v => (
                    { id: "interval-" + v, icon: win.intervalIcons[v], text: (v / 1000) + " s", checkable: true, checked: settings.interval === v })) },
                { separator: true },
                { id: "hide", icon: "view-hidden-symbolic", text: "Hide treetop", shortcut: "F10" },
                { id: "quit", icon: "application-exit-symbolic", text: "Quit treetop", shortcut: "Ctrl+Q" } ] },
            { title: "Edit", icon: "document-edit-symbolic", items: [
                { id: "find", icon: "edit-find-symbolic", text: "Find…", shortcut: "Ctrl+F" },
                { id: "clear-filter", icon: "edit-clear-symbolic", text: "Clear Filter", shortcut: "Esc", enabled: filterField.text !== "" },
                { separator: true },
                { id: "tag", icon: "tag-symbolic", text: "Tag Process", shortcut: "Ins", enabled: table.currentPid > 0 },
                { id: "clear-tags", icon: "edit-clear-all-symbolic", text: "Clear Tags", shortcut: "U", enabled: Object.keys(table.tagged).length > 0 } ] },
            { title: "View", icon: "view-visible-symbolic", items: [
                { id: "view-tree", icon: "view-list-tree-symbolic", text: "Process Tree", shortcut: "T", checkable: true, checked: win.view === "tree" },
                { id: "view-flat", icon: "view-list-text-symbolic", text: "List", shortcut: "F5", checkable: true, checked: win.view === "flat" },
                { id: "view-containers", icon: "class-or-package-symbolic", text: "Containers", shortcut: "C", checkable: true, checked: win.view === "containers" },
                { id: "view-gpu", icon: "graphics-symbolic", text: "GPU", shortcut: "G", checkable: true, checked: win.view === "gpu" },
                { separator: true },
                { id: "hold", icon: "media-playback-pause-symbolic", text: "Hold List", shortcut: "Space", checkable: true, checked: win.held },
                { id: "expand-all", icon: "expand-all", text: "Expand All", shortcut: "*", enabled: win.treeView },
                { id: "collapse-all", icon: "collapse-all", text: "Collapse All", shortcut: "_", enabled: win.treeView },
                { id: "sort", icon: "view-sort-descending-symbolic", text: "Sort By", items: [
                    { id: "sort-cpu", icon: "cpu", text: "CPU", shortcut: "Shift+P", checkable: true, checked: table.sortKey === "cpu" },
                    { id: "sort-mem", icon: "memory", text: "Memory", shortcut: "Shift+M", checkable: true, checked: table.sortKey === "mem" },
                    { id: "sort-time", icon: "player-time-symbolic", text: "Time", shortcut: "Shift+T", checkable: true, checked: table.sortKey === "time" } ] },
                { separator: true },
                { id: "resources", icon: "office-chart-line-symbolic", text: "Show Resources", shortcut: "R", checkable: true, checked: settings.showResources },
                { id: "cards", icon: "office-chart-area-symbolic", text: "Graphs", checkable: true, checked: settings.showCards },
                { id: "meters", icon: "view-statistics-symbolic", text: "Meters", checkable: true, checked: settings.showMeters },
                { id: "combine", icon: "merge-symbolic", text: "Combine CPU Cores", shortcut: "1", checkable: true, checked: settings.cpuCombined },
                { id: "tint", icon: "color-fill-symbolic", text: "Tint Resource Columns", checkable: true, checked: settings.tintColumns },
                { id: "kernel", icon: "preferences-system-symbolic", text: "Kernel Threads", shortcut: "Shift+K", checkable: true, checked: settings.showKernel },
                { id: "gpus", icon: "show-gpu-effects-symbolic", text: "GPUs", enabled: gpus.length > 0, items: gpus.length > 0
                    ? gpus.map((g, i) => ({ id: "gpu-" + i, icon: g.idle ? "video-card-inactive-symbolic" : "graphics-symbolic", text: "GPU" + (i + 1) + " — " + (g.name || "") + (g.idle ? "  (idle)" : ""),
                                            checkable: true, checked: !!g.shown }))
                    : [{ id: "gpu-none", icon: "video-card-inactive-symbolic", text: "No GPUs", enabled: false }] },
                { separator: true },
                { id: "zoom-in", icon: "zoom-in-symbolic", text: "Bigger Text", shortcut: "Ctrl+=" },
                { id: "zoom-out", icon: "zoom-out-symbolic", text: "Smaller Text", shortcut: "Ctrl+-" },
                { id: "zoom-reset", icon: "zoom-original-symbolic", text: "Actual Size", shortcut: "Ctrl+0" } ] },
            { title: "Process", icon: "system-run-symbolic", items: [
                { id: "details", icon: "documentinfo", text: "Details…", shortcut: "Return", enabled: table.currentPid > 0 },
                { id: "focus", icon: "zoom-select", text: table.focusPid > 0 && table.focusPid === table.currentPid ? "Show All Processes" : "Focus on This Process Tree",
                  shortcut: "F", enabled: table.currentPid > 0 },
                { separator: true },
                { id: "sig-15", icon: "process-stop", text: "Terminate (SIGTERM)", enabled: win.hasProcess },
                { id: "sig-9", icon: "edit-delete", text: "Kill (SIGKILL)", enabled: win.hasProcess },
                { id: "sig-19", icon: "media-playback-pause", text: "Stop (SIGSTOP)", enabled: win.hasProcess },
                { id: "sig-18", icon: "media-playback-start", text: "Continue (SIGCONT)", enabled: win.hasProcess },
                { id: "signal", icon: "send-to-symbolic", text: "Send Signal", enabled: win.hasProcess, items: win.signalList.map(g => (
                    { id: "signal-" + g.value, icon: win.signalIcons[g.name] || "send-to-symbolic", text: "SIG" + g.name + "  (" + g.value + ")" })) },
                { separator: true },
                { id: "nice-up", icon: "go-down-symbolic", text: "Nice +1 (Lower Priority)", shortcut: "F8", enabled: table.currentPid > 0 },
                { id: "nice-down", icon: "go-up-symbolic", text: "Nice −1 (Higher Priority)", shortcut: "F7", enabled: table.currentPid > 0 } ] },
            { title: "Help", icon: "help-about", items: [
                { id: "keys", icon: "input-keyboard-symbolic", text: "treetop Keys", shortcut: "F1" } ] }
        ]
    }
    readonly property var signalList: JSON.parse(mon.signal_list())
    // Icons for the menus: Send Signal's (the common four as in the
    // process list's context menu) and Update Every's, fast to slow.
    readonly property var signalIcons: ({
        TERM: "process-stop", KILL: "edit-delete", HUP: "view-refresh-symbolic", INT: "dialog-cancel",
        QUIT: "application-exit-symbolic", STOP: "media-playback-pause", CONT: "media-playback-start",
        USR1: "user-identity", USR2: "user-others", ABRT: "tools-report-bug", ALRM: "alarm-symbolic",
        WINCH: "transform-scale" })
    readonly property var intervalIcons: ({
        250: "speedometer-symbolic", 500: "media-seek-forward-symbolic", 1000: "media-playback-start-symbolic",
        2000: "clock-symbolic", 5000: "kteatime-symbolic" })

    function menuAction(id) {
        if (id.startsWith("interval-")) { settings.interval = Number(id.slice(9)); return }
        if (id.startsWith("gpu-")) {
            const g = win.allGpus[Number(id.slice(4))]
            if (g) win.setGpuShown(g.pdev, !g.shown)
            return
        }
        // Ids must be unique (the global menu updates items by id), so Send
        // Signal's entries are signal-N and the common ones above sig-N.
        if (id.startsWith("sig-")) { table.signalSelected(Number(id.slice(4))); return }
        if (id.startsWith("signal-")) { table.signalSelected(Number(id.slice(7))); return }
        switch (id) {
        case "about": aboutDialog.open(); break
        case "autostart": win.setAutostart(!win.autostart); break
        case "own-tray": settings.ownTrayIcon = !settings.ownTrayIcon; break
        case "root": settings.rootMode = !win.rootActive; mon.set_root_mode(!win.rootActive); break
        case "hide": win.hide(); break
        case "quit": Qt.quit(); break
        case "find": filterField.forceActiveFocus(); break
        case "clear-filter": filterField.text = ""; table.forceActiveFocus(); break
        case "tag":
            if (table.currentPid > 0) {
                const tg = Object.assign({}, table.tagged)
                if (tg[table.currentPid]) delete tg[table.currentPid]; else tg[table.currentPid] = true
                table.tagged = tg
            }
            break
        case "clear-tags": table.tagged = ({}); break
        case "view-tree": win.setView("tree"); break
        case "view-flat": win.setView("flat"); break
        case "view-containers": win.setView("containers"); break
        case "view-gpu": win.setView("gpu"); break
        case "hold": win.held = !win.held; break
        case "expand-all": mon.set_expanded_all(true); break
        case "collapse-all": mon.set_expanded_all(false); break
        // As the P / M / T keys do: always descending.
        case "sort-cpu": table.sortKey = "pid"; table.sortBy("cpu"); break
        case "sort-mem": table.sortKey = "cpu"; table.sortBy("mem"); break
        case "sort-time": table.sortKey = "cpu"; table.sortBy("time"); break
        case "resources": settings.showResources = !settings.showResources; break
        case "cards": settings.showCards = !settings.showCards; break
        case "meters": settings.showMeters = !settings.showMeters; break
        case "combine": settings.cpuCombined = !settings.cpuCombined; break
        case "tint": settings.tintColumns = !settings.tintColumns; break
        case "kernel": settings.showKernel = !settings.showKernel; mon.set_show_kernel(settings.showKernel); table.refreshRows(); break
        case "zoom-in": settings.fontDelta = Math.min(8, settings.fontDelta + 0.5); break
        case "zoom-out": settings.fontDelta = Math.max(-4, settings.fontDelta - 0.5); break
        case "zoom-reset": settings.fontDelta = 0; break
        case "details": if (table.currentPid > 0) table.showDetails(table.currentPid); break
        case "focus": table.toggleFocus(table.currentPid); break
        case "nice-up": table.renice(1); break
        case "nice-down": table.renice(-1); break
        case "keys": helpDialog.open(); break
        }
    }

    GlobalMenuBar {
        id: globalMenu
        window: win
        model: win.menuModel
        onTriggered: id => win.menuAction(id)
    }
    AppMenu {
        id: appMenu
        model: win.menuModel
        onTriggered: id => win.menuAction(id)
        popupType: Popup.Item
        onClosed: tips.disarm()
    }

    // ---- layout ----------------------------------------------------------
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        // Tooltips only once the pointer has really moved (see TipGate).
        TipGate { id: tips }

        // Toolbar
        ToolBar {
            Layout.fillWidth: true
            id: toolbar
            implicitHeight: 38
            padding: 0
            background: Rectangle {
                color: pal.button
                Rectangle {
                    anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
                    height: 1
                    color: win.dark ? "#16ffffff" : "#18000000"
                }
            }
            // Narrow window: icons only, so nothing falls off the end.
            readonly property bool compact: width < 1000
            // Drag the toolbar to move the window, double-click to maximize,
            // right-click for the window menu (the shared ChromeTitleArea).
            ChromeTitleArea { anchors.fill: parent; window: win; menuDark: win.dark; menuAccent: pal.highlight }
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: win.macOS ? 72 : 6
                anchors.rightMargin: 6
                spacing: 4
                MacMenuButton {
                    id: menuButton
                    Layout.alignment: Qt.AlignVCenter
                    dark: win.dark
                    fg: pal.windowText
                    menu: appMenu
                }
                ToolSeparator {
                    Layout.alignment: Qt.AlignVCenter
                    implicitWidth: 9; implicitHeight: 20
                    topPadding: 1; bottomPadding: 1
                    contentItem: Rectangle { implicitWidth: 1; implicitHeight: 18; color: win.dark ? "#1fffffff" : "#1f000000" }
                }
                // The view, as one drop-down (t, c and g switch too).
                ToolButton {
                    id: viewButton
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 28
                    leftPadding: 8; rightPadding: 8; topPadding: 0; bottomPadding: 0
                    icon.width: 16; icon.height: 16
                    background: Rectangle {
                        radius: 5
                        color: viewButton.down ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.14)
                             : (viewButton.hovered ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.08) : "transparent")
                    }
                    readonly property var views: [
                        { t: "Tree", v: "tree", i: "view-list-tree-symbolic", k: "t" },
                        { t: "List", v: "flat", i: "view-list-text-symbolic", k: "F5" },
                        { t: "Containers", v: "containers", i: "class-or-package-symbolic", k: "c" },
                        { t: "GPU", v: "gpu", i: "graphics-symbolic", k: "g" },
                    ]
                    readonly property var cur: views.find(x => x.v === win.view) || views[0]
                    icon.name: cur.i
                    text: cur.t + "  ▾"
                    property real closedAt: 0
                    property bool wasOpen: false
                    onPressed: wasOpen = viewMenu.visible || Date.now() - closedAt < 400
                    onClicked: {
                        if (wasOpen || viewMenu.visible) viewMenu.close()
                        else viewMenu.openAt(this, 0, height + 4)
                        wasOpen = false
                    }
                    ToolTip.text: "View: the process tree, a flat list, grouped by container, or the GPU view"
                    ToolTip.visible: hovered && !viewMenu.visible && tips.armed
                    ToolTip.delay: 600
                    // In the ☰ menu's look.
                    AppMenu {
                        id: viewMenu
                        flat: true
                        popupType: Popup.Item
                        onClosed: { tips.disarm(); viewButton.closedAt = Date.now() }
                        model: [{ title: "View", items: viewButton.views.map(x => ({
                            id: x.v, text: x.t, icon: x.i, shortcut: x.k,
                            checkable: true, checked: win.view === x.v })) }]
                        onTriggered: id => win.setView(id)
                    }
                }
                ToolSeparator {
                    visible: win.view === "tree" || win.view === "containers"
                    Layout.alignment: Qt.AlignVCenter
                    implicitWidth: 9; implicitHeight: 20
                    topPadding: 1; bottomPadding: 1
                    contentItem: Rectangle { implicitWidth: 1; implicitHeight: 18; color: win.dark ? "#1fffffff" : "#1f000000" }
                }
                ToolButton {
                    id: collapseBtn
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 28
                    leftPadding: 8; rightPadding: 8; topPadding: 0; bottomPadding: 0
                    icon.width: 16; icon.height: 16
                    background: Rectangle {
                        radius: 5
                        color: collapseBtn.down ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.14)
                             : (collapseBtn.hovered ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.08) : "transparent")
                    }
                    // One toggle: expands everything if anything is collapsed,
                    // otherwise collapses to the top-level processes.
                    visible: win.view === "tree" || win.view === "containers"
                    display: toolbar.compact ? AbstractButton.IconOnly : AbstractButton.TextBesideIcon
                    readonly property bool anyCollapsed: win.collapsedCount > 0
                    icon.name: anyCollapsed ? "expand-all" : "collapse-all"
                    text: anyCollapsed ? "Expand all" : "Collapse all"
                    onClicked: mon.set_expanded_all(anyCollapsed)
                    ToolTip.text: anyCollapsed ? "Expand every branch of the tree (*)" : "Collapse the tree to its top-level processes (_)"
                    ToolTip.visible: hovered && tips.armed
                }
                ToolButton {
                    id: holdBtn
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 28
                    leftPadding: 8; rightPadding: 8; topPadding: 0; bottomPadding: 0
                    icon.width: 16; icon.height: 16
                    background: Rectangle {
                        radius: 5
                        color: holdBtn.checked ? Qt.rgba(pal.highlight.r, pal.highlight.g, pal.highlight.b, 0.28)
                             : (holdBtn.down ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.14)
                             : (holdBtn.hovered ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.08) : "transparent"))
                        border.width: holdBtn.checked ? 1 : 0
                        border.color: Qt.rgba(pal.highlight.r, pal.highlight.g, pal.highlight.b, 0.65)
                    }
                    icon.name: "media-playback-pause-symbolic"
                    text: win.held ? "Held" : "Hold"
                    display: toolbar.compact ? AbstractButton.IconOnly : AbstractButton.TextBesideIcon
                    checkable: true
                    checked: win.held
                    onClicked: win.held = !win.held
                    ToolTip.text: win.held
                        ? "Holding: the list keeps its rows; new processes join at the bottom and exited ones are struck out. Click (or Space) to go live."
                        : "Hold the list still: no rows move; new processes join at the bottom, exited ones are struck out (Space)"
                    ToolTip.visible: hovered && tips.armed
                    ToolTip.delay: 600
                }
                ToolSeparator {
                    Layout.alignment: Qt.AlignVCenter
                    implicitWidth: 9; implicitHeight: 20
                    topPadding: 1; bottomPadding: 1
                    contentItem: Rectangle { implicitWidth: 1; implicitHeight: 18; color: win.dark ? "#1fffffff" : "#1f000000" }
                }
                TextField {
                    id: filterField
                    Layout.alignment: Qt.AlignVCenter
                    Layout.preferredWidth: 380
                    Layout.minimumWidth: 120
                    Layout.maximumWidth: 480
                    Layout.fillWidth: true
                    implicitHeight: 28
                    leftPadding: 10; rightPadding: 10; topPadding: 0; bottomPadding: 0
                    verticalAlignment: TextInput.AlignVCenter
                    color: pal.text
                    placeholderTextColor: win.dimColor
                    background: Rectangle {
                        radius: 6
                        color: pal.base
                        border.width: 1
                        border.color: filterField.activeFocus ? pal.highlight : (win.dark ? "#22ffffff" : "#22000000")
                    }
                    placeholderText: "Filter: name, command, user, container, PID  (/)"
                    onTextChanged: { mon.set_filter(text); settings.filterText = text }
                    Keys.onDownPressed: table.forceActiveFocus()
                    Keys.onReturnPressed: table.forceActiveFocus()
                }
                CheckBox {
                    id: kernelCheck
                    visible: !toolbar.compact
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 28
                    leftPadding: 6; rightPadding: 4; topPadding: 0; bottomPadding: 0
                    spacing: 6
                    text: "Kernel threads"
                    checked: settings.showKernel
                    indicator: Rectangle {
                        implicitWidth: 16; implicitHeight: 16
                        x: kernelCheck.leftPadding
                        y: (kernelCheck.height - height) / 2
                        radius: 4
                        color: kernelCheck.checked ? pal.highlight : pal.base
                        border.width: 1
                        border.color: kernelCheck.checked ? pal.highlight : (win.dark ? "#38ffffff" : "#38000000")
                        Text {
                            anchors.centerIn: parent
                            visible: kernelCheck.checked
                            text: "✓"
                            color: pal.highlightedText
                            font.pixelSize: 11
                            font.bold: true
                        }
                    }
                    onToggled: { settings.showKernel = checked; mon.set_show_kernel(checked); table.refreshRows() }
                }
                Item { Layout.fillWidth: true }
                ToolButton {
                    id: rootBtn
                    Layout.alignment: Qt.AlignVCenter
                    implicitHeight: 28
                    leftPadding: 6; rightPadding: 6; topPadding: 0; bottomPadding: 0
                    icon.width: 16; icon.height: 16
                    background: Rectangle {
                        radius: 5
                        color: rootBtn.checked ? Qt.rgba(pal.highlight.r, pal.highlight.g, pal.highlight.b, 0.28)
                             : (rootBtn.down ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.14)
                             : (rootBtn.hovered ? Qt.rgba(pal.windowText.r, pal.windowText.g, pal.windowText.b, 0.08) : "transparent"))
                        border.width: rootBtn.checked ? 1 : 0
                        border.color: Qt.rgba(pal.highlight.r, pal.highlight.g, pal.highlight.b, 0.65)
                    }
                    // Root mode indicator / switch.
                    icon.name: win.rootActive ? "object-unlocked-symbolic" : "object-locked-symbolic"
                    text: win.rootActive ? "root" : ""
                    checkable: true
                    checked: win.rootActive
                    onClicked: { settings.rootMode = !win.rootActive; mon.set_root_mode(!win.rootActive) }
                    ToolTip.text: win.rootActive
                        ? "Root access is on: every process's disk I/O, GPU use, executable path, environment and open files are visible, and signals to root's processes need no further prompts. Click to turn off."
                        : "Root access is off: other users' (e.g. root's) disk I/O, GPU use, paths, environment and files are hidden by the kernel. Click to turn it on (asks polkit once)."
                    ToolTip.visible: hovered && tips.armed
                    ToolTip.delay: 400
                }
                WindowControls {
                    visible: !win.macOS
                    Layout.fillHeight: true
                    window: win
                    textColor: win.textColor
                    chromeColor: pal.button
                    hoverColor: win.trackColor
                    dividerColor: win.dimColor
                }
            }
        }

        // Collapsible resources section
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: resHead.implicitHeight + 6
            color: resHover.hovered ? Qt.rgba(win.textColor.r, win.textColor.g, win.textColor.b, 0.06) : "transparent"
            HoverHandler { id: resHover }
            TapHandler { onTapped: settings.showResources = !settings.showResources }
            TapHandler { acceptedButtons: Qt.RightButton; onTapped: resMenu.popup() }
            RowLayout {
                id: resHead
                anchors.fill: parent
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                Text { text: (settings.showResources ? "▾ " : "▸ ") + "Resources"; font.family: win.mono.family; font.pointSize: win.mono.pointSize; font.bold: true; color: win.textColor }
                Text {
                    // A one-line summary, mostly useful when collapsed.
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                    font: win.mono
                    color: win.dimColor
                    text: win.summary.replace(/\n/g, "  ·  ")
                }
                Text { text: "r"; font: win.mono; color: win.dimColor }
            }
            MacMenu {
                id: resMenu
                onClosed: tips.disarm()
                MacMenuItem { text: "Graphs"; checkable: true; checked: settings.showCards; onTriggered: settings.showCards = !settings.showCards }
                MacMenuItem { text: "Meters"; checkable: true; checked: settings.showMeters; onTriggered: settings.showMeters = !settings.showMeters }
                MacMenuItem { text: "Combine CPU cores (1)"; checkable: true; checked: settings.cpuCombined; onTriggered: settings.cpuCombined = !settings.cpuCombined }
                MacMenuSeparator {}
                Repeater {
                    // Count-based so the open menu isn't rebuilt by each update.
                    model: win.snap.gpus.length
                    MacMenuItem {
                        readonly property var g: win.snap.gpus[index] || ({})
                        text: "Show GPU" + (index + 1) + " — " + (g.name || "")
                        checkable: true
                        checked: win.hiddenGpus.indexOf(g.pdev) < 0
                        onTriggered: win.setGpuShown(g.pdev, !(win.hiddenGpus.indexOf(g.pdev) < 0))
                    }
                }
            }
        }

        // Which GPUs to show (from the GPU section's "+N hidden" link).
        MacMenu {
            id: gpuChooser
            onClosed: tips.disarm()
            MacMenuItem { text: "GPUs to show"; enabled: false }
            Repeater {
                model: win.snap.gpus.length
                MacMenuItem {
                    readonly property var g: win.allGpus[index] || ({})
                    text: "GPU" + (index + 1) + " — " + (g.name || "") + (g.idle ? "  (idle)" : "")
                    checkable: true
                    checked: win.gpus.some(x => x.pdev === g.pdev)
                    onTriggered: win.setGpuShown(g.pdev, !win.gpus.some(x => x.pdev === g.pdev))
                }
            }
        }

        // One context menu for every GPU card/meter, outside the Repeaters,
        // so updates can't destroy it while it's open.
        MacMenu {
            id: gpuMenu
            onClosed: tips.disarm()
            property string pdev: ""
            property int number: 0
            function openFor(g) { pdev = g.pdev; number = g.number; popup() }
            MacMenuItem { text: "Hide GPU " + gpuMenu.number; onTriggered: win.hideGpu(gpuMenu.pdev) }
            MacMenuItem { text: "GPU view (g)"; onTriggered: win.setView("gpu") }
        }

        // kstats half: graph cards
        RowLayout {
            visible: settings.showResources && settings.showCards
            Layout.fillWidth: true
            Layout.margins: 8
            Layout.bottomMargin: 0
            spacing: 8
            StatCard {
                Layout.fillWidth: true
                title: "CPU"; accent: win.cGreen; textColor: win.textColor; dimColor: win.dimColor; font: win.mono
                value: Fmt.pct(win.snap.cpu.total || 0)
                detail: (win.snap.cpu.temp ? win.snap.cpu.temp.toFixed(0) + "°C · " : "") + "load " + win.snap.load.map(v => v.toFixed(2)).join(" ")
                series: [{ values: win.hist.cpu, color: win.cGreen }]
                maximum: 100
                onClicked: settings.cpuCombined = !settings.cpuCombined
            }
            StatCard {
                Layout.fillWidth: true
                title: "Memory"; accent: win.cYellow; textColor: win.textColor; dimColor: win.dimColor; font: win.mono
                value: win.snap.mem.total ? Fmt.pct(win.snap.mem.used / win.snap.mem.total * 100) : ""
                detail: Fmt.bytes(win.snap.mem.used) + " / " + Fmt.bytes(win.snap.mem.total) + (win.snap.mem.swapUsed > 0 ? " · swap " + Fmt.bytes(win.snap.mem.swapUsed) : "")
                series: [{ values: win.hist.mem, color: win.cYellow }]
                maximum: 100
            }
            // Each GPU, then its VRAM right beside it.
            Repeater {
                model: win.gpus.length * 2
                StatCard {
                    readonly property bool vram: index % 2 === 1
                    readonly property var g: win.gpus[Math.floor(index / 2)] || ({ busy: 0, number: 0, index: 0, vramUsed: 0, vramTotal: 1 })
                    Layout.fillWidth: true
                    title: (vram ? "VRAM " : "GPU ") + g.number
                    accent: vram ? win.cPink : win.cMagenta
                    textColor: win.textColor; dimColor: win.dimColor; font: win.mono
                    collapsible: !vram
                    onCollapseRequested: win.hideGpu(g.pdev)
                    value: vram ? ((g.vramUsed || 0) / Math.max(1, g.vramTotal || 0) * 100).toFixed(0) + "%" : (g.busy || 0).toFixed(0) + "%"
                    detail: vram
                        ? Fmt.bytes(g.vramUsed) + " / " + Fmt.bytes(g.vramTotal) + (g.gttUsed ? " · GTT " + Fmt.bytes(g.gttUsed) : "")
                        : (g.temp ? g.temp.toFixed(0) + "°C" : "") + (g.power ? " · " + g.power.toFixed(0) + "W" : "")
                    series: [{ values: (vram ? win.hist.vram : win.hist.gpu)[g.index] || [], color: vram ? win.cPink : win.cMagenta }]
                    maximum: 100
                    ToolTip.text: (g.name || "") + "\nClick for the GPU view · right-click to hide"
                    ToolTip.visible: gpuHover.hovered && tips.armed
                    ToolTip.delay: 600
                    HoverHandler { id: gpuHover }
                    onClicked: win.setView(win.view === "gpu" ? "tree" : "gpu")
                    TapHandler { acceptedButtons: Qt.RightButton; onTapped: gpuMenu.openFor(parent.g) }
                }
            }
            StatCard {
                Layout.fillWidth: true
                title: "Disk"; accent: win.cCyan; textColor: win.textColor; dimColor: win.dimColor; font: win.mono
                value: Fmt.rate((win.snap.disk.read || 0) + (win.snap.disk.write || 0))
                detail: "R " + Fmt.rate(win.snap.disk.read) + " · W " + Fmt.rate(win.snap.disk.write)
                series: [{ values: win.hist.rd, color: win.cCyan }, { values: win.hist.wr, color: win.cOrange }]
                mirrored: true
            }
            StatCard {
                Layout.fillWidth: true
                title: "Network"; accent: win.cBlue; textColor: win.textColor; dimColor: win.dimColor; font: win.mono
                value: Fmt.rate((win.snap.net.rx || 0) + (win.snap.net.tx || 0))
                detail: "↓ " + Fmt.rate(win.snap.net.rx) + " · ↑ " + Fmt.rate(win.snap.net.tx)
                series: [{ values: win.hist.rx, color: win.cBlue }, { values: win.hist.tx, color: win.cRed }]
                mirrored: true
            }
        }

        // GPU view: amdgpu_top-style panels
        ColumnLayout {
            visible: settings.showResources && win.view === "gpu"
            Layout.fillWidth: true
            Layout.margins: 8
            Layout.bottomMargin: 4
            spacing: 6
            Repeater {
                model: win.gpus.length
                GpuPanel {
                    readonly property var g: win.gpus[index] || ({})
                    Layout.fillWidth: true
                    gpu: g
                    number: g.number || 0
                    history: win.hist.gpu[g.index] || []
                    vramHistory: win.hist.vram[g.index] || []
                    font: win.mono; textColor: win.textColor; dimColor: win.dimColor; trackColor: win.trackColor
                    accent: win.cMagenta; memColor: win.cCyan
                    onHideRequested: win.hideGpu(g.pdev)
                }
            }
            Repeater {
                model: win.hiddenGpuList.length
                HiddenChip {
                    readonly property var g: win.hiddenGpuList[index] || ({})
                    Layout.fillWidth: true
                    inline: true
                    label: "GPU" + g.number + " (" + (g.name || "") + ") is " + (g.reason === "idle" ? "idle" : "hidden")
                    onRestore: win.setGpuShown(g.pdev, true)
                }
            }
        }

        // htop half: meters, as collapsible sections packed into as many
        // columns as fit (each goes into the shortest column so far), so
        // folding one lets the others reflow instead of leaving a hole.
        Item {
            id: meterArea
            visible: settings.showResources && settings.showMeters && win.view !== "gpu"
            Layout.fillWidth: true
            Layout.leftMargin: 8
            Layout.rightMargin: 8
            Layout.topMargin: 6
            Layout.bottomMargin: 4
            implicitHeight: meterRow.implicitHeight
            readonly property real gap: 18
            // {cols, colW, coreCols, columns: [[section, ...], ...]}; replaced
            // only when the arrangement really changes, so sections aren't
            // rebuilt on every update.
            property var plan: ({ cols: 1, colW: 300, coreCols: 2, columns: [["cpu", "mem", "gpu", "storage", "system"]] })
            onWidthChanged: Qt.callLater(win.updatePlan)

            Row {
                id: meterRow
                spacing: meterArea.gap
                Repeater {
                    model: meterArea.plan.columns.length
                    Column {
                        readonly property var names: meterArea.plan.columns[index] || []
                        width: meterArea.plan.colW
                        spacing: 4
                        Repeater {
                            model: parent.names.length
                            Loader {
                                width: meterArea.plan.colW
                                sourceComponent: ({ cpu: cpuSection, mem: memSection, gpu: gpuSection, storage: storageSection, system: systemSection, sensors: sensorsSection })[parent.names[index]]
                            }
                        }
                    }
                }
            }
        }

        Component {
            id: cpuSection
            ColumnLayout {
                spacing: 1
                SectionHeader {
                    Layout.fillWidth: true
                    title: "CPU"
                    open: !settings.cpuCombined
                    summary: win.summaries.cpu || ""
                    onToggled: settings.cpuCombined = !settings.cpuCombined
                }
                Meter {
                    visible: settings.cpuCombined
                    Layout.fillWidth: true
                    font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                    label: "all"
                    labelWidth: 3.5 * win.mono.pointSize
                    segments: [
                        { value: win.snap.cpu.nice || 0, color: win.cBlue },
                        { value: win.snap.cpu.user || 0, color: win.cGreen },
                        { value: win.snap.cpu.system || 0, color: win.cRed },
                        { value: win.snap.cpu.other || 0, color: win.cOrange },
                    ]
                    text: "usr " + Fmt.pct(win.snap.cpu.user) + " sys " + Fmt.pct(win.snap.cpu.system) + "  " + Fmt.pct(win.snap.cpu.total || 0)
                }
                GridLayout {
                    id: coreGrid
                    visible: !settings.cpuCombined
                    Layout.fillWidth: true
                    readonly property int n: win.snap.cpu.cores.length
                    columns: meterArea.plan.coreCols
                    columnSpacing: 10
                    rowSpacing: 1
                    flow: GridLayout.TopToBottom
                    rows: Math.max(1, Math.ceil(n / columns))
                    Repeater {
                        // A count, not the array: meters stay alive and update.
                        model: settings.cpuCombined ? 0 : coreGrid.n
                        Meter {
                            readonly property var c: win.snap.cpu.cores[index] || [0, 0, 0, 0, 0]
                            Layout.fillWidth: true
                            font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                            label: String(index)
                            labelWidth: 3 * win.mono.pointSize
                            segments: [
                                { value: c[1], color: win.cBlue },
                                { value: c[0], color: win.cGreen },
                                { value: c[2], color: win.cRed },
                                { value: c[3], color: win.cOrange },
                            ]
                            text: Fmt.pct(c[0] + c[1] + c[2] + c[3])
                        }
                    }
                }
            }
        }

        Component {
            id: memSection
            ColumnLayout {
                spacing: 1
                SectionHeader {
                    Layout.fillWidth: true
                    title: "Memory"
                    open: win.sectionOpen("mem")
                    summary: win.summaries.mem || ""
                    onToggled: win.toggleSection("mem")
                }
                Meter {
                    visible: win.sectionOpen("mem")
                    Layout.fillWidth: true
                    font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                    label: "Mem"
                    labelWidth: 5 * win.mono.pointSize
                    maximum: win.snap.mem.total || 1
                    segments: [
                        { value: win.snap.mem.used, color: win.cGreen },
                        { value: win.snap.mem.buffers, color: win.cBlue },
                        { value: win.snap.mem.cached, color: win.cYellow },
                    ]
                    text: Fmt.bytes(win.snap.mem.used) + "/" + Fmt.bytes(win.snap.mem.total)
                }
                Meter {
                    Layout.fillWidth: true
                    visible: win.sectionOpen("mem") && (win.snap.mem.swapTotal || 0) > 0
                    font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                    label: "Swp"
                    labelWidth: 5 * win.mono.pointSize
                    maximum: win.snap.mem.swapTotal || 1
                    segments: [{ value: win.snap.mem.swapUsed, color: win.cRed }]
                    text: Fmt.bytes(win.snap.mem.swapUsed) + "/" + Fmt.bytes(win.snap.mem.swapTotal)
                }
            }
        }

        Component {
            id: gpuSection
            ColumnLayout {
                spacing: 1
                SectionHeader {
                    Layout.fillWidth: true
                    title: "GPU"
                    open: win.sectionOpen("gpu")
                    summary: win.summaries.gpu || ""
                    // Hidden GPUs take no space; this link brings them back.
                    actionText: win.hiddenGpuList.length ? "+" + win.hiddenGpuList.length + " hidden" : ""
                    actionTip: win.hiddenGpuList.map(g => "GPU" + g.number + " (" + (g.name || "") + ") — " + g.reason).join("\n") + "\nClick to choose which GPUs to show"
                    onAction: gpuChooser.popup()
                    onToggled: win.toggleSection("gpu")
                }
                Repeater {
                    model: win.sectionOpen("gpu") ? win.gpus.length : 0
                    ColumnLayout {
                        readonly property var g: win.gpus[index] || ({ busy: 0, number: 0 })
                        Layout.fillWidth: true
                        spacing: 1
                        TapHandler { acceptedButtons: Qt.RightButton; onTapped: gpuMenu.openFor(parent.g) }
                        HoverHandler { id: gh }
                        ToolTip.text: (g.name || "") + "\n▾ hides it · the GPU card or g opens the GPU view"
                        ToolTip.visible: gh.hovered && tips.armed
                        ToolTip.delay: 800
                        Text {
                            // One click hides this GPU (it leaves "▸ GPUn hidden · + show").
                            text: "▾ GPU" + parent.g.number + "  " + (parent.g.name || "")
                            font: win.mono
                            color: hideHover.hovered ? win.cMagenta : win.dimColor
                            Layout.fillWidth: true
                            elide: Text.ElideRight
                            HoverHandler { id: hideHover; cursorShape: Qt.PointingHandCursor }
                            TapHandler { onTapped: win.hideGpu(parent.parent.g.pdev) }
                        }
                        Meter {
                            Layout.fillWidth: true
                            font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                            label: "busy"
                            labelWidth: 5 * win.mono.pointSize
                            segments: [{ value: parent.g.busy || 0, color: win.cMagenta }]
                            text: (parent.g.busy || 0).toFixed(0) + "%" + (parent.g.temp ? " " + parent.g.temp.toFixed(0) + "°C" : "") + (parent.g.power ? " " + parent.g.power.toFixed(0) + "W" : "")
                        }
                        Meter {
                            Layout.fillWidth: true
                            font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                            label: "VRAM"
                            labelWidth: 5 * win.mono.pointSize
                            maximum: parent.g.vramTotal || 1
                            segments: [{ value: parent.g.vramUsed || 0, color: win.cPink }]
                            text: Fmt.bytes(parent.g.vramUsed) + "/" + Fmt.bytes(parent.g.vramTotal)
                        }
                    }
                }

            }
        }

        Component {
            id: storageSection
            ColumnLayout {
                spacing: 1
                SectionHeader {
                    Layout.fillWidth: true
                    title: "Storage"
                    open: win.sectionOpen("storage")
                    readonly property var fs: win.snap.disk.filesystems || []
                    summary: win.summaries.storage || ""
                    onToggled: win.toggleSection("storage")
                }
                Repeater {
                    model: win.sectionOpen("storage") ? (win.snap.disk.filesystems || []).length : 0
                    Meter {
                        readonly property var f: win.snap.disk.filesystems[index] || ({ used: 0, total: 1, mount: "" })
                        Layout.fillWidth: true
                        font: win.mono; textColor: win.textColor; trackColor: win.trackColor
                        label: f.mount
                        labelWidth: 10.5 * win.mono.pointSize
                        maximum: f.total || 1
                        segments: [{ value: f.used, color: f.used / f.total > 0.9 ? win.cRed : win.cCyan }]
                        text: Fmt.bytes(f.used) + "/" + Fmt.bytes(f.total)
                        ToolTip.text: f.mount + "  ·  " + (f.device || "") + " (" + (f.type || "") + ")"
                        ToolTip.visible: fsHover.hovered && tips.armed
                        ToolTip.delay: 500
                        HoverHandler { id: fsHover }
                    }
                }
            }
        }

        Component {
            id: sensorsSection
            ColumnLayout {
                spacing: 2
                SectionHeader {
                    Layout.fillWidth: true
                    title: "Sensors"
                    open: win.sectionOpen("sensors")
                    readonly property var temps: (win.snap.sensors || []).filter(x => x.kind === "temp").map(x => x.value)
                    readonly property var fans: (win.snap.sensors || []).filter(x => x.kind === "fan")
                    summary: win.summaries.sensors || ""
                    onToggled: win.toggleSection("sensors")
                }
                Repeater {
                    model: win.sectionOpen("sensors") ? win.sensorGroups.length : 0
                    RowLayout {
                        readonly property var grp: win.sensorGroups[index] || ({ dev: "", rawDev: "", items: [] })
                        Layout.fillWidth: true
                        spacing: 5
                        Text {
                            Layout.preferredWidth: 64
                            Layout.maximumWidth: 64
                            Layout.alignment: Qt.AlignTop
                            topPadding: 1
                            text: grp.dev
                            font.family: win.mono.family
                            font.pointSize: win.mono.pointSize
                            font.bold: true
                            color: win.cCyan
                            elide: Text.ElideRight
                            HoverHandler { id: devHover }
                            ToolTip.visible: devHover.hovered
                            ToolTip.delay: 400
                            ToolTip.text: grp.rawDev
                        }
                        Flow {
                            Layout.fillWidth: true
                            spacing: 3
                            Repeater {
                                model: grp.items.length
                                Rectangle {
                                    readonly property var it: grp.items[index] || ({ label: "", rawLabel: "", kind: "temp", value: 0 })
                                    width: chipTxt.implicitWidth + 6
                                    height: chipTxt.implicitHeight + 1
                                    radius: 3
                                    color: win.darkBase ? Qt.rgba(1, 1, 1, 0.055) : Qt.rgba(0, 0, 0, 0.05)
                                    border.width: 1
                                    border.color: win.darkBase ? Qt.rgba(1, 1, 1, 0.09) : Qt.rgba(0, 0, 0, 0.09)
                                    Text {
                                        id: chipTxt
                                        anchors.centerIn: parent
                                        font: win.mono
                                        textFormat: Text.StyledText
                                        text: "<font color='" + win.dimColor + "'>" + it.label + "</font>&nbsp;"
                                            + (it.kind === "fan"
                                                ? "<font color='" + win.cBlue + "'><b>" + it.value.toFixed(0) + "rpm</b></font>"
                                                : "<font color='" + win.tempColor(it.value) + "'><b>" + it.value.toFixed(0) + "°</b></font>")
                                    }
                                    HoverHandler { id: chipHover }
                                    ToolTip.visible: chipHover.hovered
                                    ToolTip.delay: 450
                                    ToolTip.text: grp.rawDev + " · " + it.rawLabel + ": " + (it.kind === "fan" ? it.value.toFixed(0) + " rpm" : it.value.toFixed(1) + "°C")
                                }
                            }
                        }
                    }
                }
            }
        }

        Component {
            id: systemSection
            ColumnLayout {
                spacing: 1
                SectionHeader {
                    Layout.fillWidth: true
                    title: "System"
                    open: win.sectionOpen("system")
                    readonly property var p: win.snap.procs
                    summary: win.summaries.system || ""
                    onToggled: win.toggleSection("system")
                }
                Text {
                    visible: win.sectionOpen("system")
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                    font: win.mono
                    color: win.textColor
                    textFormat: Text.StyledText
                    readonly property var p: win.snap.procs
                    text: "<font color='" + win.cCyan + "'>Tasks:</font> <b>" + (p.tasks || 0) + "</b>, " + (p.threads || 0) + " thr, "
                        + (p.kthreads || 0) + " kthr; <font color='" + win.cGreen + "'><b>" + (p.running || 0) + "</b> running</font>"
                        + (p.containers ? "; <font color='" + win.cMagenta + "'><b>" + p.containers + "</b> containers</font>" : "")
                }
                Text {
                    visible: win.sectionOpen("system")
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                    font: win.mono
                    color: win.textColor
                    textFormat: Text.StyledText
                    text: "<font color='" + win.cCyan + "'>Load:</font> <b>" + win.snap.load.map(v => v.toFixed(2)).join(" ") + "</b>"
                        + "  <font color='" + win.cCyan + "'>Up:</font> <b>" + Fmt.uptime(win.snap.uptime) + "</b>"
                }
                Text {
                    visible: win.sectionOpen("system")
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    font: win.mono
                    color: win.textColor
                    textFormat: Text.StyledText
                    text: {
                        let s = "<font color='" + win.cCyan + "'>Net:</font> "
                        const ifs = (win.snap.net.interfaces || []).filter(i => i.physical)
                        s += ifs.map(i => "<b>" + i.name + "</b> ↓" + Fmt.rate(i.rx) + " ↑" + Fmt.rate(i.tx)).join("  ")
                        return s
                    }
                }
            }
        }

        // Focus mode bar: where the focused process sits, and the way out.
        Rectangle {
            visible: !!win.focusInfo
            Layout.fillWidth: true
            implicitHeight: focusRow.implicitHeight + 8
            color: Qt.rgba(win.cCyan.r, win.cCyan.g, win.cCyan.b, 0.14)
            RowLayout {
                id: focusRow
                anchors.fill: parent
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                spacing: 6
                // Root of the breadcrumb: click to show everything again.
                Text {
                    text: "⌂ All"
                    font.family: win.mono.family
                    font.pointSize: win.mono.pointSize
                    font.bold: true
                    font.underline: allHover.hovered
                    color: allHover.hovered ? win.cCyan : win.textColor
                    HoverHandler { id: allHover; cursorShape: Qt.PointingHandCursor }
                    TapHandler { onTapped: mon.set_focus(0) }
                    ToolTip.text: "Show all processes again (Esc)"
                    ToolTip.visible: allHover.hovered && tips.armed
                    ToolTip.delay: 500
                }
                Text { text: "▸"; font: win.mono; color: win.dimColor }
                // Breadcrumb: click an ancestor to widen the focus to it.
                Repeater {
                    model: win.focusInfo ? win.focusInfo.chain.length : 0
                    Row {
                        spacing: 6
                        readonly property var a: win.focusInfo ? win.focusInfo.chain[index] : ({})
                        Text {
                            text: parent.a.name || ""
                            font.family: win.mono.family
                            font.pointSize: win.mono.pointSize
                            font.underline: crumbHover.hovered
                            color: crumbHover.hovered ? win.cCyan : win.dimColor
                            HoverHandler { id: crumbHover; cursorShape: Qt.PointingHandCursor }
                            TapHandler { onTapped: mon.set_focus(parent.parent.a.pid) }
                            ToolTip.text: "Focus on PID " + parent.a.pid + " instead"
                            ToolTip.visible: crumbHover.hovered && tips.armed
                            ToolTip.delay: 500
                        }
                        Text { text: "▸"; font: win.mono; color: win.dimColor }
                    }
                }
                Text {
                    text: win.focusInfo ? win.focusInfo.name + "  (PID " + win.focusInfo.pid + ", " + win.focusInfo.count + " processes)" : ""
                    font.family: win.mono.family
                    font.pointSize: win.mono.pointSize
                    font.bold: true
                    color: win.textColor
                }
                Item { Layout.fillWidth: true }
                ToolButton {
                    icon.name: "window-close-symbolic"
                    text: "Show everything (Esc)"
                    font: win.mono
                    onClicked: mon.set_focus(0)
                }
            }
        }

        // The process table
        ProcessTable {
            id: table
            focusPid: win.focusInfo ? win.focusInfo.pid : 0
            Layout.fillWidth: true
            Layout.fillHeight: true
            monitor: mon
            view: win.view
            focus: true
            font: win.mono
            textColor: win.textColor
            dimColor: win.dimColor
            baseColor: pal.base
            altColor: pal.alternateBase
            highlightColor: pal.highlight
            highlightTextColor: pal.highlightedText
            showContainerColumn: win.view !== "containers" && (win.snap.procs.containers || 0) > 0
            onNotice: (text) => win.showStatus(text)
            onShowDetails: (pid) => details.openFor(pid)
            widthOverride: { try { return JSON.parse(settings.columnWidths) } catch (e) { return ({}) } }
            onWidthOverrideChanged: settings.columnWidths = JSON.stringify(widthOverride)
            columnOrder: { try { return JSON.parse(settings.columnOrder) } catch (e) { return [] } }
            onColumnOrderChanged: settings.columnOrder = JSON.stringify(columnOrder)
            onSortKeyChanged: settings.sortKey = sortKey
            onSortDescChanged: settings.sortDesc = sortDesc
            onCurrentKeyChanged: if (restored) { settings.selectedKey = currentKey; viewSave.restart() }
            onScrollMoved: viewSave.restart()
            letterHandler: win.letterKey
            hiddenColumns: settings.hiddenColumns.split(",").filter(x => x.length > 0)
            onHiddenColumnsChanged: settings.hiddenColumns = hiddenColumns.join(",")
            shortenStorePaths: settings.shortenStorePaths
            tintColumns: settings.tintColumns
            onShortenStorePathsChanged: settings.shortenStorePaths = shortenStorePaths
            storeStyle: settings.storeStyle
            onStoreStyleChanged: settings.storeStyle = storeStyle
        }

        // htop's function-key bar
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: keysRow.implicitHeight + 4
            color: win.dark ? "#16261c" : "#dcefe2"
            RowLayout {
                id: keysRow
                anchors.fill: parent
                anchors.leftMargin: 4
                anchors.rightMargin: 8
                spacing: 0
                Repeater {
                    model: [
                        { k: "F1", t: "Help", a: () => helpDialog.open() },
                        { k: "F3", t: "Search", a: () => filterField.forceActiveFocus() },
                        { k: "F5", t: win.view === "tree" ? "List" : "Tree", a: () => win.setView(win.view === "tree" ? "flat" : "tree") },
                        { k: "c", t: "Containers", a: () => win.setView(win.view === "containers" ? "tree" : "containers") },
                        { k: "g", t: "GPU", a: () => win.setView(win.view === "gpu" ? "tree" : "gpu") },
                        { k: "F7", t: "Nice-", a: () => table.renice(-1) },
                        { k: "F8", t: "Nice+", a: () => table.renice(1) },
                        { k: "F9", t: "Kill", a: () => table.openMenu(table.width / 3, table.height / 3) },
                        { k: "F10", t: "Hide", a: () => win.hide() },
                    ]
                    Row {
                        spacing: 0
                        Rectangle {
                            width: kt.implicitWidth + 6; height: kt.implicitHeight + 2
                            color: "transparent"
                            Text { id: kt; anchors.centerIn: parent; text: modelData.k; font.family: win.mono.family; font.pointSize: win.mono.pointSize; font.bold: true; color: win.textColor }
                        }
                        Rectangle {
                            width: tt.implicitWidth + 12; height: tt.implicitHeight + 2
                            color: "#2e9e5b"
                            Text { id: tt; anchors.centerIn: parent; text: modelData.t; font: win.mono; color: "#0d1a12" }
                            MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: modelData.a() }
                        }
                    }
                }
                Item { Layout.fillWidth: true }
                Text {
                    visible: win.held
                    text: "⏸ held · Space resumes  "
                    font: win.mono
                    color: win.dimColor
                }
                Text {
                    id: statusLine
                    text: win.status
                    font: win.mono
                    color: win.cYellow
                    elide: Text.ElideLeft
                    Layout.maximumWidth: win.width * 0.45
                    // Cut short: hovering shows it all (and keeps it up).
                    HoverHandler {
                        id: statusHover
                        onHoveredChanged: if (hovered) statusTimer.stop(); else if (win.status !== "") statusTimer.restart()
                    }
                    ToolTip.text: win.status
                    ToolTip.visible: statusHover.hovered && tips.armed && statusLine.truncated
                    ToolTip.delay: 300
                }
            }
        }
    }

    // ---- details dialog --------------------------------------------------
    Dialog {
        id: details
        onClosed: tips.disarm()
        property var info: ({})
        property string envFilter: ""
        property bool asking: false
        function openFor(pid) {
            info = JSON.parse(mon.details(pid))
            envFilter = ""
            asking = false
            tabs.currentIndex = 0
            open()
        }
        function askRoot() {
            asking = true
            mon.inspect_as_root(info.pid)
        }
        Connections {
            target: mon
            function onInspected(json) {
                const r = JSON.parse(json)
                if (r.pid !== details.info.pid) return
                details.asking = false
                if (r.error) { win.showStatus(r.error); return }
                details.info = Object.assign({}, details.info, { environ: r.environ, files: r.files })
            }
        }
        title: "PID " + (info.pid || "") + " — " + (info.name || "")
        anchors.centerIn: parent
        width: Math.min(win.width - 80, 1000)
        height: Math.min(win.height - 80, 760)
        standardButtons: Dialog.Close
        modal: true

        // What a tab shows when the kernel hides the data.
        component NeedsRoot: ColumnLayout {
            property string what
            spacing: 10
            Label { text: "The kernel only shows a process's " + what + " to its owner or root."; color: win.dimColor }
            Button {
                text: details.asking ? "Waiting for authorization…" : "Read as root…"
                icon.name: "object-locked-symbolic"
                enabled: !details.asking
                onClicked: details.askRoot()
            }
            Label { text: "Or turn on Root access in ⋮ Menu to see everything without asking again."; color: win.dimColor; font.italic: true }
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 6
            TabBar {
                id: tabs
                Layout.fillWidth: true
                TabButton { text: "Overview" }
                TabButton { text: "Environment" + (details.info.environ ? " (" + details.info.environ.length + ")" : "") }
                TabButton { text: "Open files" + (details.info.files ? " (" + details.info.files.length + ")" : "") }
            }
            // Pages anchored to fill this area, shown by tab (StackLayout kept
            // a page hidden at first layout at a stale small size).
            Item {
                id: tabPages
                Layout.fillWidth: true
                Layout.fillHeight: true

                // ---- Overview
                ScrollView {
                    id: overviewScroll
                    anchors.fill: parent
                    visible: tabs.currentIndex === 0
                    clip: true
                    ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }
                    KineticScroll { view: overviewScroll; step: 72 }
                    GridLayout {
                        width: details.availableWidth - 20
                        columns: 2
                        columnSpacing: 12
                        rowSpacing: 4
                        Repeater {
                            model: [
                                ["Command", details.info.command],
                                ["Executable", details.info.exe],
                                ["Working dir", details.info.cwd],
                                ["State", details.info.state],
                                ["Parent PID", details.info.ppid],
                                ["Threads", details.info.threads],
                                ["Open files", details.info.files ? details.info.files.length : (details.info.fds < 0 ? "(needs root)" : details.info.fds)],
                                ["UIDs", details.info.uid],
                                ["Peak VM / swap", (details.info.vmPeak || "-") + " / " + (details.info.vmSwap || "-")],
                                ["Disk read / write", details.info.readBytes == null ? "(needs root)" : Fmt.bytes(details.info.readBytes) + " / " + Fmt.bytes(details.info.writeBytes)],
                                ["Context switches", (details.info.ctxtVoluntary || "-") + " voluntary, " + (details.info.ctxtInvoluntary || "-") + " forced"],
                                ["cgroup", details.info.cgroup],
                                ["Container", details.info.containerId ? (details.info.containerName || "?") + "  (" + details.info.engine + ")" : "—"],
                                ["Image", details.info.containerImage || "—"],
                                ["Container ID", details.info.containerId ? details.info.containerId.slice(0, 12) : "—"],
                                ["GPU", details.info.gpus ? "GPU" + details.info.gpus + " · VRAM " + Fmt.bytes(details.info.vram) + " · GTT " + Fmt.bytes(details.info.gtt)
                                    + " · GFX/CMP/DMA/DEC/ENC " + (details.info.gpuEngines || []).map(v => v.toFixed(0) + "%").join(" / ") : "—"],
                            ]
                            delegate: Item {
                                Layout.columnSpan: 2
                                Layout.fillWidth: true
                                implicitHeight: Math.max(k.implicitHeight, v.implicitHeight)
                                Label { id: k; text: modelData[0]; color: win.dimColor; width: 140 }
                                TextEdit {
                                    id: v
                                    readonly property bool isCommand: modelData[0] === "Command"
                                    x: 150
                                    width: parent.width - 150
                                    // The command reads as in its tooltip: full path, one
                                    // argument per line, coloured.
                                    textFormat: isCommand ? TextEdit.RichText : TextEdit.PlainText
                                    text: isCommand
                                        ? "<span style='font-family:" + win.mono.family + "'>" + table.prettyCommand(details.info.command || "", details.info.exe || "") + "</span>"
                                        : (modelData[1] === undefined || modelData[1] === null ? "" : String(modelData[1]))
                                    readOnly: true
                                    selectByMouse: true
                                    wrapMode: TextEdit.WrapAnywhere
                                    color: win.textColor
                                    font: win.mono
                                }
                            }
                        }
                    }
                }

                // ---- Environment
                ColumnLayout {
                    anchors.fill: parent
                    visible: tabs.currentIndex === 1
                    spacing: 6
                    NeedsRoot { visible: !details.info.environ; what: "environment" }
                    TextField {
                        visible: !!details.info.environ
                        Layout.fillWidth: true
                        placeholderText: "Filter variables"
                        text: details.envFilter
                        onTextChanged: details.envFilter = text
                    }
                    ListView {
                        visible: !!details.info.environ
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        id: envList
                        KineticScroll { view: envList; step: 72 }
                        KineticScroll { view: envList; orientation: Qt.Horizontal }
                        model: (details.info.environ || []).filter(kv => !details.envFilter
                            || (kv[0] + "=" + kv[1]).toLowerCase().indexOf(details.envFilter.toLowerCase()) >= 0)
                        ScrollBar.vertical: ScrollBar {}
                        delegate: TextEdit {
                            required property var modelData
                            width: ListView.view ? ListView.view.width - 14 : 400
                            readOnly: true
                            selectByMouse: true
                            wrapMode: TextEdit.WrapAnywhere
                            textFormat: TextEdit.RichText
                            font: win.mono
                            color: win.textColor
                            // NAME=value, with PATH-like lists one entry per line.
                            text: "<span style='font-family:" + win.mono.family + "'>" + mon.env_html(modelData[0], modelData[1]) + "</span>"
                        }
                    }
                }

                // ---- Open files
                ColumnLayout {
                    anchors.fill: parent
                    visible: tabs.currentIndex === 2
                    spacing: 6
                    NeedsRoot { visible: !details.info.files; what: "open files" }
                    ListView {
                        visible: !!details.info.files
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        id: filesList
                        KineticScroll { view: filesList; step: 72 }
                        KineticScroll { view: filesList; orientation: Qt.Horizontal }
                        model: details.info.files || []
                        ScrollBar.vertical: ScrollBar {}
                        delegate: Row {
                            required property var modelData
                            spacing: 10
                            Text { width: 5 * win.mono.pointSize; horizontalAlignment: Text.AlignRight; text: modelData.fd; font: win.mono; color: win.dimColor }
                            Text {
                                width: 8 * win.mono.pointSize
                                text: modelData.kind
                                font: win.mono
                                color: ({ socket: win.cBlue, pipe: win.cYellow, device: win.cMagenta, anon: win.dimColor, memfd: win.dimColor })[modelData.kind] || win.cGreen
                            }
                            TextEdit {
                                text: modelData.target
                                readOnly: true
                                selectByMouse: true
                                font: win.mono
                                color: win.textColor
                            }
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: helpDialog
        onClosed: tips.disarm()
        title: "treetop keys"
        anchors.centerIn: parent
        standardButtons: Dialog.Close
        modal: true
        Label {
            font: win.mono
            text: mon.help_text()
        }
    }

    Dialog {
        id: aboutDialog
        onClosed: tips.disarm()
        title: "About treetop"
        anchors.centerIn: parent
        standardButtons: Dialog.Close
        modal: true
        ColumnLayout {
            spacing: 8
            Image {
                Layout.alignment: Qt.AlignHCenter
                source: "qrc:/qt/qml/com/benwbooth/treetop/qml/treetop.svg"
                sourceSize: Qt.size(64, 64)
            }
            Label { Layout.alignment: Qt.AlignHCenter; text: "treetop " + Qt.application.version; font.bold: true; font.pointSize: win.font.pointSize * 1.3 }
            Label { Layout.alignment: Qt.AlignHCenter; text: "A system monitor: processes, containers, GPUs and resources." }
            Label {
                Layout.alignment: Qt.AlignHCenter
                text: "<a href='https://github.com/benwbooth/treetop'>github.com/benwbooth/treetop</a>"
                onLinkActivated: link => Qt.openUrlExternally(link)
                HoverHandler { cursorShape: Qt.PointingHandCursor }
            }
        }
    }

    // Without the system frame, strips along the edges resize the window
    // (the shared ChromeResizeEdges, as every app).
    ChromeResizeEdges { anchors.fill: parent; z: 10000; window: win; visible: !win.macOS && win.visibility !== Window.Maximized && win.visibility !== Window.FullScreen }
}
