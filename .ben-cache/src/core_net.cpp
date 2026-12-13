#include "ben_common.hpp"

NetTracker core_net__new_tracker() {
  BEN_TRACE_FN("core_net__new_tracker", "src/core_net.ben", 28);
  BEN_TRACE_LINE(29);
  return NetTracker{{}, {}, {}, {}, {}};
}

int64_t core_net__find_iface(const ben::Array<ben::String>& names, const ben::String& target) {
  BEN_TRACE_FN("core_net__find_iface", "src/core_net.ben", 31);
  BEN_TRACE_LINE(32);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(33);
  while ((i < __ben_field_or_len(names))) {
    if ((names[i] == target)) {
      return i;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(37);
  return (-static_cast<int64_t>(1LL));
}

NetSample core_net__sample_net(NetTracker& tr) {
  BEN_TRACE_FN("core_net__sample_net", "src/core_net.ben", 39);
  BEN_TRACE_LINE(40);
  auto now_ms = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(41);
  auto dt_ms = (now_ms - tr.last_ms);
  BEN_TRACE_LINE(42);
  if (((!tr.has_prev) || (dt_ms < static_cast<int64_t>(50LL)))) {
    dt_ms = static_cast<int64_t>(1000LL);
  }
  BEN_TRACE_LINE(44);
  tr.last_ms = ben::move(now_ms);
  BEN_TRACE_LINE(46);
  auto p = ben::String("/proc/net/dev");
  BEN_TRACE_LINE(47);
  if ((!fs__path_exists(p))) {
    return NetSample{{}, {}, {}, {}, {}, {}};
  }
  BEN_TRACE_LINE(49);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(50);
  int64_t rx_tot = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(51);
  int64_t tx_tot = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(52);
  int64_t rx_rate_tot = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(53);
  int64_t tx_rate_tot = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(54);
  int64_t count = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(55);
  ben::Array<NetIface> ifaces;
  BEN_TRACE_LINE(56);
  ben::Array<ben::String> next_names;
  BEN_TRACE_LINE(57);
  ben::Array<int64_t> next_rx;
  BEN_TRACE_LINE(58);
  ben::Array<int64_t> next_tx;
  BEN_TRACE_LINE(60);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    if ((!ben::contains_any(line, ben::String(":")))) {
      continue;
    }
    auto parts = ben::str_split(line, ben::String(":"));
    if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
      continue;
    }
    auto iface = ben::get_idx<0>(parts).trim();
    if ((iface == ben::String("lo"))) {
      continue;
    }
    ben::Array<ben::String> cols;
    { auto __ben_iter = ben::str_split(ben::get_idx<1>(parts).trim(), ben::String(" "));
    for (const auto& tok : __ben_iter) {
      if ((!tok.empty())) {
        cols.push_back(tok);
      }
    } }
    if ((__ben_field_or_len(cols) < static_cast<int64_t>(9LL))) {
      continue;
    }
    auto rx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(cols))), static_cast<int64_t>(0LL));
    auto tx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(cols[static_cast<int64_t>(8LL)])), static_cast<int64_t>(0LL));
    next_names.push_back(iface);
    next_rx.push_back(rx);
    next_tx.push_back(tx);
    auto pidx = core_net__find_iface(tr.prev_names, iface);
    int64_t r_bps = static_cast<int64_t>(0LL);
    int64_t t_bps = static_cast<int64_t>(0LL);
    if ((tr.has_prev && (pidx >= static_cast<int64_t>(0LL)))) {
      auto dr = (rx - tr.prev_rx[pidx]);
      auto dt_ = (tx - tr.prev_tx[pidx]);
      if ((dr > static_cast<int64_t>(0LL))) {
        r_bps = ((dr * static_cast<int64_t>(1000LL)) / dt_ms);
      }
      if ((dt_ > static_cast<int64_t>(0LL))) {
        t_bps = ((dt_ * static_cast<int64_t>(1000LL)) / dt_ms);
      }
    }
    auto physical = ((fs__path_exists((ben::String("/sys/class/net/") + ben::to_str(iface) + ben::String("/device"))) || ben::str_starts_with(iface, ben::String("wg"))) || ben::str_starts_with(iface, ben::String("tailscale")));
    auto up = (ben::or_else(fs__read_text((ben::String("/sys/class/net/") + ben::to_str(iface) + ben::String("/operstate"))), ben::String("")).trim() == ben::String("up"));
    if (physical) {
      rx_tot += rx;
      tx_tot += tx;
      rx_rate_tot += r_bps;
      tx_rate_tot += t_bps;
    }
    if (((physical || (r_bps > static_cast<int64_t>(0LL))) || (t_bps > static_cast<int64_t>(0LL)))) {
      count += static_cast<int64_t>(1LL);
      ifaces.push_back(NetIface{iface, r_bps, t_bps, physical, up});
    }
  } }
  BEN_TRACE_LINE(108);
  tr.prev_names = ben::move(next_names);
  BEN_TRACE_LINE(109);
  tr.prev_rx = ben::move(next_rx);
  BEN_TRACE_LINE(110);
  tr.prev_tx = ben::move(next_tx);
  BEN_TRACE_LINE(111);
  tr.has_prev = true;
  BEN_TRACE_LINE(113);
  return NetSample{rx_tot, tx_tot, rx_rate_tot, tx_rate_tot, count, ben::move(ifaces)};
}

ben::Array<ben::String> core_net__proc_socket_inodes() {
  BEN_TRACE_FN("core_net__proc_socket_inodes", "src/core_net.ben", 127);
  BEN_TRACE_LINE(128);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(129);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("/proc/net/tcp"), ben::String("/proc/net/tcp6"), ben::String("/proc/net/udp"), ben::String("/proc/net/udp6"));
  for (const auto& fpath : __ben_iter) {
    auto raw = ben::or_else(fs__read_text(fpath), ben::String(""));
    auto first = true;
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& line : __ben_iter) {
      if (first) {
        first = false;
        continue;
      }
      ben::Array<ben::String> cols;
      { auto __ben_iter = ben::str_split(line.trim(), ben::String(" "));
      for (const auto& tok : __ben_iter) {
        if ((!tok.empty())) {
          cols.push_back(tok);
        }
      } }
      if ((__ben_field_or_len(cols) >= static_cast<int64_t>(10LL))) {
        auto inode = cols[static_cast<int64_t>(9LL)];
        if (((inode != ben::String("0")) && (!inode.empty()))) {
          out.push_back((ben::to_str(inode) + ben::String(":") + ben::to_str(ben::get_idx<4>(cols))));
        }
      }
    } }
  } }
  BEN_TRACE_LINE(144);
  return out;
}

NetSample core_net__read_net() {
  BEN_TRACE_FN("core_net__read_net", "src/core_net.ben", 146);
  BEN_TRACE_LINE(147);
  auto tr = core_net__new_tracker();
  BEN_TRACE_LINE(148);
  return NetTracker__sample_net_state(tr);
}

