#include "ben_common.hpp"

void TuiApp__tui_refresh(TuiApp& self) {
  BEN_TRACE_FN("TuiApp__tui_refresh", "src/tui_app.ben", 37);
  BEN_TRACE_LINE(38);
  if (self.held) {
    return;
  }
  BEN_TRACE_LINE(40);
  self.snap = Engine__sample_all(self.eng, self.cfg.view, self.cfg.sort_key, self.cfg.sort_desc, self.filter_text, self.cfg.show_kernel, self.cfg.store_style, self.focus_pid, self.collapsed_pids, static_cast<int64_t>(120LL));
  BEN_TRACE_LINE(41);
  if (((self.selected_idx >= __ben_field_or_len(self.snap.procs)) && (__ben_field_or_len(self.snap.procs) > static_cast<int64_t>(0LL)))) {
    self.selected_idx = (__ben_field_or_len(self.snap.procs) - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(43);
  if ((self.selected_idx < static_cast<int64_t>(0LL))) {
    self.selected_idx = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(45);
  if ((self.detail_pid > static_cast<int64_t>(0LL))) {
    self.detail = core_inspect__inspect_pid(self.detail_pid);
  }
}

int64_t TuiApp__tui_selected_pid(const TuiApp& self) {
  BEN_TRACE_FN("TuiApp__tui_selected_pid", "src/tui_app.ben", 48);
  BEN_TRACE_LINE(49);
  if (((self.selected_idx >= static_cast<int64_t>(0LL)) && (self.selected_idx < __ben_field_or_len(self.snap.procs)))) {
    return self.snap.procs[self.selected_idx].pid;
  }
  BEN_TRACE_LINE(51);
  return static_cast<int64_t>(0LL);
}

void TuiApp__tui_toggle_collapsed(TuiApp& self, int64_t pid) {
  BEN_TRACE_FN("TuiApp__tui_toggle_collapsed", "src/tui_app.ben", 53);
  BEN_TRACE_LINE(54);
  ben::Array<int64_t> next;
  BEN_TRACE_LINE(55);
  auto found = false;
  BEN_TRACE_LINE(56);
  { auto __ben_iter = self.collapsed_pids;
  for (const auto& cp : __ben_iter) {
    if ((cp == pid)) {
      found = true;
    } else {
      next.push_back(cp);
    }
  } }
  BEN_TRACE_LINE(61);
  if ((!found)) {
    next.push_back(pid);
  }
  BEN_TRACE_LINE(63);
  self.collapsed_pids = ben::move(next);
}

