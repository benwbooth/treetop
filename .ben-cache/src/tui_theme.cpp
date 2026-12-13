#include "ben_common.hpp"

ben::String tui_theme__reset() {
  BEN_TRACE_FN("tui_theme__reset", "src/tui_theme.ben", 4);
  BEN_TRACE_LINE(4);
  return ben::String("e[0m");
}

ben::String tui_theme__bold() {
  BEN_TRACE_FN("tui_theme__bold", "src/tui_theme.ben", 5);
  BEN_TRACE_LINE(5);
  return ben::String("e[1m");
}

ben::String tui_theme__dim() {
  BEN_TRACE_FN("tui_theme__dim", "src/tui_theme.ben", 6);
  BEN_TRACE_LINE(6);
  return ben::String("e[2m");
}

ben::String tui_theme__rev() {
  BEN_TRACE_FN("tui_theme__rev", "src/tui_theme.ben", 7);
  BEN_TRACE_LINE(7);
  return ben::String("e[7m");
}

ben::String tui_theme__green() {
  BEN_TRACE_FN("tui_theme__green", "src/tui_theme.ben", 8);
  BEN_TRACE_LINE(8);
  return ben::String("e[32m");
}

ben::String tui_theme__yellow() {
  BEN_TRACE_FN("tui_theme__yellow", "src/tui_theme.ben", 9);
  BEN_TRACE_LINE(9);
  return ben::String("e[33m");
}

ben::String tui_theme__blue() {
  BEN_TRACE_FN("tui_theme__blue", "src/tui_theme.ben", 10);
  BEN_TRACE_LINE(10);
  return ben::String("e[34m");
}

ben::String tui_theme__magenta() {
  BEN_TRACE_FN("tui_theme__magenta", "src/tui_theme.ben", 11);
  BEN_TRACE_LINE(11);
  return ben::String("e[35m");
}

ben::String tui_theme__cyan() {
  BEN_TRACE_FN("tui_theme__cyan", "src/tui_theme.ben", 12);
  BEN_TRACE_LINE(12);
  return ben::String("e[36m");
}

ben::String tui_theme__red() {
  BEN_TRACE_FN("tui_theme__red", "src/tui_theme.ben", 13);
  BEN_TRACE_LINE(13);
  return ben::String("e[31m");
}

ben::String tui_theme__pink() {
  BEN_TRACE_FN("tui_theme__pink", "src/tui_theme.ben", 14);
  BEN_TRACE_LINE(14);
  return ben::String("e[95m");
}

ben::String tui_theme__sel_bg() {
  BEN_TRACE_FN("tui_theme__sel_bg", "src/tui_theme.ben", 15);
  BEN_TRACE_LINE(15);
  return ben::String("e[44;97m");
}

ben::String tui_theme__hdr_bg() {
  BEN_TRACE_FN("tui_theme__hdr_bg", "src/tui_theme.ben", 16);
  BEN_TRACE_LINE(16);
  return ben::String("e[100;97m");
}

ben::String tui_theme__alt_enter() {
  BEN_TRACE_FN("tui_theme__alt_enter", "src/tui_theme.ben", 18);
  BEN_TRACE_LINE(18);
  return ben::String("e[?1049he[?25l");
}

ben::String tui_theme__alt_leave() {
  BEN_TRACE_FN("tui_theme__alt_leave", "src/tui_theme.ben", 19);
  BEN_TRACE_LINE(19);
  return ben::String("e[?25he[?1049l");
}

ben::String tui_theme__clear_home() {
  BEN_TRACE_FN("tui_theme__clear_home", "src/tui_theme.ben", 20);
  BEN_TRACE_LINE(20);
  return ben::String("e[2Je[H");
}

ben::String tui_theme__home() {
  BEN_TRACE_FN("tui_theme__home", "src/tui_theme.ben", 21);
  BEN_TRACE_LINE(21);
  return ben::String("e[H");
}

ben::String tui_theme__clr_eol() {
  BEN_TRACE_FN("tui_theme__clr_eol", "src/tui_theme.ben", 22);
  BEN_TRACE_LINE(22);
  return ben::String("e[K");
}

