#include "ben_common.hpp"

El ui_sparkline__render(const ben::String& series, int64_t height, int64_t max_val, bool mirrored, const Color& fg, const Color& fg2) {
  BEN_TRACE_FN("ui_sparkline__render", "src/ui_sparkline.ben", 5);
  BEN_TRACE_LINE(6);
  return ui__Sparkline(series, height, max_val, mirrored, fg, fg2);
}

