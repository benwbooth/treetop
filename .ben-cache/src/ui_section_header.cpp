#include "ben_common.hpp"

El ui_section_header__render(const ben::String& title, const ben::String& summary, bool open, const ben::String& toggle_action, const ben::String& action_text, const ben::String& right_action) {
  BEN_TRACE_FN("ui_section_header__render", "src/ui_section_header.ben", 5);
  BEN_TRACE_LINE(6);
  auto chev = ben::String("▸");
  BEN_TRACE_LINE(7);
  if (open) {
    chev = ben::String("▾");
  }
  BEN_TRACE_LINE(9);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, toggle_action, [&]() { ben::Array<El> __ui_ch; __ui_ch.push_back(ui__Label((ben::to_str(chev) + ben::String(" ") + ben::to_str(title)), static_cast<int64_t>(11LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL)), ben::String(""))); if ((!summary.empty())) {
  ui__Label(summary, static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(146LL), static_cast<int64_t>(152LL), static_cast<int64_t>(162LL)), ben::String(""));
} else {
  ui__Spacer(static_cast<int64_t>(1LL));
}
if ((!action_text.empty())) {
  ui__Label(action_text, static_cast<int64_t>(10LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(192LL), static_cast<int64_t>(111LL), static_cast<int64_t>(216LL)), right_action);
}
return __ui_ch; }());
}

