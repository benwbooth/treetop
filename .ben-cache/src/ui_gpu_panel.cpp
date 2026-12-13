#include "ben_common.hpp"

ben::String ui_gpu_panel__fmt_val(int64_t v, const ben::String& unit) {
  BEN_TRACE_FN("ui_gpu_panel__fmt_val", "src/ui_gpu_panel.ben", 9);
  BEN_TRACE_LINE(10);
  if ((v <= static_cast<int64_t>(0LL))) {
    return ben::String("—");
  }
  BEN_TRACE_LINE(12);
  return (ben::to_str(v) + ben::to_str(unit));
}

El ui_gpu_panel__sensor_row(const ben::String& label, const ben::String& val) {
  BEN_TRACE_FN("ui_gpu_panel__sensor_row", "src/ui_gpu_panel.ben", 14);
  BEN_TRACE_LINE(15);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(label, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(96LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(148LL), static_cast<int64_t>(154LL), static_cast<int64_t>(166LL)), ben::String("")), ui__Label(val, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL)), ben::String(""))));
}

El ui_gpu_panel__render(const GpuInfo& g, int64_t num, const ben::String& busy_hist, const ben::String& vram_hist) {
  BEN_TRACE_FN("ui_gpu_panel__render", "src/ui_gpu_panel.ben", 20);
  BEN_TRACE_LINE(21);
  auto meta = g.link;
  BEN_TRACE_LINE(22);
  if ((!g.perf_level.empty())) {
    if ((!meta.empty())) {
      meta += ben::String("  ·  ");
    }
    meta += (ben::String("dpm ") + ben::to_str(g.perf_level));
  }
  BEN_TRACE_LINE(26);
  if ((!g.pdev.empty())) {
    if ((!meta.empty())) {
      meta += ben::String("  ·  ");
    }
    meta += g.pdev;
  }
  BEN_TRACE_LINE(30);
  auto pwr_str = ui_gpu_panel__fmt_val(g.power_w, ben::String(" W"));
  BEN_TRACE_LINE(31);
  if (((g.power_w > static_cast<int64_t>(0LL)) && (g.power_cap_w > static_cast<int64_t>(0LL)))) {
    pwr_str = (ben::to_str(g.power_w) + ben::String(" W / ") + ben::to_str(g.power_cap_w) + ben::String(" W"));
  }
  BEN_TRACE_LINE(33);
  auto fan_str = ben::String("—");
  BEN_TRACE_LINE(34);
  if ((g.fan_rpm > static_cast<int64_t>(0LL))) {
    fan_str = (ben::to_str(g.fan_rpm) + ben::String(" rpm"));
    if ((g.fan_pct >= static_cast<int64_t>(0LL))) {
      fan_str += (ben::String(" (") + ben::to_str(g.fan_pct) + ben::String("%)"));
    }
  }
  BEN_TRACE_LINE(39);
  ben::Array<El> left_ch = [&]() { auto _v0 = ui_meter__render(ben::String("Busy"), (ben::to_str(g.busy_pct) + ben::String(":192,111,216")), (ben::to_str(g.busy_pct) + ben::String("%")), static_cast<int64_t>(56LL)); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(42);
  if ((g.mem_busy_pct >= static_cast<int64_t>(0LL))) {
    left_ch.push_back(ui_meter__render(ben::String("Mem bus"), (ben::to_str(g.mem_busy_pct) + ben::String(":79,179,217")), (ben::to_str(g.mem_busy_pct) + ben::String("%")), static_cast<int64_t>(56LL)));
  }
  BEN_TRACE_LINE(44);
  left_ch.push_back(ui_meter__render(ben::String("VRAM"), (ben::to_str(GpuInfo__vram_pct(g)) + ben::String(":208,112,168")), (ben::to_str(core_format__bytes_human(g.vram_used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(g.vram_total_bytes))), static_cast<int64_t>(56LL)));
  BEN_TRACE_LINE(45);
  if ((g.gtt_total_bytes > static_cast<int64_t>(0LL))) {
    left_ch.push_back(ui_meter__render(ben::String("GTT"), (ben::to_str(GpuInfo__gtt_pct(g)) + ben::String(":58,132,164")), (ben::to_str(core_format__bytes_human(g.gtt_used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(g.gtt_total_bytes))), static_cast<int64_t>(56LL)));
  }
  BEN_TRACE_LINE(48);
  ben::Array<El> mid_ch = ben::make_arr_or_tup(ui_gpu_panel__sensor_row(ben::String("Shader clock"), ui_gpu_panel__fmt_val(g.sclk_mhz, ben::String(" MHz"))), ui_gpu_panel__sensor_row(ben::String("Memory clock"), ui_gpu_panel__fmt_val(g.mclk_mhz, ben::String(" MHz"))), ui_gpu_panel__sensor_row(ben::String("Edge temp"), ui_gpu_panel__fmt_val(g.temp_c, ben::String(" °C"))), ui_gpu_panel__sensor_row(ben::String("Junction"), ui_gpu_panel__fmt_val(g.temp_junction_c, ben::String(" °C"))), ui_gpu_panel__sensor_row(ben::String("Memory temp"), ui_gpu_panel__fmt_val(g.temp_mem_c, ben::String(" °C"))), ui_gpu_panel__sensor_row(ben::String("Power"), pwr_str), ui_gpu_panel__sensor_row(ben::String("Voltage"), ui_gpu_panel__fmt_val(g.voltage_mv, ben::String(" mV"))), ui_gpu_panel__sensor_row(ben::String("Fan"), fan_str));
  BEN_TRACE_LINE(59);
  ben::Array<El> right_ch = [&]() { auto _v0 = ui_sparkline__render((ben::to_str(busy_hist) + ben::String("|") + ben::to_str(vram_hist)), static_cast<int64_t>(88LL), static_cast<int64_t>(100LL), false, ui__rgb(static_cast<int64_t>(192LL), static_cast<int64_t>(111LL), static_cast<int64_t>(216LL)), ui__rgb(static_cast<int64_t>(208LL), static_cast<int64_t>(112LL), static_cast<int64_t>(168LL))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(63);
  auto hdr_row = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("▼"), static_cast<int64_t>(22LL), static_cast<int64_t>(18LL), static_cast<int64_t>(2LL), static_cast<int64_t>(5LL), static_cast<int64_t>(11LL), true, false, true, true, ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(46LL), static_cast<int64_t>(62LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("gpu:hide:") + ben::to_str(g.card))), ui__Label((ben::String("GPU") + ben::to_str(num)), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(192LL), static_cast<int64_t>(111LL), static_cast<int64_t>(216LL)), ben::String("")), ui__Label(g.name, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(240LL), static_cast<int64_t>(240LL), static_cast<int64_t>(245LL)), ben::String("")), ui__Label(meta, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(150LL), static_cast<int64_t>(156LL), static_cast<int64_t>(168LL)), ben::String(""))));
  BEN_TRACE_LINE(70);
  auto body_row = ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, left_ch), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(210LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, mid_ch), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, right_ch)));
  BEN_TRACE_LINE(76);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), ui__rgb(static_cast<int64_t>(38LL), static_cast<int64_t>(34LL), static_cast<int64_t>(44LL)), ui__rgb(static_cast<int64_t>(120LL), static_cast<int64_t>(75LL), static_cast<int64_t>(135LL)), ben::String(""), ben::make_arr_or_tup(ben::move(hdr_row), ben::move(body_row)));
}

