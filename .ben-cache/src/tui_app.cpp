#include "ben_common.hpp"

TuiApp tui_app__new() {
  BEN_TRACE_FN("tui_app__new", "src/tui_app.ben", 28);
  BEN_TRACE_LINE(29);
  auto cfg = core_settings__load();
  BEN_TRACE_LINE(30);
  auto eng = core_engine__new_engine();
  BEN_TRACE_LINE(31);
  (void)(Engine__sample_all(eng, cfg.view, cfg.sort_key, cfg.sort_desc, ben::String(""), cfg.show_kernel, cfg.store_style, static_cast<int64_t>(0LL), {}, static_cast<int64_t>(120LL)));
  BEN_TRACE_LINE(32);
  ben::os_sleep_ms(static_cast<int64_t>(120LL));
  BEN_TRACE_LINE(33);
  auto snap = Engine__sample_all(eng, cfg.view, cfg.sort_key, cfg.sort_desc, ben::String(""), cfg.show_kernel, cfg.store_style, static_cast<int64_t>(0LL), {}, static_cast<int64_t>(120LL));
  BEN_TRACE_LINE(34);
  return TuiApp{ben::move(eng), ben::move(cfg), ben::move(snap), {}, {}, static_cast<int64_t>(6LL), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

