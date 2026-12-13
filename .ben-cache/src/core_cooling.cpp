#include "ben_common.hpp"

ben::Array<ben::String> core_cooling__list_dir_entries(const ben::String& dir) {
  BEN_TRACE_FN("core_cooling__list_dir_entries", "src/core_cooling.ben", 15);
  BEN_TRACE_LINE(16);
  auto r = fs_list_dir(dir);
  BEN_TRACE_LINE(17);
  if (static_cast<bool>(r)) {
    return r.unwrap();
  }
  BEN_TRACE_LINE(19);
  return {};
}

ben::String core_cooling__friendly_dev(const ben::String& chip, const ben::String& hw_path) {
  BEN_TRACE_FN("core_cooling__friendly_dev", "src/core_cooling.ben", 21);
  BEN_TRACE_LINE(22);
  if (((((chip == ben::String("k10temp")) || (chip == ben::String("coretemp"))) || (chip == ben::String("zenpower"))) || (chip == ben::String("cpu_thermal")))) {
    return ben::String("CPU");
  }
  BEN_TRACE_LINE(24);
  if ((((chip == ben::String("amdgpu")) || (chip == ben::String("nouveau"))) || (chip == ben::String("radeon")))) {
    return ben::String("GPU");
  }
  BEN_TRACE_LINE(26);
  if ((chip == ben::String("nvme"))) {
    auto m = ben::or_else(fs__read_text((ben::to_str(hw_path) + ben::String("/device/model"))), ben::String("")).trim();
    if ((!m.empty())) {
      return m;
    }
    return ben::String("NVMe");
  }
  BEN_TRACE_LINE(31);
  if (((chip == ben::String("spd5118")) || (chip == ben::String("jc42")))) {
    return ben::String("RAM");
  }
  BEN_TRACE_LINE(33);
  if (((ben::str_starts_with(chip, ben::String("iwlwifi")) || ben::str_starts_with(chip, ben::String("mt7"))) || ben::str_starts_with(chip, ben::String("ath")))) {
    return ben::String("Wi-Fi");
  }
  BEN_TRACE_LINE(35);
  if (((((ben::str_starts_with(chip, ben::String("nct6")) || ben::str_starts_with(chip, ben::String("it87"))) || ben::str_starts_with(chip, ben::String("it86"))) || ben::str_starts_with(chip, ben::String("f718"))) || ben::str_starts_with(chip, ben::String("w836")))) {
    return ben::String("Motherboard");
  }
  BEN_TRACE_LINE(37);
  return chip;
}

ben::String core_cooling__friendly_label(const ben::String& raw_lbl, const ben::String& kind, int64_t num) {
  BEN_TRACE_FN("core_cooling__friendly_label", "src/core_cooling.ben", 39);
  BEN_TRACE_LINE(40);
  if (raw_lbl.empty()) {
    if ((kind == ben::String("fan"))) {
      return (ben::String("Fan ") + ben::to_str(num));
    }
    return (ben::String("Temp ") + ben::to_str(num));
  }
  BEN_TRACE_LINE(44);
  if ((raw_lbl == ben::String("SYSTIN"))) {
    return ben::String("System");
  }
  BEN_TRACE_LINE(46);
  if ((raw_lbl == ben::String("CPUTIN"))) {
    return ben::String("CPU socket");
  }
  BEN_TRACE_LINE(48);
  if ((raw_lbl == ben::String("TSI0_TEMP"))) {
    return ben::String("CPU");
  }
  BEN_TRACE_LINE(50);
  if ((raw_lbl == ben::String("SMBUSMASTER 0"))) {
    return ben::String("SMBus master");
  }
  BEN_TRACE_LINE(52);
  return raw_lbl;
}

ben::Array<Sensor> core_cooling__parse_lights_out(const ben::String& raw) {
  BEN_TRACE_FN("core_cooling__parse_lights_out", "src/core_cooling.ben", 54);
  BEN_TRACE_LINE(55);
  ben::Array<Sensor> out;
  BEN_TRACE_LINE(56);
  if (raw.empty()) {
    return out;
  }
  BEN_TRACE_LINE(58);
  auto j = json__parse(raw);
  BEN_TRACE_LINE(59);
  auto dev = ben::or_else(Json__as_str(Json__get(j, ben::String("device"))), ben::String("Cooler"));
  BEN_TRACE_LINE(60);
  auto cpu_t = ben::or_else(Json__as_i64(Json__get(j, ben::String("cpu"))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(61);
  if ((cpu_t > static_cast<int64_t>(0LL))) {
    out.push_back(Sensor{ben::move(dev), ben::String("Cooler CPU"), ben::String("temp"), ben::move(cpu_t)});
  }
  BEN_TRACE_LINE(63);
  return out;
}

ben::Array<Sensor> core_cooling__read_lights_out() {
  BEN_TRACE_FN("core_cooling__read_lights_out", "src/core_cooling.ben", 65);
  BEN_TRACE_LINE(66);
  auto p = ben::String("/run/lights-out/cooler.json");
  BEN_TRACE_LINE(67);
  if ((!fs__path_exists(p))) {
    return {};
  }
  BEN_TRACE_LINE(69);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(70);
  return core_cooling__parse_lights_out(raw);
}

ben::String core_cooling__find_liquidctl() {
  BEN_TRACE_FN("core_cooling__find_liquidctl", "src/core_cooling.ben", 72);
  BEN_TRACE_LINE(73);
  auto cands = ben::make_arr_or_tup(ben::String("/run/current-system/sw/bin/liquidctl"), ben::String("/usr/bin/liquidctl"), ben::String("/usr/local/bin/liquidctl"));
  BEN_TRACE_LINE(74);
  { auto __ben_iter = cands;
  for (const auto& c : __ben_iter) {
    if (fs__path_exists(c)) {
      return c;
    }
  } }
  BEN_TRACE_LINE(77);
  auto path_str = ben::or_else(ben::env_get(ben::String("PATH")), ben::String(""));
  BEN_TRACE_LINE(78);
  { auto __ben_iter = ben::str_split(path_str, ben::String(":"));
  for (const auto& d : __ben_iter) {
    auto cand = (ben::to_str(d) + ben::String("/liquidctl"));
    if (fs__path_exists(cand)) {
      return cand;
    }
  } }
  BEN_TRACE_LINE(82);
  return ben::String("");
}

ben::Array<Sensor> core_cooling__parse_liquidctl(const ben::String& raw) {
  BEN_TRACE_FN("core_cooling__parse_liquidctl", "src/core_cooling.ben", 84);
  BEN_TRACE_LINE(85);
  ben::Array<Sensor> out;
  BEN_TRACE_LINE(86);
  if ((raw.empty() || (!ben::contains_any(raw, ben::String("\"status\""))))) {
    return out;
  }
  BEN_TRACE_LINE(89);
  auto blocks = ben::str_split(raw, ben::String("\"description\""));
  BEN_TRACE_LINE(90);
  int64_t bi = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(91);
  while ((bi < __ben_field_or_len(blocks))) {
    auto blk = (ben::String("\"description\"") + ben::to_str(blocks[bi]));
    auto jb = json__parse((ben::String("{") + ben::to_str(blk) + ben::String("}")));
    auto dev = ben::or_else(Json__as_str(Json__get(jb, ben::String("description"))), ben::String("liquidctl"));
    auto items = ben::str_split(blk, ben::String("{\"key\""));
    int64_t ii = static_cast<int64_t>(1LL);
    while ((ii < __ben_field_or_len(items))) {
      auto obj = (ben::String("{\"key\"") + ben::to_str(items[ii]));
      auto jo = json__parse(obj);
      auto key = ben::or_else(Json__as_str(Json__get(jo, ben::String("key"))), ben::String(""));
      auto unit = ben::or_else(Json__as_str(Json__get(jo, ben::String("unit"))), ben::String(""));
      auto val_raw = ben::or_else(Json__as_str(Json__get(jo, ben::String("value"))), ben::String(""));
      int64_t val = static_cast<int64_t>(0LL);
      if ((!val_raw.empty())) {
        auto dot = ben::str_index_of(val_raw, ben::String("."));
        if ((dot > static_cast<int64_t>(0LL))) {
          val = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(val_raw, static_cast<int64_t>(0LL), dot))), static_cast<int64_t>(0LL));
        } else {
          val = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(val_raw)), static_cast<int64_t>(0LL));
        }
      }
      if (((unit == ben::String("rpm")) && (val > static_cast<int64_t>(0LL)))) {
        auto lbl = key;
        if (ben::str_ends_with(lbl, ben::String(" speed"))) {
          lbl = ben::ben_slice(lbl, static_cast<int64_t>(0LL), (__ben_field_or_len(lbl) - static_cast<int64_t>(6LL)));
        }
        out.push_back(Sensor{dev, lbl, ben::String("fan"), val});
      } else {
        if ((((unit == ben::String("°C")) || (unit == ben::String("C"))) && (val > static_cast<int64_t>(0LL)))) {
          auto lbl = key;
          if (ben::str_ends_with(lbl, ben::String(" temperature"))) {
            lbl = ben::ben_slice(lbl, static_cast<int64_t>(0LL), (__ben_field_or_len(lbl) - static_cast<int64_t>(12LL)));
          }
          out.push_back(Sensor{dev, lbl, ben::String("temp"), val});
        }
      }
      ii += static_cast<int64_t>(1LL);
    }
    bi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(122);
  return out;
}

ben::Array<Sensor> core_cooling__read_liquidctl() {
  BEN_TRACE_FN("core_cooling__read_liquidctl", "src/core_cooling.ben", 124);
  BEN_TRACE_LINE(125);
  auto bin = core_cooling__find_liquidctl();
  BEN_TRACE_LINE(126);
  if (bin.empty()) {
    return {};
  }
  BEN_TRACE_LINE(128);
  auto res = process__run_cmd(bin, ben::make_arr_or_tup(ben::String("status"), ben::String("--json")));
  BEN_TRACE_LINE(129);
  if ((!static_cast<bool>(res))) {
    return {};
  }
  BEN_TRACE_LINE(131);
  return core_cooling__parse_liquidctl(res.unwrap());
}

ben::Array<Sensor> core_cooling__read_sensors() {
  BEN_TRACE_FN("core_cooling__read_sensors", "src/core_cooling.ben", 133);
  BEN_TRACE_LINE(134);
  ben::Array<Sensor> out;
  BEN_TRACE_LINE(135);
  auto entries = core_cooling__list_dir_entries(ben::String("/sys/class/hwmon"));
  BEN_TRACE_LINE(136);
  { auto __ben_iter = entries;
  for (const auto& h : __ben_iter) {
    auto hp = (ben::String("/sys/class/hwmon/") + ben::to_str(h));
    auto chip = ben::or_else(fs__read_text((ben::to_str(hp) + ben::String("/name"))), h).trim();
    auto dev = core_cooling__friendly_dev(chip, hp);
    int64_t ti = static_cast<int64_t>(1LL);
    while ((ti <= static_cast<int64_t>(8LL))) {
      auto tp = (ben::to_str(hp) + ben::String("/temp") + ben::to_str(ti) + ben::String("_input"));
      if (fs__path_exists(tp)) {
        auto mc = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(tp), ben::String("")))), static_cast<int64_t>(0LL));
        auto c = (mc / static_cast<int64_t>(1000LL));
        if (((c > static_cast<int64_t>(0LL)) && (c < static_cast<int64_t>(180LL)))) {
          auto raw_lbl = ben::or_else(fs__read_text((ben::to_str(hp) + ben::String("/temp") + ben::to_str(ti) + ben::String("_label"))), ben::String("")).trim();
          out.push_back(Sensor{dev, core_cooling__friendly_label(raw_lbl, ben::String("temp"), ti), ben::String("temp"), c});
        }
      }
      ti += static_cast<int64_t>(1LL);
    }
    int64_t fi = static_cast<int64_t>(1LL);
    while ((fi <= static_cast<int64_t>(8LL))) {
      auto fp = (ben::to_str(hp) + ben::String("/fan") + ben::to_str(fi) + ben::String("_input"));
      if (fs__path_exists(fp)) {
        auto rpm = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text(fp), ben::String("")))), static_cast<int64_t>(0LL));
        if ((rpm > static_cast<int64_t>(0LL))) {
          auto raw_lbl = ben::or_else(fs__read_text((ben::to_str(hp) + ben::String("/fan") + ben::to_str(fi) + ben::String("_label"))), ben::String("")).trim();
          out.push_back(Sensor{dev, core_cooling__friendly_label(raw_lbl, ben::String("fan"), fi), ben::String("fan"), rpm});
        }
      }
      fi += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(167);
  { auto __ben_iter = core_cooling__read_lights_out();
  for (const auto& lo : __ben_iter) {
    out.push_back(lo);
  } }
  BEN_TRACE_LINE(169);
  { auto __ben_iter = core_cooling__read_liquidctl();
  for (const auto& lq : __ben_iter) {
    out.push_back(lq);
  } }
  BEN_TRACE_LINE(171);
  return out;
}

