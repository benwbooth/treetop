#include "ben_common.hpp"

void Monitor__save_cfg(const Monitor& self) {
  BEN_TRACE_FN("Monitor__save_cfg", "src/monitor.ben", 94);
  BEN_TRACE_LINE(95);
  if (self.persist_cfg) {
    (void)(Settings__save(self.cfg));
  }
}

void Monitor__refresh(Monitor& self) {
  BEN_TRACE_FN("Monitor__refresh", "src/monitor.ben", 98);
  BEN_TRACE_LINE(99);
  if (self.held) {
    return;
  }
  BEN_TRACE_LINE(101);
  self.snap = Engine__sample_all(self.eng, self.cfg.view, self.cfg.sort_key, self.cfg.sort_desc, self.filter_text, self.cfg.show_kernel, self.cfg.store_style, self.focus_pid, self.collapsed_pids, static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(102);
  if ((self.detail_pid > static_cast<int64_t>(0LL))) {
    self.detail = core_inspect__inspect_pid(self.detail_pid);
  }
  BEN_TRACE_LINE(104);
  self.tray_icon_path = monitor__write_tray_svg(self);
}

void Monitor__toggle_collapsed(Monitor& self, int64_t pid) {
  BEN_TRACE_FN("Monitor__toggle_collapsed", "src/monitor.ben", 106);
  BEN_TRACE_LINE(107);
  ben::Array<int64_t> next;
  BEN_TRACE_LINE(108);
  auto found = false;
  BEN_TRACE_LINE(109);
  { auto __ben_iter = self.collapsed_pids;
  for (const auto& cp : __ben_iter) {
    if ((cp == pid)) {
      found = true;
    } else {
      next.push_back(cp);
    }
  } }
  BEN_TRACE_LINE(114);
  if ((!found)) {
    next.push_back(pid);
  }
  BEN_TRACE_LINE(116);
  self.collapsed_pids = ben::move(next);
}

void Monitor__set_sort(Monitor& self, const ben::String& key) {
  BEN_TRACE_FN("Monitor__set_sort", "src/monitor.ben", 118);
  BEN_TRACE_LINE(119);
  if ((self.cfg.sort_key == key)) {
    self.cfg.sort_desc = (!self.cfg.sort_desc);
  } else {
    self.cfg.sort_key = key;
    self.cfg.sort_desc = true;
  }
  BEN_TRACE_LINE(124);
  Monitor__save_cfg(self);
  BEN_TRACE_LINE(125);
  Monitor__refresh(self);
}

bool Monitor__is_col_hidden(const Monitor& self, const ben::String& key) {
  BEN_TRACE_FN("Monitor__is_col_hidden", "src/monitor.ben", 127);
  BEN_TRACE_LINE(128);
  { auto __ben_iter = self.hidden_cols;
  for (const auto& hc : __ben_iter) {
    if ((hc == key)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(131);
  return false;
}

void Monitor__toggle_col_hidden(Monitor& self, const ben::String& key) {
  BEN_TRACE_FN("Monitor__toggle_col_hidden", "src/monitor.ben", 133);
  BEN_TRACE_LINE(134);
  if ((key == ben::String("cmd"))) {
    return;
  }
  BEN_TRACE_LINE(136);
  ben::Array<ben::String> next;
  BEN_TRACE_LINE(137);
  auto found = false;
  BEN_TRACE_LINE(138);
  { auto __ben_iter = self.hidden_cols;
  for (const auto& hc : __ben_iter) {
    if ((hc == key)) {
      found = true;
    } else {
      next.push_back(hc);
    }
  } }
  BEN_TRACE_LINE(143);
  if ((!found)) {
    next.push_back(key);
  }
  BEN_TRACE_LINE(145);
  self.hidden_cols = ben::move(next);
}

void Monitor__reorder_col(Monitor& self, const ben::String& key, int64_t delta) {
  BEN_TRACE_FN("Monitor__reorder_col", "src/monitor.ben", 147);
  BEN_TRACE_LINE(148);
  if ((key == ben::String("cmd"))) {
    return;
  }
  BEN_TRACE_LINE(150);
  int64_t idx = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(151);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(152);
  while ((i < __ben_field_or_len(self.col_order))) {
    if ((self.col_order[i] == key)) {
      idx = i;
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(157);
  if ((idx < static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(159);
  auto nxt = (idx + delta);
  BEN_TRACE_LINE(160);
  if (((nxt < static_cast<int64_t>(0LL)) || (nxt >= (__ben_field_or_len(self.col_order) - static_cast<int64_t>(1LL))))) {
    return;
  }
  BEN_TRACE_LINE(162);
  auto tmp_k = self.col_order[nxt];
  BEN_TRACE_LINE(163);
  auto tmp_w = self.col_widths[nxt];
  BEN_TRACE_LINE(164);
  self.col_order.set(nxt, self.col_order[idx]);
  BEN_TRACE_LINE(165);
  self.col_widths.set(nxt, self.col_widths[idx]);
  BEN_TRACE_LINE(166);
  self.col_order.set(idx, ben::move(tmp_k));
  BEN_TRACE_LINE(167);
  self.col_widths.set(idx, ben::move(tmp_w));
}

void Monitor__resize_col(Monitor& self, const ben::String& key, int64_t delta) {
  BEN_TRACE_FN("Monitor__resize_col", "src/monitor.ben", 169);
  BEN_TRACE_LINE(170);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(171);
  while ((i < __ben_field_or_len(self.col_order))) {
    if ((self.col_order[i] == key)) {
      auto w = (self.col_widths[i] + delta);
      if ((w < static_cast<int64_t>(18LL))) {
        w = static_cast<int64_t>(18LL);
      }
      if ((w > static_cast<int64_t>(220LL))) {
        w = static_cast<int64_t>(220LL);
      }
      self.col_widths.set(i, ben::move(w));
      return;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void Monitor__dispatch(Monitor& self, const ben::String& act) {
  BEN_TRACE_FN("Monitor__dispatch", "src/monitor.ben", 182);
  BEN_TRACE_LINE(183);
  if (act.empty()) {
    return;
  }
  BEN_TRACE_LINE(185);
  if ((act == ben::String("popup:close"))) {
    self.open_menu = ben::String("");
    return;
  }
  BEN_TRACE_LINE(188);
  if ((act == ben::String("menu:toggle_app"))) {
    if ((self.open_menu == ben::String("app"))) {
      self.open_menu = ben::String("");
    } else {
      self.open_menu = ben::String("app");
    }
    return;
  }
  BEN_TRACE_LINE(194);
  if ((act == ben::String("menu:toggle_view"))) {
    if ((self.open_menu == ben::String("view"))) {
      self.open_menu = ben::String("");
    } else {
      self.open_menu = ben::String("view");
    }
    return;
  }
  BEN_TRACE_LINE(200);
  if ((act == ben::String("menu:toggle_columns"))) {
    if ((self.open_menu == ben::String("columns"))) {
      self.open_menu = ben::String("");
    } else {
      self.open_menu = ben::String("columns");
    }
    return;
  }
  BEN_TRACE_LINE(206);
  if ((act == ben::String("menu:toggle_signal"))) {
    if ((self.open_menu == ben::String("signal"))) {
      self.open_menu = ben::String("");
    } else {
      self.open_menu = ben::String("signal");
    }
    return;
  }
  BEN_TRACE_LINE(213);
  self.open_menu = ben::String("");
  BEN_TRACE_LINE(214);
  if (((act == ben::String("window:close")) || (act == ben::String("window:hide")))) {
    self.should_quit = true;
  } else {
    if ((act == ben::String("window:minimize"))) {
      ui__window_minimize();
    } else {
      if ((act == ben::String("window:maximize"))) {
        ui__window_toggle_maximize();
      } else {
        if ((act == ben::String("window:drag"))) {
          ui__window_start_move();
        } else {
          if ((act == ben::String("action:refresh"))) {
            self.held = false;
            Monitor__refresh(self);
            self.status_msg = ben::String("Refreshed");
          } else {
            if ((act == ben::String("action:hold"))) {
              self.held = (!self.held);
              if (self.held) {
                self.status_msg = ben::String("Held (Space resumes)");
              } else {
                self.status_msg = ben::String("Live");
                Monitor__refresh(self);
              }
            } else {
              if ((act == ben::String("view:tree"))) {
                self.cfg.view = ben::String("tree");
                Monitor__save_cfg(self);
                Monitor__refresh(self);
              } else {
                if ((act == ben::String("view:flat"))) {
                  self.cfg.view = ben::String("flat");
                  Monitor__save_cfg(self);
                  Monitor__refresh(self);
                } else {
                  if ((act == ben::String("view:containers"))) {
                    self.cfg.view = ben::String("containers");
                    Monitor__save_cfg(self);
                    Monitor__refresh(self);
                  } else {
                    if ((act == ben::String("view:gpu"))) {
                      self.cfg.view = ben::String("gpu");
                      Monitor__save_cfg(self);
                      Monitor__refresh(self);
                    } else {
                      if ((act == ben::String("view:toggle_tree_flat"))) {
                        if ((self.cfg.view == ben::String("tree"))) {
                          self.cfg.view = ben::String("flat");
                        } else {
                          self.cfg.view = ben::String("tree");
                        }
                        Monitor__save_cfg(self);
                        Monitor__refresh(self);
                      } else {
                        if ((act == ben::String("action:toggle_resources"))) {
                          self.cfg.show_resources = (!self.cfg.show_resources);
                          Monitor__save_cfg(self);
                        } else {
                          if ((act == ben::String("action:toggle_cards"))) {
                            self.cfg.show_cards = (!self.cfg.show_cards);
                            Monitor__save_cfg(self);
                          } else {
                            if ((act == ben::String("action:toggle_meters"))) {
                              self.cfg.show_meters = (!self.cfg.show_meters);
                              Monitor__save_cfg(self);
                            } else {
                              if ((act == ben::String("action:toggle_cpu_combined"))) {
                                self.cfg.cpu_combined = (!self.cfg.cpu_combined);
                                Monitor__save_cfg(self);
                              } else {
                                if ((act == ben::String("action:toggle_tint"))) {
                                  self.cfg.tint_columns = (!self.cfg.tint_columns);
                                  Monitor__save_cfg(self);
                                } else {
                                  if ((act == ben::String("action:toggle_kernel"))) {
                                    self.cfg.show_kernel = (!self.cfg.show_kernel);
                                    Monitor__save_cfg(self);
                                    Monitor__refresh(self);
                                  } else {
                                    if ((act == ben::String("action:toggle_root"))) {
                                      self.cfg.root_mode = (!self.cfg.root_mode);
                                      Monitor__save_cfg(self);
                                      if (self.cfg.root_mode) {
                                        self.status_msg = ben::String("Root mode enabled (pkexec --root-helper ready)");
                                      } else {
                                        self.status_msg = ben::String("Root mode off");
                                      }
                                    } else {
                                      if ((act == ben::String("action:expand_all"))) {
                                        self.collapsed_pids = {};
                                        Monitor__refresh(self);
                                      } else {
                                        if ((act == ben::String("action:collapse_all"))) {
                                          ben::Array<int64_t> cps;
                                          { auto __ben_iter = self.snap.procs;
                                          for (const auto& p : __ben_iter) {
                                            if ((p.has_children && (p.depth == static_cast<int64_t>(0LL)))) {
                                              cps.push_back(p.pid);
                                            }
                                          } }
                                          self.collapsed_pids = ben::move(cps);
                                          Monitor__refresh(self);
                                        } else {
                                          if ((act == ben::String("action:filter_focus"))) {
                                            self.filter_focused = true;
                                          } else {
                                            if ((act == ben::String("action:filter_clear"))) {
                                              self.filter_text = ben::String("");
                                              self.filter_focused = false;
                                              Monitor__refresh(self);
                                            } else {
                                              if ((act == ben::String("sort:cpu"))) {
                                                Monitor__set_sort(self, ben::String("cpu"));
                                              } else {
                                                if ((act == ben::String("sort:mem"))) {
                                                  Monitor__set_sort(self, ben::String("mem"));
                                                } else {
                                                  if ((act == ben::String("sort:pid"))) {
                                                    Monitor__set_sort(self, ben::String("pid"));
                                                  } else {
                                                    if ((act == ben::String("sort:io"))) {
                                                      Monitor__set_sort(self, ben::String("io"));
                                                    } else {
                                                      if ((act == ben::String("sort:user"))) {
                                                        Monitor__set_sort(self, ben::String("user"));
                                                      } else {
                                                        if ((act == ben::String("sort:cmd"))) {
                                                          Monitor__set_sort(self, ben::String("cmd"));
                                                        } else {
                                                          if ((act == ben::String("action:autostart"))) {
                                                            self.status_msg = autostart__set_enabled((!autostart__enabled()));
                                                          } else {
                                                            if ((act == ben::String("action:help"))) {
                                                              self.show_help = (!self.show_help);
                                                            } else {
                                                              if (ben::str_starts_with(act, ben::String("col:toggle:"))) {
                                                                Monitor__toggle_col_hidden(self, ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())));
                                                              } else {
                                                                if (ben::str_starts_with(act, ben::String("col:left:"))) {
                                                                  Monitor__reorder_col(self, ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
                                                                } else {
                                                                  if (ben::str_starts_with(act, ben::String("col:right:"))) {
                                                                    Monitor__reorder_col(self, ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(1LL));
                                                                  } else {
                                                                    if (ben::str_starts_with(act, ben::String("col:widen:"))) {
                                                                      Monitor__resize_col(self, ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(12LL));
                                                                    } else {
                                                                      if (ben::str_starts_with(act, ben::String("col:narrow:"))) {
                                                                        Monitor__resize_col(self, ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(12LL)));
                                                                      } else {
                                                                        if (ben::str_starts_with(act, ben::String("gpu:hide:"))) {
                                                                          auto card = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
                                                                          Engine__toggle_gpu_hidden(self.eng, card);
                                                                          Monitor__refresh(self);
                                                                        } else {
                                                                          if (ben::str_starts_with(act, ben::String("gpu:show:"))) {
                                                                            auto card = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
                                                                            Engine__toggle_gpu_hidden(self.eng, card);
                                                                            Monitor__refresh(self);
                                                                          } else {
                                                                            if (ben::str_starts_with(act, ben::String("proc:select:"))) {
                                                                              auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                              if ((pid > static_cast<int64_t>(0LL))) {
                                                                                self.selected_pid = ben::move(pid);
                                                                                self.filter_focused = false;
                                                                              }
                                                                            } else {
                                                                              if (ben::str_starts_with(act, ben::String("proc:inspect:"))) {
                                                                                auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                if ((pid > static_cast<int64_t>(0LL))) {
                                                                                  self.selected_pid = pid;
                                                                                  self.detail_pid = pid;
                                                                                  self.detail = core_inspect__inspect_pid(pid);
                                                                                }
                                                                              } else {
                                                                                if ((act == ben::String("proc:close_detail"))) {
                                                                                  self.detail_pid = static_cast<int64_t>(0LL);
                                                                                } else {
                                                                                  if (ben::str_starts_with(act, ben::String("proc:toggle:"))) {
                                                                                    auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                    if ((pid > static_cast<int64_t>(0LL))) {
                                                                                      Monitor__toggle_collapsed(self, pid);
                                                                                      Monitor__refresh(self);
                                                                                    }
                                                                                  } else {
                                                                                    if (ben::str_starts_with(act, ben::String("proc:focus:"))) {
                                                                                      auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                      if ((self.focus_pid == pid)) {
                                                                                        self.focus_pid = static_cast<int64_t>(0LL);
                                                                                      } else {
                                                                                        self.focus_pid = ben::move(pid);
                                                                                      }
                                                                                      Monitor__refresh(self);
                                                                                    } else {
                                                                                      if ((act == ben::String("proc:unfocus"))) {
                                                                                        self.focus_pid = static_cast<int64_t>(0LL);
                                                                                        Monitor__refresh(self);
                                                                                      } else {
                                                                                        if (ben::str_starts_with(act, ben::String("sig:"))) {
                                                                                          auto rest = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
                                                                                          auto parts = ben::str_split(rest, ben::String(":"));
                                                                                          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
                                                                                            auto sig = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(15LL));
                                                                                            auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(parts))), static_cast<int64_t>(0LL));
                                                                                            if ((pid > static_cast<int64_t>(0LL))) {
                                                                                              self.status_msg = core_actions__send_signal(pid, sig);
                                                                                              Monitor__refresh(self);
                                                                                            }
                                                                                          }
                                                                                        } else {
                                                                                          if (ben::str_starts_with(act, ben::String("nice:up:"))) {
                                                                                            auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                            if ((pid > static_cast<int64_t>(0LL))) {
                                                                                              self.status_msg = core_actions__renice(pid, static_cast<int64_t>(1LL));
                                                                                              Monitor__refresh(self);
                                                                                            }
                                                                                          } else {
                                                                                            if (ben::str_starts_with(act, ben::String("nice:down:"))) {
                                                                                              auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                              if ((pid > static_cast<int64_t>(0LL))) {
                                                                                                self.status_msg = core_actions__renice(pid, (-static_cast<int64_t>(1LL)));
                                                                                                Monitor__refresh(self);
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

void Monitor__handle_key(Monitor& self, int64_t key_code, const ben::String& ch) {
  BEN_TRACE_FN("Monitor__handle_key", "src/monitor.ben", 380);
  BEN_TRACE_LINE(382);
  if ((key_code == static_cast<int64_t>(1LL))) {
    if ((!self.open_menu.empty())) {
      self.open_menu = ben::String("");
    } else {
      if (self.show_help) {
        self.show_help = false;
      } else {
        if ((self.detail_pid > static_cast<int64_t>(0LL))) {
          self.detail_pid = static_cast<int64_t>(0LL);
        } else {
          if ((self.filter_focused || (!self.filter_text.empty()))) {
            self.filter_text = ben::String("");
            self.filter_focused = false;
            Monitor__refresh(self);
          } else {
            if ((self.focus_pid > static_cast<int64_t>(0LL))) {
              self.focus_pid = static_cast<int64_t>(0LL);
              Monitor__refresh(self);
            } else {
              self.should_quit = true;
            }
          }
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(401);
  if (self.filter_focused) {
    if ((key_code == static_cast<int64_t>(28LL))) {
      self.filter_focused = false;
      Monitor__refresh(self);
    } else {
      if ((key_code == static_cast<int64_t>(14LL))) {
        if ((__ben_field_or_len(self.filter_text) > static_cast<int64_t>(0LL))) {
          self.filter_text = ben::ben_slice(self.filter_text, static_cast<int64_t>(0LL), (__ben_field_or_len(self.filter_text) - static_cast<int64_t>(1LL)));
          Monitor__refresh(self);
        }
      } else {
        if ((!ch.empty())) {
          self.filter_text += ch;
          Monitor__refresh(self);
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(415);
  if (((ch == ben::String("/")) || (key_code == static_cast<int64_t>(61LL)))) {
    self.filter_focused = true;
  } else {
    if ((ch == ben::String(" "))) {
      Monitor__dispatch(self, ben::String("action:hold"));
    } else {
      if (((ch == ben::String("t")) || (key_code == static_cast<int64_t>(63LL)))) {
        Monitor__dispatch(self, ben::String("view:toggle_tree_flat"));
      } else {
        if ((ch == ben::String("c"))) {
          if ((self.cfg.view == ben::String("containers"))) {
            Monitor__dispatch(self, ben::String("view:tree"));
          } else {
            Monitor__dispatch(self, ben::String("view:containers"));
          }
        } else {
          if ((ch == ben::String("g"))) {
            if ((self.cfg.view == ben::String("gpu"))) {
              Monitor__dispatch(self, ben::String("view:tree"));
            } else {
              Monitor__dispatch(self, ben::String("view:gpu"));
            }
          } else {
            if ((ch == ben::String("r"))) {
              Monitor__dispatch(self, ben::String("action:toggle_resources"));
            } else {
              if ((ch == ben::String("m"))) {
                Monitor__dispatch(self, ben::String("action:toggle_meters"));
              } else {
                if ((ch == ben::String("1"))) {
                  Monitor__dispatch(self, ben::String("action:toggle_cpu_combined"));
                } else {
                  if (((ch == ben::String("K")) || (ch == ben::String("k")))) {
                    Monitor__dispatch(self, ben::String("action:toggle_kernel"));
                  } else {
                    if ((ch == ben::String("P"))) {
                      Monitor__set_sort(self, ben::String("cpu"));
                    } else {
                      if ((ch == ben::String("M"))) {
                        Monitor__set_sort(self, ben::String("mem"));
                      } else {
                        if ((((ch == ben::String("h")) || (ch == ben::String("?"))) || (key_code == static_cast<int64_t>(59LL)))) {
                          self.show_help = (!self.show_help);
                        } else {
                          if (((ch == ben::String("q")) || (key_code == static_cast<int64_t>(68LL)))) {
                            self.should_quit = true;
                          } else {
                            if (((key_code == static_cast<int64_t>(65LL)) && (self.selected_pid > static_cast<int64_t>(0LL)))) {
                              Monitor__dispatch(self, (ben::String("nice:down:") + ben::to_str(self.selected_pid)));
                            } else {
                              if (((key_code == static_cast<int64_t>(66LL)) && (self.selected_pid > static_cast<int64_t>(0LL)))) {
                                Monitor__dispatch(self, (ben::String("nice:up:") + ben::to_str(self.selected_pid)));
                              } else {
                                if (((key_code == static_cast<int64_t>(67LL)) && (self.selected_pid > static_cast<int64_t>(0LL)))) {
                                  self.open_menu = ben::String("signal");
                                } else {
                                  if (((ch == ben::String("f")) && (self.selected_pid > static_cast<int64_t>(0LL)))) {
                                    Monitor__dispatch(self, (ben::String("proc:focus:") + ben::to_str(self.selected_pid)));
                                  } else {
                                    if (((key_code == static_cast<int64_t>(28LL)) && (self.selected_pid > static_cast<int64_t>(0LL)))) {
                                      Monitor__dispatch(self, (ben::String("proc:inspect:") + ben::to_str(self.selected_pid)));
                                    } else {
                                      if ((ch == ben::String("*"))) {
                                        Monitor__dispatch(self, ben::String("action:expand_all"));
                                      } else {
                                        if ((ch == ben::String("_"))) {
                                          Monitor__dispatch(self, ben::String("action:collapse_all"));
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
        }
      }
    }
  }
}

