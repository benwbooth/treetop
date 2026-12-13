#include "ben_common.hpp"

ben::Array<ProcRow> ProcTracker__sample_procs(ProcTracker& self, int64_t mem_total_kib, const ben::String& view, const ben::String& sort_key, bool sort_desc, const ben::String& filter_text, bool show_kernel, const ben::String& store_style, int64_t focus_pid, const ben::Array<int64_t>& collapsed_pids, int64_t limit) {
  BEN_TRACE_FN("ProcTracker__sample_procs", "src/core_processes.ben", 513);
  BEN_TRACE_LINE(514);
  return core_processes__sample_processes(self, mem_total_kib, view, sort_key, sort_desc, filter_text, show_kernel, store_style, focus_pid, collapsed_pids, limit);
}

