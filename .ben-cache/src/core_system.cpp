#include "ben_common.hpp"

SystemTracker core_system__new_tracker() {
  BEN_TRACE_FN("core_system__new_tracker", "src/core_system.ben", 95);
  BEN_TRACE_LINE(96);
  return SystemTracker{{}, {}, {}, {}, {}, {}, {}};
}

CpuTimes core_system__parse_cpu_line(const ben::String& line) {
  BEN_TRACE_FN("core_system__parse_cpu_line", "src/core_system.ben", 98);
  BEN_TRACE_LINE(99);
  ben::Array<int64_t> nums;
  BEN_TRACE_LINE(100);
  auto first = true;
  BEN_TRACE_LINE(101);
  { auto __ben_iter = ben::str_split(line, ben::String(" "));
  for (const auto& tok : __ben_iter) {
    if (tok.empty()) {
      continue;
    }
    if (first) {
      first = false;
      continue;
    }
    nums.push_back(ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(tok)), static_cast<int64_t>(0LL)));
  } }
  BEN_TRACE_LINE(108);
  auto c = CpuTimes{{}, {}, {}, {}, {}, {}, {}, {}};
  BEN_TRACE_LINE(109);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(0LL))) {
    c.user = ben::get_idx<0>(nums);
  }
  BEN_TRACE_LINE(111);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(1LL))) {
    c.nice = ben::get_idx<1>(nums);
  }
  BEN_TRACE_LINE(113);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(2LL))) {
    c.sys = ben::get_idx<2>(nums);
  }
  BEN_TRACE_LINE(115);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(3LL))) {
    c.idle = ben::get_idx<3>(nums);
  }
  BEN_TRACE_LINE(117);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(4LL))) {
    c.iowait = ben::get_idx<4>(nums);
  }
  BEN_TRACE_LINE(119);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(5LL))) {
    c.irq = ben::get_idx<5>(nums);
  }
  BEN_TRACE_LINE(121);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(6LL))) {
    c.softirq = nums[static_cast<int64_t>(6LL)];
  }
  BEN_TRACE_LINE(123);
  if ((__ben_field_or_len(nums) > static_cast<int64_t>(7LL))) {
    c.steal = nums[static_cast<int64_t>(7LL)];
  }
  BEN_TRACE_LINE(125);
  return c;
}

CpuShare core_system__diff_share(const CpuTimes& prev, const CpuTimes& cur, int64_t freq_mhz) {
  BEN_TRACE_FN("core_system__diff_share", "src/core_system.ben", 127);
  BEN_TRACE_LINE(128);
  auto dt = (CpuTimes__total(cur) - CpuTimes__total(prev));
  BEN_TRACE_LINE(129);
  if ((dt <= static_cast<int64_t>(0LL))) {
    return CpuShare{{}, {}, {}, {}, {}, freq_mhz};
  }
  BEN_TRACE_LINE(131);
  auto du = (cur.user - prev.user);
  BEN_TRACE_LINE(132);
  auto dn = (cur.nice - prev.nice);
  BEN_TRACE_LINE(133);
  auto ds = (cur.sys - prev.sys);
  BEN_TRACE_LINE(134);
  auto do_ = ((((cur.iowait + cur.irq) + cur.softirq) + cur.steal) - (((prev.iowait + prev.irq) + prev.softirq) + prev.steal));
  BEN_TRACE_LINE(135);
  if ((du < static_cast<int64_t>(0LL))) {
    du = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(137);
  if ((dn < static_cast<int64_t>(0LL))) {
    dn = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(139);
  if ((ds < static_cast<int64_t>(0LL))) {
    ds = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(141);
  if ((do_ < static_cast<int64_t>(0LL))) {
    do_ = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(143);
  auto u = ((du * static_cast<int64_t>(100LL)) / dt);
  BEN_TRACE_LINE(144);
  auto n = ((dn * static_cast<int64_t>(100LL)) / dt);
  BEN_TRACE_LINE(145);
  auto sy = ((ds * static_cast<int64_t>(100LL)) / dt);
  BEN_TRACE_LINE(146);
  auto ot = ((do_ * static_cast<int64_t>(100LL)) / dt);
  BEN_TRACE_LINE(147);
  auto b = (((u + n) + sy) + ot);
  BEN_TRACE_LINE(148);
  if ((b > static_cast<int64_t>(100LL))) {
    b = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(150);
  return CpuShare{ben::move(u), ben::move(n), ben::move(sy), ben::move(ot), ben::move(b), freq_mhz};
}

int64_t core_system__parse_meminfo_kib(const ben::String& line) {
  BEN_TRACE_FN("core_system__parse_meminfo_kib", "src/core_system.ben", 158);
  BEN_TRACE_LINE(159);
  auto parts = ben::str_split(line, ben::String(":"));
  BEN_TRACE_LINE(160);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(162);
  { auto __ben_iter = ben::str_split(ben::get_idx<1>(parts).trim(), ben::String(" "));
  for (const auto& tok : __ben_iter) {
    if ((!tok.empty())) {
      return ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(tok)), static_cast<int64_t>(0LL));
    }
  } }
  BEN_TRACE_LINE(165);
  return static_cast<int64_t>(0LL);
}

ben::Array<ben::String> core_system__list_dir_entries(const ben::String& dir) {
  BEN_TRACE_FN("core_system__list_dir_entries", "src/core_system.ben", 167);
  BEN_TRACE_LINE(168);
  auto r = fs_list_dir(dir);
  BEN_TRACE_LINE(169);
  if (static_cast<bool>(r)) {
    return r.unwrap();
  }
  BEN_TRACE_LINE(171);
  return {};
}

int64_t core_system__read_cpu_temp() {
  BEN_TRACE_FN("core_system__read_cpu_temp", "src/core_system.ben", 173);
  BEN_TRACE_LINE(174);
  auto entries = core_system__list_dir_entries(ben::String("/sys/class/hwmon"));
  BEN_TRACE_LINE(175);
  { auto __ben_iter = entries;
  for (const auto& h : __ben_iter) {
    auto hp = (ben::String("/sys/class/hwmon/") + ben::to_str(h));
    auto chip = ben::or_else(fs__read_text((ben::to_str(hp) + ben::String("/name"))), ben::String("")).trim();
    if (((((chip == ben::String("k10temp")) || (chip == ben::String("coretemp"))) || (chip == ben::String("zenpower"))) || (chip == ben::String("cpu_thermal")))) {
      auto raw = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::to_str(hp) + ben::String("/temp1_input"))), ben::String("")))), static_cast<int64_t>(0LL));
      if ((raw > static_cast<int64_t>(0LL))) {
        return (raw / static_cast<int64_t>(1000LL));
      }
    }
  } }
  BEN_TRACE_LINE(182);
  return static_cast<int64_t>(0LL);
}

ben::Array<int64_t> core_system__statvfs_pair(const ben::String& path) {
  BEN_TRACE_FN("core_system__statvfs_pair", "src/core_system.ben", 184);
  BEN_TRACE_LINE(185);
  int64_t total = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(186);
  int64_t used = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(187);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_sv = ben::ffi_dlsym(h, ben::String("statvfs"));
    if ((fn_sv != static_cast<int64_t>(0LL))) {
      auto buf = ben::ffi_alloc(static_cast<int64_t>(128LL));
      if ((buf != static_cast<int64_t>(0LL))) {
        auto rc = (ben::ffi_call2(fn_sv, ben::ffi_cstr(path), buf) & static_cast<int64_t>(4294967295LL));
        if ((rc == static_cast<int64_t>(0LL))) {
          auto bsize = ben::ffi_read_i64(buf, static_cast<int64_t>(0LL));
          auto frsize = ben::ffi_read_i64(buf, static_cast<int64_t>(8LL));
          auto blocks = ben::ffi_read_i64(buf, static_cast<int64_t>(16LL));
          auto bfree = ben::ffi_read_i64(buf, static_cast<int64_t>(24LL));
          auto bs = frsize;
          if ((bs == static_cast<int64_t>(0LL))) {
            bs = bsize;
          }
          total = (blocks * bs);
          auto free_b = (bfree * bs);
          if ((total >= free_b)) {
            used = (total - free_b);
          }
        }
        ben::ffi_free(buf);
      }
    }
  }
  BEN_TRACE_LINE(207);
  return ben::make_arr_or_tup(total, used);
}

int64_t core_system__find_disk_idx(const ben::Array<ben::String>& names, const ben::String& target) {
  BEN_TRACE_FN("core_system__find_disk_idx", "src/core_system.ben", 209);
  BEN_TRACE_LINE(210);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(211);
  while ((i < __ben_field_or_len(names))) {
    if ((names[i] == target)) {
      return i;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(215);
  return (-static_cast<int64_t>(1LL));
}

bool core_system__is_real_fs(const ben::String& fstype) {
  BEN_TRACE_FN("core_system__is_real_fs", "src/core_system.ben", 217);
  BEN_TRACE_LINE(218);
  return ((((((((((((fstype == ben::String("ext4")) || (fstype == ben::String("ext3"))) || (fstype == ben::String("btrfs"))) || (fstype == ben::String("xfs"))) || (fstype == ben::String("vfat"))) || (fstype == ben::String("exfat"))) || (fstype == ben::String("f2fs"))) || (fstype == ben::String("zfs"))) || (fstype == ben::String("bcachefs"))) || (fstype == ben::String("ntfs3"))) || (fstype == ben::String("ntfs"))) || (fstype == ben::String("fuseblk")));
}

SystemSample core_system__sample_system(SystemTracker& tr) {
  BEN_TRACE_FN("core_system__sample_system", "src/core_system.ben", 220);
  BEN_TRACE_LINE(221);
  auto now_ms = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(222);
  auto dt_ms = (now_ms - tr.last_ms);
  BEN_TRACE_LINE(223);
  if (((!tr.has_prev) || (dt_ms < static_cast<int64_t>(50LL)))) {
    dt_ms = static_cast<int64_t>(1000LL);
  }
  BEN_TRACE_LINE(225);
  tr.last_ms = ben::move(now_ms);
  BEN_TRACE_LINE(227);
  auto s = SystemSample{{}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
  BEN_TRACE_LINE(230);
  int64_t mem_free = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(231);
  int64_t cached = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(232);
  int64_t sreclaim = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(233);
  int64_t shmem = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(234);
  auto mem_raw = ben::or_else(fs__read_text(ben::String("/proc/meminfo")), ben::String(""));
  BEN_TRACE_LINE(235);
  { auto __ben_iter = ben::RsValue::field_or_lines(mem_raw);
  for (const auto& line : __ben_iter) {
    if (ben::str_starts_with(line, ben::String("MemTotal:"))) {
      s.mem_total_kib = core_system__parse_meminfo_kib(line);
    } else {
      if (ben::str_starts_with(line, ben::String("MemFree:"))) {
        mem_free = core_system__parse_meminfo_kib(line);
      } else {
        if (ben::str_starts_with(line, ben::String("MemAvailable:"))) {
          s.mem_avail_kib = core_system__parse_meminfo_kib(line);
        } else {
          if (ben::str_starts_with(line, ben::String("Buffers:"))) {
            s.mem_buffers_kib = core_system__parse_meminfo_kib(line);
          } else {
            if (ben::str_starts_with(line, ben::String("Cached:"))) {
              cached = core_system__parse_meminfo_kib(line);
            } else {
              if (ben::str_starts_with(line, ben::String("SReclaimable:"))) {
                sreclaim = core_system__parse_meminfo_kib(line);
              } else {
                if (ben::str_starts_with(line, ben::String("Shmem:"))) {
                  shmem = core_system__parse_meminfo_kib(line);
                } else {
                  if (ben::str_starts_with(line, ben::String("SwapTotal:"))) {
                    s.swap_total_kib = core_system__parse_meminfo_kib(line);
                  } else {
                    if (ben::str_starts_with(line, ben::String("SwapFree:"))) {
                      s.swap_free_kib = core_system__parse_meminfo_kib(line);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(254);
  auto c_sum = ((cached + sreclaim) - shmem);
  BEN_TRACE_LINE(255);
  if ((c_sum < static_cast<int64_t>(0LL))) {
    c_sum = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(257);
  s.mem_cached_kib = ben::move(c_sum);
  BEN_TRACE_LINE(258);
  s.mem_used_kib = (((s.mem_total_kib - mem_free) - s.mem_buffers_kib) - s.mem_cached_kib);
  BEN_TRACE_LINE(259);
  if ((s.mem_used_kib < static_cast<int64_t>(0LL))) {
    s.mem_used_kib = (s.mem_total_kib - s.mem_avail_kib);
  }
  BEN_TRACE_LINE(261);
  if ((s.mem_used_kib < static_cast<int64_t>(0LL))) {
    s.mem_used_kib = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(265);
  auto stat_raw = ben::or_else(fs__read_text(ben::String("/proc/stat")), ben::String(""));
  BEN_TRACE_LINE(266);
  auto cur_total = CpuTimes{{}, {}, {}, {}, {}, {}, {}, {}};
  BEN_TRACE_LINE(267);
  ben::Array<CpuTimes> cur_cores;
  BEN_TRACE_LINE(268);
  { auto __ben_iter = ben::RsValue::field_or_lines(stat_raw);
  for (const auto& line : __ben_iter) {
    if (ben::str_starts_with(line, ben::String("cpu "))) {
      cur_total = core_system__parse_cpu_line(line);
    } else {
      if ((ben::str_starts_with(line, ben::String("cpu")) && (!ben::str_starts_with(line, ben::String("cpu "))))) {
        cur_cores.push_back(core_system__parse_cpu_line(line));
      } else {
        if (ben::str_starts_with(line, ben::String("procs_running "))) {
          s.procs_running = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(14LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
        }
      }
    }
  } }
  BEN_TRACE_LINE(275);
  s.cpu_cores = __ben_field_or_len(cur_cores);
  BEN_TRACE_LINE(276);
  s.cpu_temp_c = core_system__read_cpu_temp();
  BEN_TRACE_LINE(278);
  if ((tr.has_prev && (__ben_field_or_len(tr.prev_cores) == __ben_field_or_len(cur_cores)))) {
    auto tot = core_system__diff_share(tr.prev_total, cur_total, static_cast<int64_t>(0LL));
    s.cpu_user_pct = tot.user;
    s.cpu_nice_pct = tot.nice;
    s.cpu_sys_pct = tot.sys;
    s.cpu_other_pct = tot.other;
    s.cpu_pct = tot.busy;
    int64_t ci = static_cast<int64_t>(0LL);
    while ((ci < __ben_field_or_len(cur_cores))) {
      auto freq_khz = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::String("/sys/devices/system/cpu/cpu") + ben::to_str(ci) + ben::String("/cpufreq/scaling_cur_freq"))), ben::String("")))), static_cast<int64_t>(0LL));
      s.cores.push_back(core_system__diff_share(tr.prev_cores[ci], cur_cores[ci], (freq_khz / static_cast<int64_t>(1000LL))));
      ci += static_cast<int64_t>(1LL);
    }
  } else {
    auto dt = CpuTimes__total(cur_total);
    if ((dt > static_cast<int64_t>(0LL))) {
      s.cpu_user_pct = ((cur_total.user * static_cast<int64_t>(100LL)) / dt);
      s.cpu_nice_pct = ((cur_total.nice * static_cast<int64_t>(100LL)) / dt);
      s.cpu_sys_pct = ((cur_total.sys * static_cast<int64_t>(100LL)) / dt);
      s.cpu_pct = ((s.cpu_user_pct + s.cpu_nice_pct) + s.cpu_sys_pct);
    }
    int64_t ci = static_cast<int64_t>(0LL);
    while ((ci < __ben_field_or_len(cur_cores))) {
      auto freq_khz = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(fs__read_text((ben::String("/sys/devices/system/cpu/cpu") + ben::to_str(ci) + ben::String("/cpufreq/scaling_cur_freq"))), ben::String("")))), static_cast<int64_t>(0LL));
      auto c = cur_cores[ci];
      auto cdt = CpuTimes__total(c);
      int64_t cb = static_cast<int64_t>(0LL);
      int64_t cu = static_cast<int64_t>(0LL);
      int64_t cs = static_cast<int64_t>(0LL);
      if ((cdt > static_cast<int64_t>(0LL))) {
        cu = ((c.user * static_cast<int64_t>(100LL)) / cdt);
        cs = ((c.sys * static_cast<int64_t>(100LL)) / cdt);
        cb = (cu + cs);
      }
      ci += static_cast<int64_t>(1LL);
      s.cores.push_back(CpuShare{cu, static_cast<int64_t>(0LL), cs, static_cast<int64_t>(0LL), cb, (freq_khz / static_cast<int64_t>(1000LL))});
    }
  }
  BEN_TRACE_LINE(319);
  tr.prev_total = ben::move(cur_total);
  BEN_TRACE_LINE(320);
  tr.prev_cores = ben::move(cur_cores);
  BEN_TRACE_LINE(323);
  ben::Array<ben::String> next_dnames;
  BEN_TRACE_LINE(324);
  ben::Array<int64_t> next_drd;
  BEN_TRACE_LINE(325);
  ben::Array<int64_t> next_dwr;
  BEN_TRACE_LINE(326);
  auto d_raw = ben::or_else(fs__read_text(ben::String("/proc/diskstats")), ben::String(""));
  BEN_TRACE_LINE(327);
  { auto __ben_iter = ben::RsValue::field_or_lines(d_raw);
  for (const auto& line : __ben_iter) {
    ben::Array<ben::String> cols;
    { auto __ben_iter = ben::str_split(line.trim(), ben::String(" "));
    for (const auto& tok : __ben_iter) {
      if ((!tok.empty())) {
        cols.push_back(tok);
      }
    } }
    if ((__ben_field_or_len(cols) < static_cast<int64_t>(10LL))) {
      continue;
    }
    auto dname = ben::get_idx<2>(cols);
    if ((((ben::str_starts_with(dname, ben::String("loop")) || ben::str_starts_with(dname, ben::String("ram"))) || ben::str_starts_with(dname, ben::String("zram"))) || ben::str_starts_with(dname, ben::String("dm-")))) {
      continue;
    }
    if ((!fs__path_exists((ben::String("/sys/block/") + ben::to_str(dname))))) {
      continue;
    }
    auto rd_b = (ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<5>(cols))), static_cast<int64_t>(0LL)) * static_cast<int64_t>(512LL));
    auto wr_b = (ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(cols[static_cast<int64_t>(9LL)])), static_cast<int64_t>(0LL)) * static_cast<int64_t>(512LL));
    next_dnames.push_back(dname);
    next_drd.push_back(rd_b);
    next_dwr.push_back(wr_b);
    auto pidx = core_system__find_disk_idx(tr.prev_disk_names, dname);
    int64_t r_bps = static_cast<int64_t>(0LL);
    int64_t w_bps = static_cast<int64_t>(0LL);
    if ((tr.has_prev && (pidx >= static_cast<int64_t>(0LL)))) {
      auto dr = (rd_b - tr.prev_disk_rd[pidx]);
      auto dw = (wr_b - tr.prev_disk_wr[pidx]);
      if ((dr > static_cast<int64_t>(0LL))) {
        r_bps = ((dr * static_cast<int64_t>(1000LL)) / dt_ms);
      }
      if ((dw > static_cast<int64_t>(0LL))) {
        w_bps = ((dw * static_cast<int64_t>(1000LL)) / dt_ms);
      }
    }
    s.disk_read_bps += r_bps;
    s.disk_write_bps += w_bps;
    s.disks.push_back(DiskDev{dname, r_bps, w_bps});
  } }
  BEN_TRACE_LINE(360);
  tr.prev_disk_names = ben::move(next_dnames);
  BEN_TRACE_LINE(361);
  tr.prev_disk_rd = ben::move(next_drd);
  BEN_TRACE_LINE(362);
  tr.prev_disk_wr = ben::move(next_dwr);
  BEN_TRACE_LINE(363);
  tr.has_prev = true;
  BEN_TRACE_LINE(366);
  ben::Array<ben::String> seen_devs;
  BEN_TRACE_LINE(367);
  auto mnt_raw = ben::or_else(fs__read_text(ben::String("/proc/mounts")), ben::String(""));
  BEN_TRACE_LINE(368);
  { auto __ben_iter = ben::RsValue::field_or_lines(mnt_raw);
  for (const auto& line : __ben_iter) {
    auto f = ben::str_split(line, ben::String(" "));
    if ((__ben_field_or_len(f) < static_cast<int64_t>(3LL))) {
      continue;
    }
    auto dev = ben::get_idx<0>(f);
    auto mnt = string__replace(ben::get_idx<1>(f), ben::make_arr_or_tup(ben::String("\\040"), ben::String(" ")));
    auto fst = ben::get_idx<2>(f);
    if ((!core_system__is_real_fs(fst))) {
      continue;
    }
    if (((ben::str_starts_with(mnt, ben::String("/nix/store")) || ben::str_starts_with(mnt, ben::String("/ben/store"))) || ben::str_starts_with(mnt, ben::String("/var/lib/docker")))) {
      continue;
    }
    auto dup = false;
    { auto __ben_iter = seen_devs;
    for (const auto& sd : __ben_iter) {
      if ((sd == dev)) {
        dup = true;
        break;
      }
    } }
    if (dup) {
      continue;
    }
    seen_devs.push_back(dev);
    auto sv = core_system__statvfs_pair(mnt);
    auto tot_b = ben::get_idx<0>(sv);
    if ((tot_b > static_cast<int64_t>(0LL))) {
      auto used_b = ben::get_idx<1>(sv);
      s.filesystems.push_back(FsUsage{mnt, dev, fst, used_b, tot_b});
    }
  } }
  BEN_TRACE_LINE(399);
  auto load_raw = ben::or_else(fs__read_text(ben::String("/proc/loadavg")), ben::String("")).trim();
  BEN_TRACE_LINE(400);
  auto lparts = ben::str_split(load_raw, ben::String(" "));
  BEN_TRACE_LINE(401);
  if ((__ben_field_or_len(lparts) >= static_cast<int64_t>(3LL))) {
    s.load_1 = ben::get_idx<0>(lparts);
    s.load_5 = ben::get_idx<1>(lparts);
    s.load_15 = ben::get_idx<2>(lparts);
  }
  BEN_TRACE_LINE(407);
  auto up_raw = ben::or_else(fs__read_text(ben::String("/proc/uptime")), ben::String("0")).trim();
  BEN_TRACE_LINE(408);
  auto uparts = ben::str_split(up_raw, ben::String("."));
  BEN_TRACE_LINE(409);
  if ((__ben_field_or_len(uparts) >= static_cast<int64_t>(1LL))) {
    s.uptime_secs = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(uparts))), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(412);
  return s;
}

SystemSample core_system__read_system() {
  BEN_TRACE_FN("core_system__read_system", "src/core_system.ben", 418);
  BEN_TRACE_LINE(419);
  auto tr = core_system__new_tracker();
  BEN_TRACE_LINE(420);
  return SystemTracker__sample_sys(tr);
}

