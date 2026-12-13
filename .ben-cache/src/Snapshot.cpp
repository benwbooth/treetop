#include "ben_common.hpp"

ben::String Snapshot__summary_line(const Snapshot& self) {
  BEN_TRACE_FN("Snapshot__summary_line", "src/core_engine.ben", 107);
  BEN_TRACE_LINE(108);
  auto s = self.sys;
  BEN_TRACE_LINE(109);
  auto out = (ben::String("CPU ") + ben::to_str(s.cpu_pct) + ben::String("% · Mem ") + ben::to_str(core_format__kib_human(s.mem_used_kib)) + ben::String("/") + ben::to_str(core_format__kib_human(s.mem_total_kib)));
  BEN_TRACE_LINE(110);
  if ((!self.gpus.empty())) {
    auto g = ben::get_idx<0>(self.gpus);
    out += (ben::String(" · GPU1 ") + ben::to_str(g.busy_pct) + ben::String("% VRAM ") + ben::to_str(core_format__bytes_human(g.vram_used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(g.vram_total_bytes)));
  }
  BEN_TRACE_LINE(113);
  out += (ben::String(" · Disk R ") + ben::to_str(core_format__rate_human(s.disk_read_bps)) + ben::String(" W ") + ben::to_str(core_format__rate_human(s.disk_write_bps)));
  BEN_TRACE_LINE(114);
  out += (ben::String(" · Net ↓") + ben::to_str(core_format__rate_human(self.net.rx_bps)) + ben::String(" ↑") + ben::to_str(core_format__rate_human(self.net.tx_bps)));
  BEN_TRACE_LINE(115);
  return out;
}

