#include "ben_common.hpp"

ben::String tui_widgets__meter_bar(const ben::String& label, int64_t pct, int64_t width, const ben::String& color, const ben::String& detail) {
  BEN_TRACE_FN("tui_widgets__meter_bar", "src/tui_widgets.ben", 5);
  BEN_TRACE_LINE(6);
  auto p = pct;
  BEN_TRACE_LINE(7);
  if ((p < static_cast<int64_t>(0LL))) {
    p = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(9);
  if ((p > static_cast<int64_t>(100LL))) {
    p = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(11);
  auto filled = ((p * width) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(12);
  auto bar = ben::String("");
  BEN_TRACE_LINE(13);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(14);
  while ((i < width)) {
    if ((i < filled)) {
      bar += ben::String("█");
    } else {
      bar += ben::String("░");
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(20);
  return (ben::to_str(tui_theme__cyan()) + ben::to_str(label) + ben::to_str(tui_theme__reset()) + ben::String(" [") + ben::to_str(color) + ben::to_str(bar) + ben::to_str(tui_theme__reset()) + ben::String("] ") + ben::to_str(detail));
}

ben::String tui_widgets__spark_char(int64_t v, int64_t max_v) {
  BEN_TRACE_FN("tui_widgets__spark_char", "src/tui_widgets.ben", 22);
  BEN_TRACE_LINE(23);
  if (((max_v <= static_cast<int64_t>(0LL)) || (v <= static_cast<int64_t>(0LL)))) {
    return ben::String("▁");
  }
  BEN_TRACE_LINE(25);
  auto lvl = ((v * static_cast<int64_t>(7LL)) / max_v);
  BEN_TRACE_LINE(26);
  if ((lvl <= static_cast<int64_t>(0LL))) {
    return ben::String("▁");
  }
  BEN_TRACE_LINE(28);
  if ((lvl == static_cast<int64_t>(1LL))) {
    return ben::String("▂");
  }
  BEN_TRACE_LINE(30);
  if ((lvl == static_cast<int64_t>(2LL))) {
    return ben::String("▃");
  }
  BEN_TRACE_LINE(32);
  if ((lvl == static_cast<int64_t>(3LL))) {
    return ben::String("▄");
  }
  BEN_TRACE_LINE(34);
  if ((lvl == static_cast<int64_t>(4LL))) {
    return ben::String("▅");
  }
  BEN_TRACE_LINE(36);
  if ((lvl == static_cast<int64_t>(5LL))) {
    return ben::String("▆");
  }
  BEN_TRACE_LINE(38);
  if ((lvl == static_cast<int64_t>(6LL))) {
    return ben::String("▇");
  }
  BEN_TRACE_LINE(40);
  return ben::String("█");
}

ben::String tui_widgets__sparkline(const ben::Array<int64_t>& vals, int64_t width, int64_t max_v, const ben::String& color) {
  BEN_TRACE_FN("tui_widgets__sparkline", "src/tui_widgets.ben", 42);
  BEN_TRACE_LINE(43);
  auto mx = max_v;
  BEN_TRACE_LINE(44);
  if ((mx <= static_cast<int64_t>(0LL))) {
    mx = static_cast<int64_t>(1LL);
    { auto __ben_iter = vals;
    for (const auto& v : __ben_iter) {
      if ((v > mx)) {
        mx = v;
      }
    } }
  }
  BEN_TRACE_LINE(49);
  int64_t start = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(50);
  if ((__ben_field_or_len(vals) > width)) {
    start = (__ben_field_or_len(vals) - width);
  }
  BEN_TRACE_LINE(52);
  auto s = ben::String("");
  BEN_TRACE_LINE(53);
  auto i = start;
  BEN_TRACE_LINE(54);
  while ((i < __ben_field_or_len(vals))) {
    s += tui_widgets__spark_char(vals[i], mx);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(57);
  return (ben::to_str(color) + ben::to_str(s) + ben::to_str(tui_theme__reset()));
}

