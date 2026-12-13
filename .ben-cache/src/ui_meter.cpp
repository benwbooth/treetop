#include "ben_common.hpp"

El ui_meter__render(const ben::String& label, const ben::String& segs_spec, const ben::String& value_text, int64_t label_w) {
  BEN_TRACE_FN("ui_meter__render", "src/ui_meter.ben", 5);
  BEN_TRACE_LINE(6);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(17LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), [&]() { ben::Array<El> __ui_ch; __ui_ch.push_back(ui__Label(label, static_cast<int64_t>(11LL), true, true, label_w, static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(179LL), static_cast<int64_t>(217LL)), ben::String(""))); __ui_ch.push_back(ui__MeterBar((ben::to_str(segs_spec) + ben::String("|") + ben::to_str(value_text)), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), ui__rgb(static_cast<int64_t>(40LL), static_cast<int64_t>(43LL), static_cast<int64_t>(48LL)), ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL)))); return __ui_ch; }());
}

