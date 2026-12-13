#include "ben_common.hpp"

void tui_main__run_once(int64_t limit) {
  BEN_TRACE_FN("tui_main__run_once", "src/tui_main.ben", 8);
  BEN_TRACE_LINE(9);
  auto a = tui_app__new();
  BEN_TRACE_LINE(10);
  auto cols = ben::os_tty_cols(ben::Unit{});
  BEN_TRACE_LINE(11);
  auto rows = (limit + static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(12);
  if ((rows < static_cast<int64_t>(20LL))) {
    rows = static_cast<int64_t>(20LL);
  }
  BEN_TRACE_LINE(14);
  auto frame = tui_ui__render_frame(a, cols, rows);
  BEN_TRACE_LINE(15);
  ben::os_write_stdout(frame);
  BEN_TRACE_LINE(16);
  ben::os_write_stdout(ben::String("\n"));
}

void tui_main__run_interactive() {
  BEN_TRACE_FN("tui_main__run_interactive", "src/tui_main.ben", 18);
  BEN_TRACE_LINE(19);
  auto a = tui_app__new();
  BEN_TRACE_LINE(20);
  auto raw_ok = ben::os_tty_raw(true);
  BEN_TRACE_LINE(21);
  if ((!raw_ok)) {
    tui_main__run_once(static_cast<int64_t>(20LL));
    return;
  }
  BEN_TRACE_LINE(24);
  ben::os_tty_set_mouse(true);
  BEN_TRACE_LINE(25);
  ben::os_write_stdout(tui_theme__alt_enter());
  BEN_TRACE_LINE(26);
  ben::os_write_stdout(tui_theme__clear_home());
  BEN_TRACE_LINE(27);
  auto last_tick = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(28);
  while ((!a.should_quit)) {
    auto cols = ben::os_tty_cols(ben::Unit{});
    auto rows = ben::os_tty_rows(ben::Unit{});
    auto frame = tui_ui__render_frame(a, cols, rows);
    ben::os_write_stdout(tui_theme__home());
    ben::os_write_stdout(frame);
    auto key = ben::os_tty_read_key(static_cast<int64_t>(200LL));
    if ((!key.empty())) {
      tui_input__handle_key(a, key);
    }
    auto now_ms = ben::os_monotonic_ms(ben::Unit{});
    if (((!a.held) && ((now_ms - last_tick) >= a.cfg.interval_ms))) {
      TuiApp__tui_refresh(a);
      last_tick = now_ms;
    }
  }
  BEN_TRACE_LINE(41);
  ben::os_tty_set_mouse(false);
  BEN_TRACE_LINE(42);
  ben::os_write_stdout(tui_theme__alt_leave());
  BEN_TRACE_LINE(43);
  (void)(ben::os_tty_raw(false));
}

