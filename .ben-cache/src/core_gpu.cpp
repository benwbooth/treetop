#include "ben_common.hpp"

ben::Array<ben::String> core_gpu__list_dir_entries(const ben::String& dir) {
  BEN_TRACE_FN("core_gpu__list_dir_entries", "src/core_gpu.ben", 43);
  BEN_TRACE_LINE(44);
  auto r = fs_list_dir(dir);
  BEN_TRACE_LINE(45);
  if (static_cast<bool>(r)) {
    return r.unwrap();
  }
  BEN_TRACE_LINE(47);
  return {};
}

bool core_gpu__drives_display(const ben::String& card) {
  BEN_TRACE_FN("core_gpu__drives_display", "src/core_gpu.ben", 49);
  BEN_TRACE_LINE(50);
  auto entries = core_gpu__list_dir_entries(ben::String("/sys/class/drm"));
  BEN_TRACE_LINE(51);
  auto prefix = (ben::to_str(card) + ben::String("-"));
  BEN_TRACE_LINE(52);
  { auto __ben_iter = entries;
  for (const auto& e : __ben_iter) {
    if (ben::str_starts_with(e, prefix)) {
      auto p = (ben::String("/sys/class/drm/") + ben::to_str(e));
      auto st = ben::or_else(fs__read_text((ben::to_str(p) + ben::String("/status"))), ben::String("")).trim();
      auto en = ben::or_else(fs__read_text((ben::to_str(p) + ben::String("/enabled"))), ben::String("enabled")).trim();
      if (((st == ben::String("connected")) && (en != ben::String("disabled")))) {
        return true;
      }
    }
  } }
  BEN_TRACE_LINE(59);
  return false;
}

int64_t core_gpu__hwmon_temp_by_label(const ben::String& hw, const ben::String& target) {
  BEN_TRACE_FN("core_gpu__hwmon_temp_by_label", "src/core_gpu.ben", 61);
  BEN_TRACE_LINE(62);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(63);
  while ((i <= static_cast<int64_t>(4LL))) {
    auto lbl = ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/temp") + ben::to_str(i) + ben::String("_label"))), ben::String("")).trim();
    if ((lbl == target)) {
      auto raw = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/temp") + ben::to_str(i) + ben::String("_input"))), ben::String("")))), static_cast<int64_t>(0LL));
      if ((raw > static_cast<int64_t>(0LL))) {
        return (raw / static_cast<int64_t>(1000LL));
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(70);
  return static_cast<int64_t>(0LL);
}

int64_t core_gpu__hwmon_freq_by_label(const ben::String& hw, const ben::String& target) {
  BEN_TRACE_FN("core_gpu__hwmon_freq_by_label", "src/core_gpu.ben", 72);
  BEN_TRACE_LINE(73);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(74);
  while ((i <= static_cast<int64_t>(3LL))) {
    auto lbl = ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/freq") + ben::to_str(i) + ben::String("_label"))), ben::String("")).trim();
    if ((lbl == target)) {
      auto raw = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/freq") + ben::to_str(i) + ben::String("_input"))), ben::String("")))), static_cast<int64_t>(0LL));
      if ((raw > static_cast<int64_t>(0LL))) {
        return (raw / static_cast<int64_t>(1000000LL));
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(81);
  return static_cast<int64_t>(0LL);
}

ben::Array<GpuInfo> core_gpu__read_gpus() {
  BEN_TRACE_FN("core_gpu__read_gpus", "src/core_gpu.ben", 83);
  BEN_TRACE_LINE(84);
  ben::Array<GpuInfo> out;
  BEN_TRACE_LINE(85);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(86);
  while ((idx < static_cast<int64_t>(8LL))) {
    auto card = (ben::String("card") + ben::to_str(idx));
    auto dev = (ben::String("/sys/class/drm/") + ben::to_str(card) + ben::String("/device"));
    if ((!fs__path_exists(dev))) {
      idx += static_cast<int64_t>(1LL);
      continue;
    }
    auto busy_p = (ben::to_str(dev) + ben::String("/gpu_busy_percent"));
    auto vram_u_p = (ben::to_str(dev) + ben::String("/mem_info_vram_used"));
    auto vram_t_p = (ben::to_str(dev) + ben::String("/mem_info_vram_total"));
    if ((fs__path_exists(busy_p) || fs__path_exists(vram_t_p))) {
      auto busy = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(busy_p), ben::String("")))), static_cast<int64_t>(0LL));
      int64_t mem_busy = (-static_cast<int64_t>(1LL));
      auto mb_p = (ben::to_str(dev) + ben::String("/mem_busy_percent"));
      if (fs__path_exists(mb_p)) {
        mem_busy = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(mb_p), ben::String("")))), static_cast<int64_t>(0LL));
      }
      auto vu = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(vram_u_p), ben::String("")))), static_cast<int64_t>(0LL));
      auto vt = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(vram_t_p), ben::String("")))), static_cast<int64_t>(0LL));
      auto gu = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/mem_info_gtt_used"))), ben::String("")))), static_cast<int64_t>(0LL));
      auto gt = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/mem_info_gtt_total"))), ben::String("")))), static_cast<int64_t>(0LL));
      auto link_raw = fs__read_link((ben::String("/sys/class/drm/") + ben::to_str(card) + ben::String("/device")));
      auto pdev = ben::String("");
      if ((!link_raw.empty())) {
        auto lparts = ben::str_split(link_raw, ben::String("/"));
        pdev = lparts[(-static_cast<int64_t>(1LL))];
      }
      auto name = ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/product_name"))), ben::String("")).trim();
      if (name.empty()) {
        auto vendor = ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/vendor"))), ben::String("")).trim();
        auto dev_id = ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/device"))), ben::String("")).trim();
        if ((vendor == ben::String("0x1002"))) {
          if ((dev_id == ben::String("0x744c"))) {
            name = ben::String("Radeon RX 7900 XTX");
          } else {
            if ((vt >= static_cast<int64_t>(2147483648LL))) {
              name = (ben::String("AMD Radeon dGPU (") + ben::to_str(dev_id) + ben::String(")"));
            } else {
              name = ben::String("AMD Radeon iGPU (integrated)");
            }
          }
        } else {
          if ((vendor == ben::String("0x10de"))) {
            name = (ben::String("NVIDIA GPU (") + ben::to_str(dev_id) + ben::String(")"));
          } else {
            if ((vendor == ben::String("0x8086"))) {
              name = (ben::String("Intel GPU (") + ben::to_str(dev_id) + ben::String(")"));
            } else {
              name = (ben::String("GPU ") + ben::to_str(idx));
            }
          }
        }
      }
      int64_t temp_c = static_cast<int64_t>(0LL);
      int64_t temp_j = static_cast<int64_t>(0LL);
      int64_t temp_m = static_cast<int64_t>(0LL);
      int64_t power_w = static_cast<int64_t>(0LL);
      int64_t power_cap_w = static_cast<int64_t>(0LL);
      int64_t sclk_mhz = static_cast<int64_t>(0LL);
      int64_t mclk_mhz = static_cast<int64_t>(0LL);
      int64_t voltage_mv = static_cast<int64_t>(0LL);
      int64_t fan_rpm = static_cast<int64_t>(0LL);
      int64_t fan_pct = (-static_cast<int64_t>(1LL));
      auto hw_entries = core_gpu__list_dir_entries((ben::to_str(dev) + ben::String("/hwmon")));
      if ((!hw_entries.empty())) {
        auto hw = (ben::to_str(dev) + ben::String("/hwmon/") + ben::to_str(ben::get_idx<0>(hw_entries)));
        temp_c = core_gpu__hwmon_temp_by_label(hw, ben::String("edge"));
        if ((temp_c == static_cast<int64_t>(0LL))) {
          auto t1 = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/temp1_input"))), ben::String("")))), static_cast<int64_t>(0LL));
          if ((t1 > static_cast<int64_t>(0LL))) {
            temp_c = (t1 / static_cast<int64_t>(1000LL));
          }
        }
        temp_j = core_gpu__hwmon_temp_by_label(hw, ben::String("junction"));
        temp_m = core_gpu__hwmon_temp_by_label(hw, ben::String("mem"));
        auto pw_uw = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/power1_average"))), ben::String("")))), static_cast<int64_t>(0LL));
        if ((pw_uw == static_cast<int64_t>(0LL))) {
          pw_uw = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/power1_input"))), ben::String("")))), static_cast<int64_t>(0LL));
        }
        if ((pw_uw > static_cast<int64_t>(0LL))) {
          power_w = (pw_uw / static_cast<int64_t>(1000000LL));
        }
        auto pcap = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/power1_cap"))), ben::String("")))), static_cast<int64_t>(0LL));
        if ((pcap > static_cast<int64_t>(0LL))) {
          power_cap_w = (pcap / static_cast<int64_t>(1000000LL));
        }
        sclk_mhz = core_gpu__hwmon_freq_by_label(hw, ben::String("sclk"));
        mclk_mhz = core_gpu__hwmon_freq_by_label(hw, ben::String("mclk"));
        voltage_mv = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/in0_input"))), ben::String("")))), static_cast<int64_t>(0LL));
        fan_rpm = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/fan1_input"))), ben::String("")))), static_cast<int64_t>(0LL));
        auto pwm_p = (ben::to_str(hw) + ben::String("/pwm1"));
        if (fs__path_exists(pwm_p)) {
          auto pwm = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(pwm_p), ben::String("")))), static_cast<int64_t>(0LL));
          auto pmax = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hw) + ben::String("/pwm1_max"))), ben::String("")))), static_cast<int64_t>(255LL));
          if ((pmax <= static_cast<int64_t>(0LL))) {
            pmax = static_cast<int64_t>(255LL);
          }
          fan_pct = ((pwm * static_cast<int64_t>(100LL)) / pmax);
        }
      }
      auto spd = ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/current_link_speed"))), ben::String("")).trim();
      auto wid = ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/current_link_width"))), ben::String("")).trim();
      auto pcie_link = ben::String("");
      if (((!spd.empty()) && (!wid.empty()))) {
        auto clean_spd = string__replace(spd, ben::make_arr_or_tup(ben::String(" PCIe"), ben::String("")));
        pcie_link = (ben::String("PCIe ") + ben::to_str(clean_spd) + ben::String(" x") + ben::to_str(wid));
      }
      auto perf = ben::or_else(fs__read_text((ben::to_str(dev) + ben::String("/power_dpm_force_performance_level"))), ben::String("")).trim();
      auto disp = core_gpu__drives_display(card);
      out.push_back(GpuInfo{card, pdev, name, busy, mem_busy, vu, vt, gu, gt, temp_c, temp_j, temp_m, power_w, power_cap_w, sclk_mhz, mclk_mhz, voltage_mv, fan_rpm, fan_pct, pcie_link, perf, disp, true});
    }
    idx += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(210);
  ben::Array<GpuInfo> sorted;
  BEN_TRACE_LINE(211);
  ben::Array<bool> used;
  BEN_TRACE_LINE(212);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(213);
  while ((k < __ben_field_or_len(out))) {
    used.push_back(false);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(216);
  int64_t pick = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(217);
  while ((pick < __ben_field_or_len(out))) {
    int64_t best = (-static_cast<int64_t>(1LL));
    int64_t j = static_cast<int64_t>(0LL);
    while ((j < __ben_field_or_len(out))) {
      if ((!used[j])) {
        if ((best < static_cast<int64_t>(0LL))) {
          best = j;
        } else {
          auto a = out[j];
          auto b = out[best];
          if ((a.has_display && (!b.has_display))) {
            best = j;
          } else {
            if (((a.has_display == b.has_display) && (a.vram_total_bytes > b.vram_total_bytes))) {
              best = j;
            }
          }
        }
      }
      j += static_cast<int64_t>(1LL);
    }
    if ((best < static_cast<int64_t>(0LL))) {
      break;
    }
    used.set(best, true);
    sorted.push_back(out[best]);
    pick += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(237);
  return sorted;
}

