#include "ben_common.hpp"

bool Settings__save(const Settings& self) {
  BEN_TRACE_FN("Settings__save", "src/core_settings.ben", 138);
  BEN_TRACE_LINE(139);
  auto p = core_settings__settings_path();
  BEN_TRACE_LINE(140);
  ben::Array<ben::String> preserved;
  BEN_TRACE_LINE(141);
  if (fs__path_exists(p)) {
    auto raw = ben::or_else(fs__read_text(p), ben::String(""));
    auto section = ben::String("");
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& line : __ben_iter) {
      auto t = line.trim();
      if ((ben::str_starts_with(t, ben::String("[")) && ben::str_ends_with(t, ben::String("]")))) {
        section = ben::ben_slice(t, static_cast<int64_t>(1LL), (__ben_field_or_len(t) - static_cast<int64_t>(1LL))).trim();
        if ((section != ben::String("General"))) {
          preserved.push_back(line);
        }
        continue;
      }
      if (((!section.empty()) && (section != ben::String("General")))) {
        preserved.push_back(line);
      }
    } }
  }
  BEN_TRACE_LINE(154);
  auto enc_hcol = core_settings__encode_ini(self.hidden_columns);
  BEN_TRACE_LINE(155);
  auto enc_hgpu = core_settings__encode_ini(self.hidden_gpus);
  BEN_TRACE_LINE(156);
  auto enc_cord = core_settings__encode_ini(self.column_order);
  BEN_TRACE_LINE(158);
  auto out = ben::String("[General]\n");
  BEN_TRACE_LINE(159);
  out += (ben::String("cpuCombined=") + ben::to_str(self.cpu_combined) + ben::String("\n"));
  BEN_TRACE_LINE(160);
  out += (ben::String("hiddenColumns=") + ben::to_str(enc_hcol) + ben::String("\n"));
  BEN_TRACE_LINE(161);
  out += (ben::String("hiddenGpus=") + ben::to_str(enc_hgpu) + ben::String("\n"));
  BEN_TRACE_LINE(162);
  out += (ben::String("interval=") + ben::to_str(self.interval_ms) + ben::String("\n"));
  BEN_TRACE_LINE(163);
  out += (ben::String("rootMode=") + ben::to_str(self.root_mode) + ben::String("\n"));
  BEN_TRACE_LINE(164);
  out += (ben::String("showCards=") + ben::to_str(self.show_cards) + ben::String("\n"));
  BEN_TRACE_LINE(165);
  out += (ben::String("showKernel=") + ben::to_str(self.show_kernel) + ben::String("\n"));
  BEN_TRACE_LINE(166);
  out += (ben::String("showMeters=") + ben::to_str(self.show_meters) + ben::String("\n"));
  BEN_TRACE_LINE(167);
  out += (ben::String("showResources=") + ben::to_str(self.show_resources) + ben::String("\n"));
  BEN_TRACE_LINE(168);
  out += (ben::String("sortDesc=") + ben::to_str(self.sort_desc) + ben::String("\n"));
  BEN_TRACE_LINE(169);
  out += (ben::String("sortKey=") + ben::to_str(self.sort_key) + ben::String("\n"));
  BEN_TRACE_LINE(170);
  out += (ben::String("storeStyle=") + ben::to_str(self.store_style) + ben::String("\n"));
  BEN_TRACE_LINE(171);
  out += (ben::String("tintColumns=") + ben::to_str(self.tint_columns) + ben::String("\n"));
  BEN_TRACE_LINE(172);
  out += (ben::String("view=") + ben::to_str(self.view) + ben::String("\n"));
  BEN_TRACE_LINE(173);
  if ((!self.column_order.empty())) {
    out += (ben::String("columnOrder=") + ben::to_str(enc_cord) + ben::String("\n"));
  }
  BEN_TRACE_LINE(175);
  if ((!preserved.empty())) {
    out += (ben::String("\n") + ben::to_str(ben::str_join(preserved, ben::String("\n"))) + ben::String("\n"));
  }
  BEN_TRACE_LINE(178);
  (void)(fs__mkdir_p(core_settings__config_dir()));
  BEN_TRACE_LINE(179);
  (void)(fs__write_text(p, out));
  BEN_TRACE_LINE(180);
  return true;
}

