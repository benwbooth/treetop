#include "ben_common.hpp"

El ui_main_window__menu_item(const ben::String& label, const ben::String& shortcut, bool checked, const ben::String& action) {
  BEN_TRACE_FN("ui_main_window__menu_item", "src/ui_main_window.ben", 20);
  BEN_TRACE_LINE(21);
  auto mark = ben::String("  ");
  BEN_TRACE_LINE(22);
  if (checked) {
    mark = ben::String("✓ ");
  }
  BEN_TRACE_LINE(24);
  ben::Array<El> ch = [&]() { auto _v0 = ui__Label((ben::to_str(mark) + ben::to_str(label)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(238LL), static_cast<int64_t>(244LL)), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(27);
  if ((!shortcut.empty())) {
    ch.push_back(ui__Label(shortcut, static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(48LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(144LL), static_cast<int64_t>(152LL), static_cast<int64_t>(164LL)), ben::String("")));
  }
  BEN_TRACE_LINE(29);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(5LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, action, ch);
}

El ui_main_window__glass_popup(int64_t x, int64_t y, int64_t width, const ben::Array<El>& items) {
  BEN_TRACE_FN("ui_main_window__glass_popup", "src/ui_main_window.ben", 31);
  BEN_TRACE_LINE(32);
  auto glass_bg = ui__rgba(static_cast<int64_t>(26LL), static_cast<int64_t>(28LL), static_cast<int64_t>(34LL), static_cast<int64_t>(222LL));
  BEN_TRACE_LINE(33);
  auto glass_rim = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(34);
  auto card = ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), width, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), glass_bg, glass_rim, ben::String(""), items);
  BEN_TRACE_LINE(35);
  return ui__Popup(x, y, width, ben::String("popup:close"), [&]() { auto _v0 = ben::move(card); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_main_window__render_view_dropdown(const Monitor& m) {
  BEN_TRACE_FN("ui_main_window__render_view_dropdown", "src/ui_main_window.ben", 37);
  BEN_TRACE_LINE(38);
  ben::Array<El> items = ben::make_arr_or_tup(ui_main_window__menu_item(ben::String("Process Tree"), ben::String("t"), (m.cfg.view == ben::String("tree")), ben::String("view:tree")), ui_main_window__menu_item(ben::String("List"), ben::String("F5"), (m.cfg.view == ben::String("flat")), ben::String("view:flat")), ui_main_window__menu_item(ben::String("Containers"), ben::String("c"), (m.cfg.view == ben::String("containers")), ben::String("view:containers")), ui_main_window__menu_item(ben::String("GPU"), ben::String("g"), (m.cfg.view == ben::String("gpu")), ben::String("view:gpu")));
  BEN_TRACE_LINE(44);
  return ui_main_window__glass_popup(static_cast<int64_t>(46LL), static_cast<int64_t>(42LL), static_cast<int64_t>(196LL), items);
}

El ui_main_window__render_app_menu(const Monitor& m) {
  BEN_TRACE_FN("ui_main_window__render_app_menu", "src/ui_main_window.ben", 46);
  BEN_TRACE_LINE(47);
  ben::Array<El> items = ben::make_arr_or_tup(ui__Label(ben::String("  View"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(136LL), static_cast<int64_t>(144LL), static_cast<int64_t>(156LL)), ben::String("")), ui_main_window__menu_item(ben::String("Process Tree"), ben::String("t"), (m.cfg.view == ben::String("tree")), ben::String("view:tree")), ui_main_window__menu_item(ben::String("List"), ben::String("F5"), (m.cfg.view == ben::String("flat")), ben::String("view:flat")), ui_main_window__menu_item(ben::String("Containers"), ben::String("c"), (m.cfg.view == ben::String("containers")), ben::String("view:containers")), ui_main_window__menu_item(ben::String("GPU View"), ben::String("g"), (m.cfg.view == ben::String("gpu")), ben::String("view:gpu")), ui__Divider(), ui_main_window__menu_item(ben::String("Hold List"), ben::String("Space"), m.held, ben::String("action:hold")), ui_main_window__menu_item(ben::String("Show Resources"), ben::String("r"), m.cfg.show_resources, ben::String("action:toggle_resources")), ui_main_window__menu_item(ben::String("Graphs"), ben::String(""), m.cfg.show_cards, ben::String("action:toggle_cards")), ui_main_window__menu_item(ben::String("Meters"), ben::String("m"), m.cfg.show_meters, ben::String("action:toggle_meters")), ui_main_window__menu_item(ben::String("Combine CPU Cores"), ben::String("1"), m.cfg.cpu_combined, ben::String("action:toggle_cpu_combined")), ui_main_window__menu_item(ben::String("Tint Resource Columns"), ben::String(""), m.cfg.tint_columns, ben::String("action:toggle_tint")), ui_main_window__menu_item(ben::String("Kernel Threads"), ben::String("K"), m.cfg.show_kernel, ben::String("action:toggle_kernel")), ui__Divider(), ui__Label(ben::String("  Sort By"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(136LL), static_cast<int64_t>(144LL), static_cast<int64_t>(156LL)), ben::String("")), ui_main_window__menu_item(ben::String("CPU%"), ben::String("P"), (m.cfg.sort_key == ben::String("cpu")), ben::String("sort:cpu")), ui_main_window__menu_item(ben::String("Memory%"), ben::String("M"), (m.cfg.sort_key == ben::String("mem")), ben::String("sort:mem")), ui_main_window__menu_item(ben::String("PID"), ben::String(""), (m.cfg.sort_key == ben::String("pid")), ben::String("sort:pid")), ui_main_window__menu_item(ben::String("Disk I/O"), ben::String(""), (m.cfg.sort_key == ben::String("io")), ben::String("sort:io")), ui__Divider(), ui_main_window__menu_item(ben::String("Start in Tray at Login"), ben::String(""), false, ben::String("action:autostart")), ui_main_window__menu_item(ben::String("Keyboard Shortcuts"), ben::String("F1"), false, ben::String("action:help")), ui_main_window__menu_item(ben::String("Quit treetop"), ben::String("q"), false, ben::String("window:close")));
  BEN_TRACE_LINE(72);
  return ui_main_window__glass_popup(static_cast<int64_t>(8LL), static_cast<int64_t>(42LL), static_cast<int64_t>(260LL), items);
}

El ui_main_window__render_columns_menu(const Monitor& m, int64_t win_w) {
  BEN_TRACE_FN("ui_main_window__render_columns_menu", "src/ui_main_window.ben", 74);
  BEN_TRACE_LINE(75);
  ben::Array<El> items = [&]() { auto _v0 = ui__Label(ben::String("  Columns (toggle / reorder / resize)"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(136LL), static_cast<int64_t>(144LL), static_cast<int64_t>(156LL)), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(78);
  { auto __ben_iter = m.col_order;
  for (const auto& key : __ben_iter) {
    if ((key != ben::String("cmd"))) {
      auto vis = (!Monitor__is_col_hidden(m, key));
      auto mark = ben::String("  ");
      if (vis) {
        mark = ben::String("✓ ");
      }
      items.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(mark) + ben::to_str(key.to_upper())), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(238LL), static_cast<int64_t>(244LL)), (ben::String("col:toggle:") + ben::to_str(key))), ui__Button(ben::String("◀"), static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(2LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(60LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("col:left:") + ben::to_str(key))), ui__Button(ben::String("▶"), static_cast<int64_t>(24LL), static_cast<int64_t>(20LL), static_cast<int64_t>(2LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(60LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("col:right:") + ben::to_str(key))), ui__Button(ben::String("−"), static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(2LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(60LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("col:narrow:") + ben::to_str(key))), ui__Button(ben::String("+"), static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(2LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(60LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("col:widen:") + ben::to_str(key))))));
    }
  } }
  BEN_TRACE_LINE(91);
  auto px = (win_w - static_cast<int64_t>(270LL));
  BEN_TRACE_LINE(92);
  if ((px < static_cast<int64_t>(120LL))) {
    px = static_cast<int64_t>(120LL);
  }
  BEN_TRACE_LINE(94);
  return ui_main_window__glass_popup(px, static_cast<int64_t>(96LL), static_cast<int64_t>(260LL), items);
}

El ui_main_window__render_signal_menu(const Monitor& m, int64_t win_w) {
  BEN_TRACE_FN("ui_main_window__render_signal_menu", "src/ui_main_window.ben", 96);
  BEN_TRACE_LINE(97);
  auto pid = m.selected_pid;
  BEN_TRACE_LINE(98);
  if (((pid <= static_cast<int64_t>(0LL)) && (!m.snap.procs.empty()))) {
    pid = ben::get_idx<0>(m.snap.procs).pid;
  }
  BEN_TRACE_LINE(100);
  ben::Array<El> items = ben::make_arr_or_tup(ui__Label((ben::String("  Send Signal to PID ") + ben::to_str(pid)), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(238LL), static_cast<int64_t>(244LL)), ben::String("")), ui__Divider());
  BEN_TRACE_LINE(104);
  { auto __ben_iter = core_actions__signal_list();
  for (const auto& sg : __ben_iter) {
    items.push_back(ui_main_window__menu_item((ben::String("SIG") + ben::to_str(sg.name) + ben::String("  —  ") + ben::to_str(sg.desc)), ben::to_str(sg.num), false, (ben::String("sig:") + ben::to_str(sg.num) + ben::String(":") + ben::to_str(pid))));
  } }
  BEN_TRACE_LINE(106);
  auto px = ((win_w - static_cast<int64_t>(280LL)) / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(107);
  if ((px < static_cast<int64_t>(40LL))) {
    px = static_cast<int64_t>(40LL);
  }
  BEN_TRACE_LINE(109);
  return ui_main_window__glass_popup(px, static_cast<int64_t>(120LL), static_cast<int64_t>(280LL), items);
}

El ui_main_window__render_cores(const ben::Array<CpuShare>& cores) {
  BEN_TRACE_FN("ui_main_window__render_cores", "src/ui_main_window.ben", 111);
  BEN_TRACE_LINE(112);
  auto half = ((__ben_field_or_len(cores) + static_cast<int64_t>(1LL)) / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(113);
  ben::Array<El> left_els;
  BEN_TRACE_LINE(114);
  ben::Array<El> right_els;
  BEN_TRACE_LINE(115);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(116);
  while ((i < __ben_field_or_len(cores))) {
    auto c = cores[i];
    auto el = ui_meter__render(ben::to_str(i), (ben::to_str(c.nice) + ben::String(":79,143,224;") + ben::to_str(c.user) + ben::String(":67,201,107;") + ben::to_str(c.sys) + ben::String(":224,90,79;") + ben::to_str(c.other) + ben::String(":224,137,79")), (ben::to_str(c.busy) + ben::String("%")), static_cast<int64_t>(26LL));
    if ((i < half)) {
      left_els.push_back(el);
    } else {
      right_els.push_back(el);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(124);
  return ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, left_els), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, right_els)));
}

El ui_main_window__render_detail_drawer(const Monitor& m) {
  BEN_TRACE_FN("ui_main_window__render_detail_drawer", "src/ui_main_window.ben", 129);
  BEN_TRACE_LINE(130);
  auto d = m.detail;
  BEN_TRACE_LINE(131);
  ben::Array<El> ch = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Process Details — PID ") + ben::to_str(d.pid) + ben::String(": ") + ben::to_str(d.name)), static_cast<int64_t>(12LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(240LL), static_cast<int64_t>(242LL), static_cast<int64_t>(248LL)), ben::String("")), ui__Button(ben::String("Focus Tree"), static_cast<int64_t>(82LL), static_cast<int64_t>(22LL), static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(62LL), static_cast<int64_t>(82LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("proc:focus:") + ben::to_str(d.pid))), ui__Button(ben::String("TERM"), static_cast<int64_t>(52LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(140LL), static_cast<int64_t>(56LL), static_cast<int64_t>(56LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("sig:15:") + ben::to_str(d.pid))), ui__Button(ben::String("KILL"), static_cast<int64_t>(50LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(168LL), static_cast<int64_t>(42LL), static_cast<int64_t>(42LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("sig:9:") + ben::to_str(d.pid))), ui__Button(ben::String("STOP"), static_cast<int64_t>(52LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(96LL), static_cast<int64_t>(76LL), static_cast<int64_t>(42LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("sig:19:") + ben::to_str(d.pid))), ui__Button(ben::String("CONT"), static_cast<int64_t>(52LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(106LL), static_cast<int64_t>(68LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("sig:18:") + ben::to_str(d.pid))), ui__Button(ben::String("Nice +1"), static_cast<int64_t>(62LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(56LL), static_cast<int64_t>(64LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("nice:up:") + ben::to_str(d.pid))), ui__Button(ben::String("Nice -1"), static_cast<int64_t>(62LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(56LL), static_cast<int64_t>(64LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("nice:down:") + ben::to_str(d.pid))), ui__Button(ben::String("×"), static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), static_cast<int64_t>(2LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(62LL), static_cast<int64_t>(70LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("proc:close_detail")))), ui__Label((ben::String("State: ") + ben::to_str(d.state) + ben::String("  ·  Threads: ") + ben::to_str(d.threads) + ben::String("  ·  RSS: ") + ben::to_str(core_format__kib_human(d.rss_kib)) + ben::String("  ·  Unit: ") + ben::to_str(d.unit) + ben::String("  ·  FDs: ") + ben::to_str(d.fd_count) + ben::String("  ·  Env: ") + ben::to_str(d.env_count)), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(180LL), static_cast<int64_t>(188LL), static_cast<int64_t>(200LL)), ben::String("")));
  BEN_TRACE_LINE(145);
  if ((!d.exe.empty())) {
    ch.push_back(ui__Label((ben::String("Exe: ") + ben::to_str(d.exe)), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(160LL), static_cast<int64_t>(172LL), static_cast<int64_t>(186LL)), ben::String("")));
  }
  BEN_TRACE_LINE(147);
  if ((!d.cmdline.empty())) {
    ch.push_back(ui__Label((ben::String("Cmd: ") + ben::to_str(d.cmdline)), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(200LL), static_cast<int64_t>(206LL), static_cast<int64_t>(216LL)), ben::String("")));
  }
  BEN_TRACE_LINE(149);
  if (((d.io_read_bytes > static_cast<int64_t>(0LL)) || (d.io_write_bytes > static_cast<int64_t>(0LL)))) {
    ch.push_back(ui__Label((ben::String("Disk I/O: read ") + ben::to_str(core_format__bytes_human(d.io_read_bytes)) + ben::String("  ·  write ") + ben::to_str(core_format__bytes_human(d.io_write_bytes))), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(179LL), static_cast<int64_t>(217LL)), ben::String("")));
  }
  BEN_TRACE_LINE(151);
  if ((!d.fds.empty())) {
    ch.push_back(ui__Label((ben::String("Open file descriptors (first ") + ben::to_str(__ben_field_or_len(d.fds)) + ben::String("):")), static_cast<int64_t>(11LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(160LL), static_cast<int64_t>(168LL), static_cast<int64_t>(180LL)), ben::String("")));
    int64_t fi = static_cast<int64_t>(0LL);
    while (((fi < __ben_field_or_len(d.fds)) && (fi < static_cast<int64_t>(8LL)))) {
      auto f = d.fds[fi];
      ch.push_back(ui__Label((ben::String("  fd ") + ben::to_str(f.fd) + ben::String("  [") + ben::to_str(f.kind) + ben::String("]  ") + ben::to_str(f.target)), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(150LL), static_cast<int64_t>(158LL), static_cast<int64_t>(170LL)), ben::String("")));
      fi += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(158);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), ui__rgb(static_cast<int64_t>(34LL), static_cast<int64_t>(38LL), static_cast<int64_t>(46LL)), ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(143LL), static_cast<int64_t>(224LL)), ben::String(""), ch);
}

ben::String ui_main_window__view_button_label(const ben::String& v) {
  BEN_TRACE_FN("ui_main_window__view_button_label", "src/ui_main_window.ben", 160);
  BEN_TRACE_LINE(161);
  if ((v == ben::String("flat"))) {
    return ben::String("List");
  }
  BEN_TRACE_LINE(163);
  if ((v == ben::String("containers"))) {
    return ben::String("Containers");
  }
  BEN_TRACE_LINE(165);
  if ((v == ben::String("gpu"))) {
    return ben::String("GPU");
  }
  BEN_TRACE_LINE(167);
  return ben::String("Tree");
}

El ui_main_window__fkey_badge(const ben::String& k, const ben::String& lbl, const ben::String& act) {
  BEN_TRACE_FN("ui_main_window__fkey_badge", "src/ui_main_window.ben", 169);
  BEN_TRACE_LINE(170);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String(" ") + ben::to_str(k) + ben::String(" ")), static_cast<int64_t>(10LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(238LL), static_cast<int64_t>(244LL)), act), ui__Button(lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(158LL), static_cast<int64_t>(91LL)), true, ui__rgb(static_cast<int64_t>(13LL), static_cast<int64_t>(26LL), static_cast<int64_t>(18LL)), act)));
}

UiTree ui_main_window__render(const Monitor& m, int64_t win_w, int64_t win_h, int64_t scroll_y) {
  BEN_TRACE_FN("ui_main_window__render", "src/ui_main_window.ben", 175);
  BEN_TRACE_LINE(176);
  auto s = m.snap.sys;
  BEN_TRACE_LINE(177);
  auto n = m.snap.net;
  BEN_TRACE_LINE(178);
  auto c_green = ui__rgb(static_cast<int64_t>(67LL), static_cast<int64_t>(201LL), static_cast<int64_t>(107LL));
  BEN_TRACE_LINE(179);
  auto c_yellow = ui__rgb(static_cast<int64_t>(214LL), static_cast<int64_t>(178LL), static_cast<int64_t>(62LL));
  BEN_TRACE_LINE(180);
  auto c_magenta = ui__rgb(static_cast<int64_t>(192LL), static_cast<int64_t>(111LL), static_cast<int64_t>(216LL));
  BEN_TRACE_LINE(181);
  auto c_pink = ui__rgb(static_cast<int64_t>(208LL), static_cast<int64_t>(112LL), static_cast<int64_t>(168LL));
  BEN_TRACE_LINE(182);
  auto c_cyan = ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(179LL), static_cast<int64_t>(217LL));
  BEN_TRACE_LINE(183);
  auto c_orange = ui__rgb(static_cast<int64_t>(224LL), static_cast<int64_t>(137LL), static_cast<int64_t>(79LL));
  BEN_TRACE_LINE(184);
  auto c_blue = ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(143LL), static_cast<int64_t>(224LL));
  BEN_TRACE_LINE(185);
  auto c_red = ui__rgb(static_cast<int64_t>(224LL), static_cast<int64_t>(90LL), static_cast<int64_t>(79LL));
  BEN_TRACE_LINE(187);
  auto hold_label = ben::String("Hold");
  BEN_TRACE_LINE(188);
  if (m.held) {
    hold_label = ben::String("Held");
  }
  BEN_TRACE_LINE(191);
  auto cpu_hist = core_engine__hist_csv(m.eng.hist_cpu);
  BEN_TRACE_LINE(192);
  auto mem_hist = core_engine__hist_csv(m.eng.hist_mem);
  BEN_TRACE_LINE(193);
  auto disk_hist = (ben::to_str(core_engine__hist_csv(m.eng.hist_rd)) + ben::String("|") + ben::to_str(core_engine__hist_csv(m.eng.hist_wr)));
  BEN_TRACE_LINE(194);
  auto net_hist = (ben::to_str(core_engine__hist_csv(m.eng.hist_rx)) + ben::String("|") + ben::to_str(core_engine__hist_csv(m.eng.hist_tx)));
  BEN_TRACE_LINE(195);
  auto gpu_hist = core_engine__hist_csv(m.eng.hist_gpu);
  BEN_TRACE_LINE(196);
  auto vram_hist = core_engine__hist_csv(m.eng.hist_vram);
  BEN_TRACE_LINE(198);
  auto cpu_detail = (ben::String("load ") + ben::to_str(s.load_1) + ben::String(" ") + ben::to_str(s.load_5) + ben::String(" ") + ben::to_str(s.load_15));
  BEN_TRACE_LINE(199);
  if ((s.cpu_temp_c > static_cast<int64_t>(0LL))) {
    cpu_detail = (ben::to_str(s.cpu_temp_c) + ben::String("°C · ") + ben::to_str(cpu_detail));
  }
  BEN_TRACE_LINE(201);
  auto mem_detail = (ben::to_str(core_format__kib_human(s.mem_used_kib)) + ben::String(" / ") + ben::to_str(core_format__kib_human(s.mem_total_kib)));
  BEN_TRACE_LINE(202);
  if ((SystemSample__swap_used_kib(s) > static_cast<int64_t>(0LL))) {
    mem_detail += (ben::String(" · swp ") + ben::to_str(core_format__kib_human(SystemSample__swap_used_kib(s))));
  }
  BEN_TRACE_LINE(206);
  ben::Array<El> tb_ch = ben::make_arr_or_tup(ui__Button(ben::String("☰"), static_cast<int64_t>(30LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(13LL), true, false, true, true, ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(58LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("menu:toggle_app")), ui__Button((ben::to_str(ui_main_window__view_button_label(m.cfg.view)) + ben::String(" ▾")), static_cast<int64_t>(106LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(50LL), static_cast<int64_t>(55LL), static_cast<int64_t>(64LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("menu:toggle_view")));
  BEN_TRACE_LINE(210);
  if ((m.cfg.view == ben::String("tree"))) {
    if (m.collapsed_pids.empty()) {
      tb_ch.push_back(ui__Button(ben::String("Collapse all"), static_cast<int64_t>(90LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(58LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:collapse_all")));
    } else {
      tb_ch.push_back(ui__Button(ben::String("Expand all"), static_cast<int64_t>(84LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(58LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:expand_all")));
    }
  }
  BEN_TRACE_LINE(215);
  auto hold_bg = ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(58LL));
  BEN_TRACE_LINE(216);
  if (m.held) {
    hold_bg = ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(96LL), static_cast<int64_t>(146LL));
  }
  BEN_TRACE_LINE(218);
  tb_ch.push_back(ui__Button(hold_label, static_cast<int64_t>(58LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, hold_bg, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:hold")));
  BEN_TRACE_LINE(219);
  tb_ch.push_back(ui__TextField(m.filter_text, ben::String("Filter: name, command, user, container, PID  (/)"), m.filter_focused, static_cast<int64_t>(320LL), ben::String("action:filter_focus"), ben::String(""), static_cast<int64_t>(0LL)));
  BEN_TRACE_LINE(220);
  if ((!m.filter_text.empty())) {
    tb_ch.push_back(ui__Button(ben::String("×"), static_cast<int64_t>(24LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(60LL), static_cast<int64_t>(68LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:filter_clear")));
  }
  BEN_TRACE_LINE(222);
  tb_ch.push_back(ui__Checkbox(ben::String("Kernel threads"), m.cfg.show_kernel, static_cast<int64_t>(130LL), ben::String("action:toggle_kernel")));
  BEN_TRACE_LINE(223);
  tb_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(224);
  auto root_lbl = ben::String("root");
  BEN_TRACE_LINE(225);
  auto root_bg = ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(58LL));
  BEN_TRACE_LINE(226);
  if (m.cfg.root_mode) {
    root_lbl = ben::String("root on");
    root_bg = ui__rgb(static_cast<int64_t>(44LL), static_cast<int64_t>(88LL), static_cast<int64_t>(142LL));
  }
  BEN_TRACE_LINE(229);
  tb_ch.push_back(ui__Button(root_lbl, static_cast<int64_t>(64LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, root_bg, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:toggle_root")));
  BEN_TRACE_LINE(230);
  tb_ch.push_back(ui__Button(ben::String("?"), static_cast<int64_t>(26LL), static_cast<int64_t>(26LL), static_cast<int64_t>(4LL), static_cast<int64_t>(13LL), static_cast<int64_t>(12LL), true, false, true, true, ui__rgb(static_cast<int64_t>(46LL), static_cast<int64_t>(50LL), static_cast<int64_t>(58LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:help")));
  BEN_TRACE_LINE(231);
  tb_ch.push_back(ui__ChromeButtons());
  BEN_TRACE_LINE(234);
  auto res_chev = ben::String("▸ Resources");
  BEN_TRACE_LINE(235);
  if (m.cfg.show_resources) {
    res_chev = ben::String("▾ Resources");
  }
  BEN_TRACE_LINE(237);
  auto res_bar = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(5LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, ui__rgb(static_cast<int64_t>(31LL), static_cast<int64_t>(34LL), static_cast<int64_t>(39LL)), ben::String("action:toggle_resources"), ben::make_arr_or_tup(ui__Label(res_chev, static_cast<int64_t>(11LL), true, true, static_cast<int64_t>(98LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(238LL), static_cast<int64_t>(244LL)), ben::String("")), ui__Label(Snapshot__summary_line(m.snap), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(150LL), static_cast<int64_t>(156LL), static_cast<int64_t>(168LL)), ben::String("")), ui__Label(ben::String("r"), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(110LL), static_cast<int64_t>(118LL), static_cast<int64_t>(128LL)), ben::String(""))));
  BEN_TRACE_LINE(244);
  ben::Array<El> body_ch;
  BEN_TRACE_LINE(245);
  if ((m.cfg.show_resources && m.cfg.show_cards)) {
    ben::Array<El> cards_ch = ben::make_arr_or_tup(ui_stat_card__render(ben::String("CPU"), (ben::to_str(s.cpu_pct) + ben::String("%")), cpu_detail, cpu_hist, c_green, static_cast<int64_t>(100LL), false, c_orange, ben::String("action:toggle_cpu_combined"), ben::String("")), ui_stat_card__render(ben::String("Memory"), (ben::to_str(SystemSample__mem_pct(s)) + ben::String("%")), mem_detail, mem_hist, c_yellow, static_cast<int64_t>(100LL), false, c_orange, ben::String(""), ben::String("")));
    int64_t gi = static_cast<int64_t>(0LL);
    { auto __ben_iter = m.snap.gpus;
    for (const auto& g : __ben_iter) {
      if ((g.shown && (gi < static_cast<int64_t>(1LL)))) {
        auto gdet = g.name;
        if (((g.temp_c > static_cast<int64_t>(0LL)) && (g.power_w > static_cast<int64_t>(0LL)))) {
          gdet = (ben::to_str(g.temp_c) + ben::String("°C · ") + ben::to_str(g.power_w) + ben::String("W"));
        } else {
          if ((g.temp_c > static_cast<int64_t>(0LL))) {
            gdet = (ben::to_str(g.temp_c) + ben::String("°C"));
          }
        }
        cards_ch.push_back(ui_stat_card__render(ben::String("GPU 1"), (ben::to_str(g.busy_pct) + ben::String("%")), gdet, gpu_hist, c_magenta, static_cast<int64_t>(100LL), false, c_pink, ben::String("view:gpu"), (ben::String("gpu:hide:") + ben::to_str(g.card))));
        cards_ch.push_back(ui_stat_card__render(ben::String("VRAM 1"), (ben::to_str(GpuInfo__vram_pct(g)) + ben::String("%")), (ben::to_str(core_format__bytes_human(g.vram_used_bytes)) + ben::String(" / ") + ben::to_str(core_format__bytes_human(g.vram_total_bytes))), vram_hist, c_pink, static_cast<int64_t>(100LL), false, c_magenta, ben::String("view:gpu"), ben::String("")));
        gi += static_cast<int64_t>(1LL);
      }
    } }
    cards_ch.push_back(ui_stat_card__render(ben::String("Disk"), core_format__rate_human((s.disk_read_bps + s.disk_write_bps)), (ben::String("R ") + ben::to_str(core_format__rate_human(s.disk_read_bps)) + ben::String(" · W ") + ben::to_str(core_format__rate_human(s.disk_write_bps))), disk_hist, c_cyan, static_cast<int64_t>(0LL), true, c_orange, ben::String(""), ben::String("")));
    cards_ch.push_back(ui_stat_card__render(ben::String("Network"), core_format__rate_human((n.rx_bps + n.tx_bps)), (ben::String("↓ ") + ben::to_str(core_format__rate_human(n.rx_bps)) + ben::String(" · ↑ ") + ben::to_str(core_format__rate_human(n.tx_bps))), net_hist, c_blue, static_cast<int64_t>(0LL), true, c_red, ben::String(""), ben::String("")));
    body_ch.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), cards_ch));
  }
  BEN_TRACE_LINE(265);
  if ((m.cfg.show_resources && (m.cfg.view == ben::String("gpu")))) {
    int64_t gnum = static_cast<int64_t>(1LL);
    { auto __ben_iter = m.snap.gpus;
    for (const auto& g : __ben_iter) {
      if (g.shown) {
        body_ch.push_back(ui_gpu_panel__render(g, gnum, gpu_hist, vram_hist));
      } else {
        body_ch.push_back(ui_hidden_chip__render((ben::String("GPU") + ben::to_str(gnum) + ben::String(" (") + ben::to_str(g.name) + ben::String(") is hidden")), (ben::String("gpu:show:") + ben::to_str(g.card))));
      }
      gnum += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(274);
  if (((m.cfg.show_resources && m.cfg.show_meters) && (m.cfg.view != ben::String("gpu")))) {
    ben::Array<El> left_m = [&]() { auto _v0 = ui_section_header__render(ben::String("CPU"), (ben::to_str(s.cpu_pct) + ben::String("% (") + ben::to_str(s.cpu_cores) + ben::String(" cores)")), (!m.cfg.cpu_combined), ben::String("action:toggle_cpu_combined"), ben::String(""), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    if (m.cfg.cpu_combined) {
      left_m.push_back(ui_meter__render(ben::String("all"), (ben::to_str(s.cpu_nice_pct) + ben::String(":79,143,224;") + ben::to_str(s.cpu_user_pct) + ben::String(":67,201,107;") + ben::to_str(s.cpu_sys_pct) + ben::String(":224,90,79;") + ben::to_str(s.cpu_other_pct) + ben::String(":224,137,79")), (ben::String("usr ") + ben::to_str(s.cpu_user_pct) + ben::String("% sys ") + ben::to_str(s.cpu_sys_pct) + ben::String("%  ") + ben::to_str(s.cpu_pct) + ben::String("%")), static_cast<int64_t>(38LL)));
    } else {
      left_m.push_back(ui_main_window__render_cores(s.cores));
    }
    left_m.push_back(ui_section_header__render(ben::String("Memory"), (ben::to_str(core_format__kib_human(s.mem_used_kib)) + ben::String(" / ") + ben::to_str(core_format__kib_human(s.mem_total_kib))), true, ben::String(""), ben::String(""), ben::String("")));
    int64_t buf_pct = static_cast<int64_t>(0LL);
    int64_t cac_pct = static_cast<int64_t>(0LL);
    if ((s.mem_total_kib > static_cast<int64_t>(0LL))) {
      buf_pct = ((s.mem_buffers_kib * static_cast<int64_t>(100LL)) / s.mem_total_kib);
      cac_pct = ((s.mem_cached_kib * static_cast<int64_t>(100LL)) / s.mem_total_kib);
    }
    left_m.push_back(ui_meter__render(ben::String("Mem"), (ben::to_str(SystemSample__mem_pct(s)) + ben::String(":67,201,107;") + ben::to_str(buf_pct) + ben::String(":79,143,224;") + ben::to_str(cac_pct) + ben::String(":214,178,62")), (ben::to_str(core_format__kib_human(s.mem_used_kib)) + ben::String("/") + ben::to_str(core_format__kib_human(s.mem_total_kib))), static_cast<int64_t>(38LL)));
    if ((s.swap_total_kib > static_cast<int64_t>(0LL))) {
      auto swp_pct = ((SystemSample__swap_used_kib(s) * static_cast<int64_t>(100LL)) / s.swap_total_kib);
      left_m.push_back(ui_meter__render(ben::String("Swp"), (ben::to_str(swp_pct) + ben::String(":224,90,79")), (ben::to_str(core_format__kib_human(SystemSample__swap_used_kib(s))) + ben::String("/") + ben::to_str(core_format__kib_human(s.swap_total_kib))), static_cast<int64_t>(38LL)));
    }
    if ((!m.snap.gpus.empty())) {
      left_m.push_back(ui_section_header__render(ben::String("GPU"), (ben::to_str(__ben_field_or_len(m.snap.gpus)) + ben::String(" detected")), true, ben::String("view:gpu"), ben::String(""), ben::String("")));
      int64_t gidx = static_cast<int64_t>(1LL);
      { auto __ben_iter = m.snap.gpus;
      for (const auto& g : __ben_iter) {
        if (g.shown) {
          left_m.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("gpu:hide:") + ben::to_str(g.card)), [&]() { auto _v0 = ui__Label((ben::String("▾ GPU") + ben::to_str(gidx) + ben::String("  ") + ben::to_str(g.name)), static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(160LL), static_cast<int64_t>(190LL)), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
          auto btxt = (ben::to_str(g.busy_pct) + ben::String("%"));
          if ((g.temp_c > static_cast<int64_t>(0LL))) {
            btxt += (ben::String(" ") + ben::to_str(g.temp_c) + ben::String("°C"));
          }
          if ((g.power_w > static_cast<int64_t>(0LL))) {
            btxt += (ben::String(" ") + ben::to_str(g.power_w) + ben::String("W"));
          }
          left_m.push_back(ui_meter__render(ben::String("busy"), (ben::to_str(g.busy_pct) + ben::String(":192,111,216")), btxt, static_cast<int64_t>(38LL)));
          left_m.push_back(ui_meter__render(ben::String("VRAM"), (ben::to_str(GpuInfo__vram_pct(g)) + ben::String(":208,112,168")), (ben::to_str(core_format__bytes_human(g.vram_used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(g.vram_total_bytes))), static_cast<int64_t>(38LL)));
        } else {
          left_m.push_back(ui_hidden_chip__render((ben::String("GPU") + ben::to_str(gidx) + ben::String(" (") + ben::to_str(g.name) + ben::String(") hidden")), (ben::String("gpu:show:") + ben::to_str(g.card))));
        }
        gidx += static_cast<int64_t>(1LL);
      } }
    }
    ben::Array<El> right_m = [&]() { auto _v0 = ui_section_header__render(ben::String("Storage"), (ben::String("R ") + ben::to_str(core_format__rate_human(s.disk_read_bps)) + ben::String(" · W ") + ben::to_str(core_format__rate_human(s.disk_write_bps))), true, ben::String(""), ben::String(""), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    int64_t fsi = static_cast<int64_t>(0LL);
    { auto __ben_iter = s.filesystems;
    for (const auto& fs : __ben_iter) {
      if ((fsi < static_cast<int64_t>(4LL))) {
        right_m.push_back(ui_meter__render(fs.mount, (ben::to_str(FsUsage__pct(fs)) + ben::String(":79,179,217")), (ben::to_str(core_format__bytes_human(fs.used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(fs.total_bytes))), static_cast<int64_t>(84LL)));
        fsi += static_cast<int64_t>(1LL);
      }
    } }
    right_m.push_back(ui_section_header__render(ben::String("Sensors"), (ben::to_str(__ben_field_or_len(m.snap.sensors)) + ben::String(" readings")), true, ben::String(""), ben::String(""), ben::String("")));
    int64_t si = static_cast<int64_t>(0LL);
    { auto __ben_iter = m.snap.sensors;
    for (const auto& sens : __ben_iter) {
      if ((si < static_cast<int64_t>(8LL))) {
        auto sval = (ben::to_str(sens.value) + ben::String(" °C"));
        auto sfg = c_green;
        if ((sens.kind == ben::String("fan"))) {
          sval = (ben::to_str(sens.value) + ben::String(" rpm"));
          sfg = c_cyan;
        } else {
          if ((sens.value >= static_cast<int64_t>(80LL))) {
            sfg = c_red;
          } else {
            if ((sens.value >= static_cast<int64_t>(60LL))) {
              sfg = c_yellow;
            }
          }
        }
        right_m.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(sens.dev) + ben::String(" · ") + ben::to_str(sens.label)), static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(164LL), static_cast<int64_t>(170LL), static_cast<int64_t>(182LL)), ben::String("")), ui__Label(sval, static_cast<int64_t>(10LL), true, true, static_cast<int64_t>(76LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), sfg, ben::String("")))));
        si += static_cast<int64_t>(1LL);
      }
    } }
    right_m.push_back(ui_section_header__render(ben::String("System"), (ben::String("up ") + ben::to_str(core_format__uptime_human(s.uptime_secs))), true, ben::String(""), ben::String(""), ben::String("")));
    right_m.push_back(ui__Label((ben::String("Tasks: ") + ben::to_str(m.snap.total_tasks) + ben::String(" total, ") + ben::to_str(m.snap.running_tasks) + ben::String(" running  ·  Load: ") + ben::to_str(s.load_1) + ben::String(" ") + ben::to_str(s.load_5) + ben::String(" ") + ben::to_str(s.load_15)), static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(184LL), static_cast<int64_t>(196LL)), ben::String("")));
    body_ch.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, left_m), ui__Column(static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, right_m))));
  }
  BEN_TRACE_LINE(347);
  if ((m.focus_pid > static_cast<int64_t>(0LL))) {
    body_ch.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(62LL), static_cast<int64_t>(92LL)), ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Focused on subtree of PID ") + ben::to_str(m.focus_pid)), static_cast<int64_t>(11LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(242LL), static_cast<int64_t>(255LL)), ben::String("")), ui__Button(ben::String("Show All (Esc)"), static_cast<int64_t>(114LL), static_cast<int64_t>(20LL), static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(62LL), static_cast<int64_t>(86LL), static_cast<int64_t>(124LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("proc:unfocus")))));
  }
  BEN_TRACE_LINE(353);
  if ((m.detail_pid > static_cast<int64_t>(0LL))) {
    body_ch.push_back(ui_main_window__render_detail_drawer(m));
  }
  BEN_TRACE_LINE(356);
  body_ch.push_back(ui_process_table__render(m.snap.procs, m.cfg.sort_key, m.cfg.sort_desc, m.selected_pid, m.cfg.view, scroll_y, win_h, m.col_order, m.col_widths, m.hidden_cols, m.cfg.tint_columns));
  BEN_TRACE_LINE(359);
  auto sel_for_keys = m.selected_pid;
  BEN_TRACE_LINE(360);
  if (((sel_for_keys <= static_cast<int64_t>(0LL)) && (!m.snap.procs.empty()))) {
    sel_for_keys = ben::get_idx<0>(m.snap.procs).pid;
  }
  BEN_TRACE_LINE(362);
  auto f5_lbl = ben::String("List");
  BEN_TRACE_LINE(363);
  if ((m.cfg.view == ben::String("flat"))) {
    f5_lbl = ben::String("Tree");
  }
  BEN_TRACE_LINE(365);
  ben::Array<El> foot_ch = ben::make_arr_or_tup(ui_main_window__fkey_badge(ben::String("F1"), ben::String("Help"), ben::String("action:help")), ui_main_window__fkey_badge(ben::String("F3"), ben::String("Search"), ben::String("action:filter_focus")), ui_main_window__fkey_badge(ben::String("F5"), f5_lbl, ben::String("view:toggle_tree_flat")), ui_main_window__fkey_badge(ben::String("c"), ben::String("Containers"), ben::String("view:containers")), ui_main_window__fkey_badge(ben::String("g"), ben::String("GPU"), ben::String("view:gpu")), ui_main_window__fkey_badge(ben::String("F7"), ben::String("Nice-"), (ben::String("nice:down:") + ben::to_str(sel_for_keys))), ui_main_window__fkey_badge(ben::String("F8"), ben::String("Nice+"), (ben::String("nice:up:") + ben::to_str(sel_for_keys))), ui_main_window__fkey_badge(ben::String("F9"), ben::String("Kill"), ben::String("menu:toggle_signal")), ui_main_window__fkey_badge(ben::String("F10"), ben::String("Hide"), ben::String("window:hide")), ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(377);
  auto tray_tag = ben::String("");
  BEN_TRACE_LINE(378);
  if (m.tray_widget_in_panel) {
    tray_tag = ben::String("SystemTray · ");
  }
  BEN_TRACE_LINE(380);
  if ((!m.status_msg.empty())) {
    foot_ch.push_back(ui__Label(m.status_msg, static_cast<int64_t>(10LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(240LL), static_cast<int64_t>(205LL), static_cast<int64_t>(110LL)), ben::String("")));
  } else {
    foot_ch.push_back(ui__Label((ben::to_str(tray_tag) + ben::String("Tasks: ") + ben::to_str(m.snap.total_tasks) + ben::String(" (") + ben::to_str(m.snap.running_tasks) + ben::String(" run) · ") + ben::to_str(m.cfg.view) + ben::String(" · ") + ben::to_str(m.cfg.sort_key)), static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(160LL), static_cast<int64_t>(190LL), static_cast<int64_t>(170LL)), ben::String("")));
  }
  BEN_TRACE_LINE(385);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(386);
  ben::Array<El> root_ch = ben::make_arr_or_tup(ui__ToolBar(static_cast<int64_t>(38LL), static_cast<int64_t>(5LL), static_cast<int64_t>(6LL), tb_ch), ui__Divider(), ben::move(res_bar), ui__Scroll(scroll_y, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(1LL), body_ch), ui__Divider(), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, ui__rgb(static_cast<int64_t>(22LL), static_cast<int64_t>(38LL), static_cast<int64_t>(28LL)), ben::String(""), foot_ch));
  BEN_TRACE_LINE(395);
  if ((m.open_menu == ben::String("view"))) {
    root_ch.push_back(ui_main_window__render_view_dropdown(m));
  } else {
    if ((m.open_menu == ben::String("app"))) {
      root_ch.push_back(ui_main_window__render_app_menu(m));
    } else {
      if ((m.open_menu == ben::String("columns"))) {
        root_ch.push_back(ui_main_window__render_columns_menu(m, win_w));
      } else {
        if ((m.open_menu == ben::String("signal"))) {
          root_ch.push_back(ui_main_window__render_signal_menu(m, win_w));
        }
      }
    }
  }
  BEN_TRACE_LINE(404);
  if (m.show_help) {
    auto help_card = ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(480LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), ui__rgba(static_cast<int64_t>(28LL), static_cast<int64_t>(30LL), static_cast<int64_t>(36LL), static_cast<int64_t>(232LL)), ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL)), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("treetop Keyboard Shortcuts"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(240LL), static_cast<int64_t>(242LL), static_cast<int64_t>(248LL)), ben::String("")), ui__Button(ben::String("Close"), static_cast<int64_t>(68LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:help")))), ui__WrapLabel(core_keys__help_text(), static_cast<int64_t>(12LL), false, ui__rgb(static_cast<int64_t>(216LL), static_cast<int64_t>(222LL), static_cast<int64_t>(232LL)))));
    root_ch.push_back(ui__Sheet([&]() { auto _v0 = ben::move(help_card); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(414);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, t.bg, root_ch);
  BEN_TRACE_LINE(415);
  return ui__build(root, win_w, win_h);
}

