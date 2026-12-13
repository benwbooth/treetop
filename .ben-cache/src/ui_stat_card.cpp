#include "ben_common.hpp"

El ui_stat_card__render(const ben::String& title, const ben::String& value, const ben::String& detail, const ben::String& series, const Color& accent, int64_t max_val, bool mirrored, const Color& accent2, const ben::String& action, const ben::String& hide_action) {
  BEN_TRACE_FN("ui_stat_card__render", "src/ui_stat_card.ben", 6);
  BEN_TRACE_LINE(7);
  ben::Array<El> h_ch = ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(11LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), accent, ben::String("")), ui__Label(value, static_cast<int64_t>(12LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(242LL), static_cast<int64_t>(246LL)), ben::String("")));
  BEN_TRACE_LINE(11);
  if ((!hide_action.empty())) {
    h_ch.push_back(ui__Label(ben::String("▾"), static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(168LL), static_cast<int64_t>(188LL)), hide_action));
  }
  BEN_TRACE_LINE(13);
  ben::Array<El> card_ch = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), h_ch), ui__Label(detail, static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(156LL), static_cast<int64_t>(162LL), static_cast<int64_t>(172LL)), ben::String("")), ui_sparkline__render(series, static_cast<int64_t>(34LL), max_val, mirrored, accent, accent2));
  BEN_TRACE_LINE(18);
  return ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(8LL), ui__rgb(static_cast<int64_t>(34LL), static_cast<int64_t>(37LL), static_cast<int64_t>(42LL)), ui__rgba(accent.r, accent.g, accent.b, static_cast<int64_t>(140LL)), action, card_ch);
}

