#include "ben_common.hpp"

Monitor monitor__new() {
  BEN_TRACE_FN("monitor__new", "src/monitor.ben", 39);
  BEN_TRACE_LINE(40);
  auto cfg = core_settings__load();
  BEN_TRACE_LINE(41);
  auto eng = core_engine__new_engine();
  BEN_TRACE_LINE(43);
  (void)(Engine__sample_all(eng, cfg.view, cfg.sort_key, cfg.sort_desc, ben::String(""), cfg.show_kernel, cfg.store_style, static_cast<int64_t>(0LL), {}, static_cast<int64_t>(40LL)));
  BEN_TRACE_LINE(44);
  ben::os_sleep_ms(static_cast<int64_t>(120LL));
  BEN_TRACE_LINE(45);
  auto snap = Engine__sample_all(eng, cfg.view, cfg.sort_key, cfg.sort_desc, ben::String(""), cfg.show_kernel, cfg.store_style, static_cast<int64_t>(0LL), {}, static_cast<int64_t>(40LL));
  BEN_TRACE_LINE(46);
  auto m = Monitor{ben::move(eng), ben::move(cfg), ben::move(snap), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, true, {}, {}, ben::make_arr_or_tup(ben::String("pid"), ben::String("user"), ben::String("state"), ben::String("cpu"), ben::String("mem"), ben::String("rss"), ben::String("io"), ben::String("cmd")), ben::make_arr_or_tup(static_cast<int64_t>(66LL), static_cast<int64_t>(78LL), static_cast<int64_t>(18LL), static_cast<int64_t>(60LL), static_cast<int64_t>(60LL), static_cast<int64_t>(74LL), static_cast<int64_t>(86LL), static_cast<int64_t>(0LL)), {}};
  BEN_TRACE_LINE(55);
  m.tray_widget_in_panel = autostart__tray_widget_present();
  BEN_TRACE_LINE(56);
  return m;
}

ben::String monitor__write_tray_svg(const Monitor& m) {
  BEN_TRACE_FN("monitor__write_tray_svg", "src/monitor.ben", 58);
  BEN_TRACE_LINE(59);
  auto rt = ben::or_else(ben::env_get(ben::String("XDG_RUNTIME_DIR")), ben::String(""));
  BEN_TRACE_LINE(60);
  if (rt.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(62);
  auto dir = (ben::to_str(rt) + ben::String("/treetop"));
  BEN_TRACE_LINE(63);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(64);
  auto p = (ben::to_str(dir) + ben::String("/tray-ben.svg"));
  BEN_TRACE_LINE(65);
  auto s = m.snap.sys;
  BEN_TRACE_LINE(66);
  int64_t g_busy = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(67);
  int64_t g_vram = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(68);
  if ((!m.snap.gpus.empty())) {
    g_busy = ben::get_idx<0>(m.snap.gpus).busy_pct;
    g_vram = GpuInfo__vram_pct(ben::get_idx<0>(m.snap.gpus));
  }
  BEN_TRACE_LINE(71);
  int64_t net_pct = (((m.snap.net.rx_bps + m.snap.net.tx_bps) * static_cast<int64_t>(100LL)) / static_cast<int64_t>(10485760LL));
  BEN_TRACE_LINE(72);
  if ((net_pct > static_cast<int64_t>(100LL))) {
    net_pct = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(74);
  auto vals = ben::make_arr_or_tup(s.cpu_pct, SystemSample__mem_pct(s), g_busy, g_vram, net_pct);
  BEN_TRACE_LINE(75);
  auto cols = ben::make_arr_or_tup(ben::String("#43c96b"), ben::String("#d6b23e"), ben::String("#c06fd8"), ben::String("#d070a8"), ben::String("#4f8fe0"));
  BEN_TRACE_LINE(76);
  auto svg = ben::String("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"64\" viewBox=\"0 0 64 64\">");
  BEN_TRACE_LINE(77);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(78);
  while ((i < static_cast<int64_t>(5LL))) {
    auto x = (i * static_cast<int64_t>(13LL));
    auto h = ((vals[i] * static_cast<int64_t>(64LL)) / static_cast<int64_t>(100LL));
    if ((h < static_cast<int64_t>(4LL))) {
      h = static_cast<int64_t>(4LL);
    }
    if ((h > static_cast<int64_t>(64LL))) {
      h = static_cast<int64_t>(64LL);
    }
    auto y = (static_cast<int64_t>(64LL) - h);
    svg += (ben::String("<rect x=\"") + ben::to_str(x) + ben::String("\" y=\"0\" width=\"9\" height=\"64\" rx=\"2\" fill=\"#ffffff\" fill-opacity=\"0.15\"/>"));
    svg += (ben::String("<rect x=\"") + ben::to_str(x) + ben::String("\" y=\"") + ben::to_str(y) + ben::String("\" width=\"9\" height=\"") + ben::to_str(h) + ben::String("\" rx=\"2\" fill=\"") + ben::to_str(cols[i]) + ben::String("\"/>"));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(89);
  svg += ben::String("</svg>");
  BEN_TRACE_LINE(90);
  (void)(fs__write_text(p, svg));
  BEN_TRACE_LINE(91);
  return p;
}

