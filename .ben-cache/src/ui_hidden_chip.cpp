#include "ben_common.hpp"

El ui_hidden_chip__render(const ben::String& label, const ben::String& restore_action) {
  BEN_TRACE_FN("ui_hidden_chip__render", "src/ui_hidden_chip.ben", 5);
  BEN_TRACE_LINE(6);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(40LL), static_cast<int64_t>(48LL)), restore_action, [&]() { ben::Array<El> __ui_ch; __ui_ch.push_back(ui__Label((ben::String("▶ ") + ben::to_str(label)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(168LL), static_cast<int64_t>(188LL)), ben::String(""))); __ui_ch.push_back(ui__Label(ben::String("+ show"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(52LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(192LL), static_cast<int64_t>(111LL), static_cast<int64_t>(216LL)), ben::String(""))); return __ui_ch; }());
}

