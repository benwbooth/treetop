#include "ben_common.hpp"

ben::String core_containers__unit_for_pid(int64_t pid) {
  BEN_TRACE_FN("core_containers__unit_for_pid", "src/core_containers.ben", 16);
  BEN_TRACE_LINE(17);
  auto p = (ben::String("/proc/") + ben::to_str(pid) + ben::String("/cgroup"));
  BEN_TRACE_LINE(18);
  if ((!fs__path_exists(p))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(20);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(21);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    auto parts = ben::str_split(line, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      auto cg = ben::get_idx<2>(parts).trim();
      auto segs = ben::str_split(cg, ben::String("/"));
      if ((__ben_field_or_len(segs) > static_cast<int64_t>(0LL))) {
        auto last = segs[(-static_cast<int64_t>(1LL))];
        if ((ben::str_ends_with(last, ben::String(".service")) || ben::str_ends_with(last, ben::String(".scope")))) {
          return last;
        }
      }
    }
  } }
  BEN_TRACE_LINE(30);
  return ben::String("");
}

bool core_containers__is_hex64(const ben::String& s) {
  BEN_TRACE_FN("core_containers__is_hex64", "src/core_containers.ben", 32);
  BEN_TRACE_LINE(33);
  if ((__ben_field_or_len(s) != static_cast<int64_t>(64LL))) {
    return false;
  }
  BEN_TRACE_LINE(35);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(36);
  while ((i < static_cast<int64_t>(64LL))) {
    auto b = ben::str_byte_at(s, i);
    auto ok = ((((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(102LL)))) || ((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(70LL))));
    if ((!ok)) {
      return false;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(42);
  return true;
}

ben::String core_containers__container_id_tag(const ben::String& cgroup_raw) {
  BEN_TRACE_FN("core_containers__container_id_tag", "src/core_containers.ben", 45);
  BEN_TRACE_LINE(46);
  { auto __ben_iter = ben::RsValue::field_or_lines(cgroup_raw);
  for (const auto& line : __ben_iter) {
    auto parts = ben::str_split(line, ben::String(":"));
    if ((__ben_field_or_len(parts) < static_cast<int64_t>(3LL))) {
      continue;
    }
    auto cg = ben::get_idx<2>(parts).trim();
    auto segs = ben::str_split(cg, ben::String("/"));
    auto si = (__ben_field_or_len(segs) - static_cast<int64_t>(1LL));
    while ((si >= static_cast<int64_t>(0LL))) {
      auto seg = segs[si];
      auto engine = ben::String("docker");
      auto rest = seg;
      if (ben::str_starts_with(seg, ben::String("docker-"))) {
        engine = ben::String("docker");
        rest = ben::ben_slice(seg, static_cast<int64_t>(7LL), static_cast<int64_t>(seg.size()));
      } else {
        if (ben::str_starts_with(seg, ben::String("libpod-"))) {
          engine = ben::String("podman");
          rest = ben::ben_slice(seg, static_cast<int64_t>(7LL), static_cast<int64_t>(seg.size()));
        } else {
          if (ben::str_starts_with(seg, ben::String("cri-containerd-"))) {
            engine = ben::String("containerd");
            rest = ben::ben_slice(seg, static_cast<int64_t>(15LL), static_cast<int64_t>(seg.size()));
          } else {
            if (ben::str_starts_with(seg, ben::String("crio-"))) {
              engine = ben::String("cri-o");
              rest = ben::ben_slice(seg, static_cast<int64_t>(5LL), static_cast<int64_t>(seg.size()));
            }
          }
        }
      }
      if (ben::str_ends_with(rest, ben::String(".scope"))) {
        rest = ben::ben_slice(rest, static_cast<int64_t>(0LL), (__ben_field_or_len(rest) - static_cast<int64_t>(6LL)));
      }
      if (core_containers__is_hex64(rest)) {
        if (((engine == ben::String("docker")) && ben::contains_any(cg, ben::String("/libpod")))) {
          engine = ben::String("podman");
        }
        return (ben::to_str(engine) + ben::String(":") + ben::to_str(rest));
      }
      si -= static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(76);
  return ben::String("");
}

ben::String core_containers__unix_http_get(const ben::String& sock_path, const ben::String& req_path) {
  BEN_TRACE_FN("core_containers__unix_http_get", "src/core_containers.ben", 78);
  BEN_TRACE_LINE(79);
  if ((!fs__path_exists(sock_path))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(81);
  auto out = ben::String("");
  BEN_TRACE_LINE(82);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_socket = ben::ffi_dlsym(h, ben::String("socket"));
    auto fn_connect = ben::ffi_dlsym(h, ben::String("connect"));
    auto fn_write = ben::ffi_dlsym(h, ben::String("write"));
    auto fn_read = ben::ffi_dlsym(h, ben::String("read"));
    auto fn_close = ben::ffi_dlsym(h, ben::String("close"));
    if ((((((fn_socket != static_cast<int64_t>(0LL)) && (fn_connect != static_cast<int64_t>(0LL))) && (fn_write != static_cast<int64_t>(0LL))) && (fn_read != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      auto fd_raw = ben::ffi_call3(fn_socket, static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
      auto fd_u = (fd_raw & static_cast<int64_t>(4294967295LL));
      auto fd = fd_u;
      if ((fd_u >= static_cast<int64_t>(2147483648LL))) {
        fd = (fd_u - static_cast<int64_t>(4294967296LL));
      }
      if ((fd >= static_cast<int64_t>(0LL))) {
        auto sa = ben::ffi_alloc(static_cast<int64_t>(110LL));
        if ((sa != static_cast<int64_t>(0LL))) {
          ben::ffi_memset(sa, static_cast<int64_t>(0LL), static_cast<int64_t>(110LL));
          ben::ffi_write_u8(sa, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
          ben::ffi_write_u8(sa, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
          int64_t pi = static_cast<int64_t>(0LL);
          while (((pi < __ben_field_or_len(sock_path)) && (pi < static_cast<int64_t>(107LL)))) {
            ben::ffi_write_u8(sa, (static_cast<int64_t>(2LL) + pi), ben::str_byte_at(sock_path, pi));
            pi += static_cast<int64_t>(1LL);
          }
          auto rc = (ben::ffi_call3(fn_connect, fd, sa, static_cast<int64_t>(110LL)) & static_cast<int64_t>(4294967295LL));
          if ((rc == static_cast<int64_t>(0LL))) {
            auto req = (ben::String("GET ") + ben::to_str(req_path) + ben::String(" HTTP/1.0\r\nHost: localhost\r\n\r\n"));
            (void)(ben::ffi_call3(fn_write, fd, ben::ffi_cstr(req), __ben_field_or_len(req)));
            auto buf = ben::ffi_alloc(static_cast<int64_t>(65536LL));
            if ((buf != static_cast<int64_t>(0LL))) {
              auto n = ben::ffi_call3(fn_read, fd, buf, static_cast<int64_t>(65535LL));
              if ((n > static_cast<int64_t>(0LL))) {
                ben::ffi_write_u8(buf, n, static_cast<int64_t>(0LL));
                auto raw_resp = ben::ffi_read_cstr(buf);
                auto sep = ben::str_index_of(raw_resp, ben::String("\r\n\r\n"));
                if ((sep >= static_cast<int64_t>(0LL))) {
                  out = ben::ben_slice(raw_resp, (sep + static_cast<int64_t>(4LL)), static_cast<int64_t>(raw_resp.size()));
                }
              }
              ben::ffi_free(buf);
            }
          }
          ben::ffi_free(sa);
        }
        (void)(ben::ffi_call1(fn_close, fd));
      }
    }
  }
  BEN_TRACE_LINE(123);
  return out;
}

ben::Array<ContainerInfo> core_containers__query_containers() {
  BEN_TRACE_FN("core_containers__query_containers", "src/core_containers.ben", 125);
  BEN_TRACE_LINE(126);
  ben::Array<ben::String> socks = ben::make_arr_or_tup(ben::String("/var/run/docker.sock"), ben::String("/run/podman/podman.sock"));
  BEN_TRACE_LINE(127);
  ben::Array<ben::String> engines = ben::make_arr_or_tup(ben::String("docker"), ben::String("podman"));
  BEN_TRACE_LINE(128);
  auto rt = ben::or_else(ben::env_get(ben::String("XDG_RUNTIME_DIR")), ben::String(""));
  BEN_TRACE_LINE(129);
  if ((!rt.empty())) {
    socks.push_back((ben::to_str(rt) + ben::String("/podman/podman.sock")));
    engines.push_back(ben::String("podman"));
    socks.push_back((ben::to_str(rt) + ben::String("/docker.sock")));
    engines.push_back(ben::String("docker"));
  }
  BEN_TRACE_LINE(135);
  ben::Array<ContainerInfo> out;
  BEN_TRACE_LINE(136);
  int64_t si = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(137);
  while ((si < __ben_field_or_len(socks))) {
    auto body = core_containers__unix_http_get(socks[si], ben::String("/containers/json"));
    if (((!body.empty()) && ben::str_starts_with(body, ben::String("[")))) {
      auto eng = engines[si];
      auto items = ben::str_split(body, ben::String("{\"Id\""));
      int64_t ii = static_cast<int64_t>(1LL);
      while ((ii < __ben_field_or_len(items))) {
        auto obj = (ben::String("{\"Id\"") + ben::to_str(items[ii]));
        auto jo = json__parse(obj);
        auto cid = ben::or_else(Json__as_str(Json__get(jo, ben::String("Id"))), ben::String(""));
        auto img = ben::or_else(Json__as_str(Json__get(jo, ben::String("Image"))), ben::String(""));
        auto st = ben::or_else(Json__as_str(Json__get(jo, ben::String("Status"))), ben::String(""));
        auto cname = ben::String("");
        auto n_pos = ben::str_index_of(obj, ben::String("\"Names\""));
        if ((n_pos >= static_cast<int64_t>(0LL))) {
          auto sub = ben::ben_slice(obj, n_pos, static_cast<int64_t>(obj.size()));
          auto q1 = ben::str_index_of(sub, ben::String("[\""));
          if ((q1 >= static_cast<int64_t>(0LL))) {
            auto rest = ben::ben_slice(sub, (q1 + static_cast<int64_t>(2LL)), static_cast<int64_t>(sub.size()));
            auto q2 = ben::str_index_of(rest, ben::String("\""));
            if ((q2 > static_cast<int64_t>(0LL))) {
              cname = ben::ben_slice(rest, static_cast<int64_t>(0LL), q2);
              if (ben::str_starts_with(cname, ben::String("/"))) {
                cname = ben::ben_slice(cname, static_cast<int64_t>(1LL), static_cast<int64_t>(cname.size()));
              }
            }
          }
        }
        if ((cname.empty() && (__ben_field_or_len(cid) >= static_cast<int64_t>(12LL)))) {
          cname = ben::ben_slice(cid, static_cast<int64_t>(0LL), static_cast<int64_t>(12LL));
        }
        if ((!cid.empty())) {
          out.push_back(ContainerInfo{cid, cname, eng, img, st});
        }
        ii += static_cast<int64_t>(1LL);
      }
    }
    si += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(167);
  return out;
}

