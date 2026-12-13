#include "ben_common.hpp"

bool Engine__is_gpu_hidden(const Engine& self, const ben::String& card) {
  BEN_TRACE_FN("Engine__is_gpu_hidden", "src/core_engine.ben", 57);
  BEN_TRACE_LINE(58);
  { auto __ben_iter = self.hidden_gpus;
  for (const auto& h : __ben_iter) {
    if ((h == card)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(61);
  return false;
}

void Engine__toggle_gpu_hidden(Engine& self, const ben::String& card) {
  BEN_TRACE_FN("Engine__toggle_gpu_hidden", "src/core_engine.ben", 63);
  BEN_TRACE_LINE(64);
  ben::Array<ben::String> next;
  BEN_TRACE_LINE(65);
  auto found = false;
  BEN_TRACE_LINE(66);
  { auto __ben_iter = self.hidden_gpus;
  for (const auto& h : __ben_iter) {
    if ((h == card)) {
      found = true;
    } else {
      next.push_back(h);
    }
  } }
  BEN_TRACE_LINE(71);
  if ((!found)) {
    next.push_back(card);
  }
  BEN_TRACE_LINE(73);
  self.hidden_gpus = ben::move(next);
}

Snapshot Engine__sample_all(Engine& self, const ben::String& view, const ben::String& sort_key, bool sort_desc, const ben::String& filter_text, bool show_kernel, const ben::String& store_style, int64_t focus_pid, const ben::Array<int64_t>& collapsed_pids, int64_t limit) {
  BEN_TRACE_FN("Engine__sample_all", "src/core_engine.ben", 75);
  BEN_TRACE_LINE(76);
  auto s = SystemTracker__sample_sys(self.sys_tr);
  BEN_TRACE_LINE(77);
  auto n = NetTracker__sample_net_state(self.net_tr);
  BEN_TRACE_LINE(78);
  auto raw_gpus = core_gpu__read_gpus();
  BEN_TRACE_LINE(79);
  ben::Array<GpuInfo> gpus;
  BEN_TRACE_LINE(80);
  { auto __ben_iter = raw_gpus;
  for (const auto& g : __ben_iter) {
    auto gg = g;
    gg.shown = (!Engine__is_gpu_hidden(self, g.card));
    gpus.push_back(gg);
  } }
  BEN_TRACE_LINE(84);
  auto sens = core_cooling__read_sensors();
  BEN_TRACE_LINE(85);
  auto pr = ProcTracker__sample_procs(self.proc_tr, s.mem_total_kib, view, sort_key, sort_desc, filter_text, show_kernel, store_style, focus_pid, collapsed_pids, limit);
  BEN_TRACE_LINE(87);
  core_engine__push_hist(self.hist_cpu, s.cpu_pct, static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(88);
  core_engine__push_hist(self.hist_mem, SystemSample__mem_pct(s), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(89);
  core_engine__push_hist(self.hist_rd, (s.disk_read_bps / static_cast<int64_t>(1024LL)), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(90);
  core_engine__push_hist(self.hist_wr, (s.disk_write_bps / static_cast<int64_t>(1024LL)), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(91);
  core_engine__push_hist(self.hist_rx, (n.rx_bps / static_cast<int64_t>(1024LL)), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(92);
  core_engine__push_hist(self.hist_tx, (n.tx_bps / static_cast<int64_t>(1024LL)), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(93);
  if ((!gpus.empty())) {
    core_engine__push_hist(self.hist_gpu, ben::get_idx<0>(gpus).busy_pct, static_cast<int64_t>(60LL));
    core_engine__push_hist(self.hist_vram, GpuInfo__vram_pct(ben::get_idx<0>(gpus)), static_cast<int64_t>(60LL));
  }
  BEN_TRACE_LINE(97);
  return Snapshot{ben::move(s), ben::move(gpus), ben::move(n), ben::move(sens), ben::move(pr), self.proc_tr.total_tasks, self.proc_tr.running_tasks};
}

