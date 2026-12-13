#include "ben_common.hpp"

ben::String core_settings__config_dir() {
  BEN_TRACE_FN("core_settings__config_dir", "src/core_settings.ben", 24);
  BEN_TRACE_LINE(25);
  auto base = ben::or_else(ben::env_get(ben::String("XDG_CONFIG_HOME")), (ben::to_str(ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/tmp"))) + ben::String("/.config")));
  BEN_TRACE_LINE(26);
  return (ben::to_str(base) + ben::String("/treetop"));
}

ben::String core_settings__settings_path() {
  BEN_TRACE_FN("core_settings__settings_path", "src/core_settings.ben", 28);
  BEN_TRACE_LINE(29);
  return (ben::to_str(core_settings__config_dir()) + ben::String("/treetop.conf"));
}

ben::String core_settings__legacy_toml_path() {
  BEN_TRACE_FN("core_settings__legacy_toml_path", "src/core_settings.ben", 31);
  BEN_TRACE_LINE(32);
  return (ben::to_str(core_settings__config_dir()) + ben::String("/settings.toml"));
}

ben::String core_settings__unquote_ini(const ben::String& v_in) {
  BEN_TRACE_FN("core_settings__unquote_ini", "src/core_settings.ben", 34);
  BEN_TRACE_LINE(35);
  auto v = v_in.trim();
  BEN_TRACE_LINE(36);
  if ((((__ben_field_or_len(v) >= static_cast<int64_t>(2LL)) && ben::str_starts_with(v, ben::String("\""))) && ben::str_ends_with(v, ben::String("\"")))) {
    v = ben::ben_slice(v, static_cast<int64_t>(1LL), (__ben_field_or_len(v) - static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(38);
  v = string__replace(v, ben::make_arr_or_tup(ben::String("\\\""), ben::String("\"")));
  BEN_TRACE_LINE(39);
  v = string__replace(v, ben::make_arr_or_tup(ben::String("\\\\"), ben::String("\\")));
  BEN_TRACE_LINE(40);
  return v;
}

void core_settings__apply_kv(Settings& s, const ben::String& k, const ben::String& v_raw) {
  BEN_TRACE_FN("core_settings__apply_kv", "src/core_settings.ben", 42);
  BEN_TRACE_LINE(43);
  auto v = core_settings__unquote_ini(v_raw);
  BEN_TRACE_LINE(44);
  if (((k == ben::String("interval_ms")) || (k == ben::String("interval")))) {
    auto iv = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(v)), static_cast<int64_t>(1000LL));
    if ((iv >= static_cast<int64_t>(100LL))) {
      s.interval_ms = ben::move(iv);
    }
  } else {
    if ((k == ben::String("view"))) {
      if (((((v == ben::String("tree")) || (v == ben::String("flat"))) || (v == ben::String("containers"))) || (v == ben::String("gpu")))) {
        s.view = ben::move(v);
      }
    } else {
      if (((k == ben::String("sort_key")) || (k == ben::String("sortKey")))) {
        s.sort_key = ben::move(v);
      } else {
        if (((k == ben::String("sort_desc")) || (k == ben::String("sortDesc")))) {
          s.sort_desc = (v == ben::String("true"));
        } else {
          if (((k == ben::String("show_resources")) || (k == ben::String("showResources")))) {
            s.show_resources = (v == ben::String("true"));
          } else {
            if (((k == ben::String("show_meters")) || (k == ben::String("showMeters")))) {
              s.show_meters = (v == ben::String("true"));
            } else {
              if (((k == ben::String("show_cards")) || (k == ben::String("showCards")))) {
                s.show_cards = (v == ben::String("true"));
              } else {
                if (((k == ben::String("show_kernel")) || (k == ben::String("showKernel")))) {
                  s.show_kernel = (v == ben::String("true"));
                } else {
                  if (((k == ben::String("cpu_combined")) || (k == ben::String("cpuCombined")))) {
                    s.cpu_combined = (v == ben::String("true"));
                  } else {
                    if (((k == ben::String("tint_columns")) || (k == ben::String("tintColumns")))) {
                      s.tint_columns = (v == ben::String("true"));
                    } else {
                      if (((k == ben::String("store_style")) || (k == ben::String("storeStyle")))) {
                        if ((!v.empty())) {
                          s.store_style = ben::move(v);
                        }
                      } else {
                        if (((k == ben::String("hidden_gpus")) || (k == ben::String("hiddenGpus")))) {
                          s.hidden_gpus = ben::move(v);
                        } else {
                          if (((k == ben::String("hidden_columns")) || (k == ben::String("hiddenColumns")))) {
                            s.hidden_columns = ben::move(v);
                          } else {
                            if (((k == ben::String("column_order")) || (k == ben::String("columnOrder")))) {
                              s.column_order = ben::move(v);
                            } else {
                              if (((k == ben::String("root_mode")) || (k == ben::String("rootMode")))) {
                                s.root_mode = (v == ben::String("true"));
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

Settings core_settings__load() {
  BEN_TRACE_FN("core_settings__load", "src/core_settings.ben", 79);
  BEN_TRACE_LINE(80);
  auto s = Settings{static_cast<int64_t>(1000LL), ben::String("tree"), ben::String("cpu"), true, true, true, true, false, true, true, ben::String("compact"), ben::String(""), ben::String("pri,ni,shr,gpus,engines,container,time"), ben::String(""), false};
  BEN_TRACE_LINE(97);
  auto conf_p = core_settings__settings_path();
  BEN_TRACE_LINE(98);
  if (fs__path_exists(conf_p)) {
    auto raw = ben::or_else(fs__read_text(conf_p), ben::String(""));
    auto section = ben::String("General");
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& line : __ben_iter) {
      auto t = line.trim();
      if (((t.empty() || ben::str_starts_with(t, ben::String("#"))) || ben::str_starts_with(t, ben::String(";")))) {
        continue;
      }
      if ((ben::str_starts_with(t, ben::String("[")) && ben::str_ends_with(t, ben::String("]")))) {
        section = ben::ben_slice(t, static_cast<int64_t>(1LL), (__ben_field_or_len(t) - static_cast<int64_t>(1LL))).trim();
        continue;
      }
      if ((section != ben::String("General"))) {
        continue;
      }
      auto eq = ben::str_index_of(t, ben::String("="));
      if ((eq > static_cast<int64_t>(0LL))) {
        auto k = ben::ben_slice(t, static_cast<int64_t>(0LL), eq).trim();
        auto v = ben::ben_slice(t, (eq + static_cast<int64_t>(1LL)), static_cast<int64_t>(t.size())).trim();
        core_settings__apply_kv(s, k, v);
      }
    } }
    return s;
  }
  BEN_TRACE_LINE(117);
  auto toml_p = core_settings__legacy_toml_path();
  BEN_TRACE_LINE(118);
  if (fs__path_exists(toml_p)) {
    auto raw = ben::or_else(fs__read_text(toml_p), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& line : __ben_iter) {
      auto t = line.trim();
      if ((t.empty() || ben::str_starts_with(t, ben::String("#")))) {
        continue;
      }
      auto eq = ben::str_index_of(t, ben::String("="));
      if ((eq > static_cast<int64_t>(0LL))) {
        auto k = ben::ben_slice(t, static_cast<int64_t>(0LL), eq).trim();
        auto v = ben::ben_slice(t, (eq + static_cast<int64_t>(1LL)), static_cast<int64_t>(t.size())).trim();
        core_settings__apply_kv(s, k, v);
      }
    } }
  }
  BEN_TRACE_LINE(129);
  return s;
}

ben::String core_settings__encode_ini(const ben::String& v) {
  BEN_TRACE_FN("core_settings__encode_ini", "src/core_settings.ben", 131);
  BEN_TRACE_LINE(132);
  if (((((ben::contains_any(v, ben::String(",")) || ben::contains_any(v, ben::String("="))) || ben::contains_any(v, ben::String("\""))) || ben::contains_any(v, ben::String(";"))) || ben::contains_any(v, ben::String("#")))) {
    auto esc = string__replace(string__replace(v, ben::make_arr_or_tup(ben::String("\\"), ben::String("\\\\"))), ben::make_arr_or_tup(ben::String("\""), ben::String("\\\"")));
    return (ben::String("\"") + ben::to_str(esc) + ben::String("\""));
  }
  BEN_TRACE_LINE(135);
  return v;
}

