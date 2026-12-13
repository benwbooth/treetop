#include "ben_common.hpp"

void tui_input__handle_mouse(TuiApp& a, const ben::String& ev) {
  BEN_TRACE_FN("tui_input__handle_mouse", "src/tui_input.ben", 9);
  BEN_TRACE_LINE(10);
  if (ben::str_starts_with(ev, ben::String("MOUSE:wheel:up:"))) {
    if ((a.selected_idx > static_cast<int64_t>(0LL))) {
      a.selected_idx -= static_cast<int64_t>(3LL);
      if ((a.selected_idx < static_cast<int64_t>(0LL))) {
        a.selected_idx = static_cast<int64_t>(0LL);
      }
    }
    return;
  }
  BEN_TRACE_LINE(16);
  if (ben::str_starts_with(ev, ben::String("MOUSE:wheel:down:"))) {
    if ((__ben_field_or_len(a.snap.procs) > static_cast<int64_t>(0LL))) {
      a.selected_idx += static_cast<int64_t>(3LL);
      if ((a.selected_idx >= __ben_field_or_len(a.snap.procs))) {
        a.selected_idx = (__ben_field_or_len(a.snap.procs) - static_cast<int64_t>(1LL));
      }
    }
    return;
  }
  BEN_TRACE_LINE(22);
  if (ben::str_starts_with(ev, ben::String("MOUSE:press:0:"))) {
    auto parts = ben::str_split(ev, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(5LL))) {
      auto row = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<4>(parts))), static_cast<int64_t>(0LL));
      auto idx = (((row - a.table_top_row) - static_cast<int64_t>(1LL)) + a.scroll_offset);
      if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(a.snap.procs)))) {
        if ((a.selected_idx == idx)) {
          auto pid = TuiApp__tui_selected_pid(a);
          if ((pid > static_cast<int64_t>(0LL))) {
            a.detail_pid = pid;
            a.detail = core_inspect__inspect_pid(pid);
          }
        } else {
          a.selected_idx = ben::move(idx);
        }
      }
    }
  }
}

void tui_input__handle_key(TuiApp& a, const ben::String& key) {
  BEN_TRACE_FN("tui_input__handle_key", "src/tui_input.ben", 36);
  BEN_TRACE_LINE(37);
  if (key.empty()) {
    return;
  }
  BEN_TRACE_LINE(39);
  if ((((key == ben::String("CTRL-C")) || (key == ben::String("Ctrl+C"))) || (key == ben::String("CTRL-Q")))) {
    a.should_quit = true;
    return;
  }
  BEN_TRACE_LINE(44);
  if ((ben::str_starts_with(key, ben::String("MOUSE:")) || ben::str_starts_with(key, ben::String("Mouse:")))) {
    tui_input__handle_mouse(a, key);
    return;
  }
  BEN_TRACE_LINE(49);
  if (a.show_signal_menu) {
    auto sigs = core_actions__signal_list();
    if ((((key == ben::String("ESC")) || (key == ben::String("Esc"))) || (key == ben::String("q")))) {
      a.show_signal_menu = false;
    } else {
      if (((key == ben::String("UP")) || (key == ben::String("Up")))) {
        if ((a.signal_idx > static_cast<int64_t>(0LL))) {
          a.signal_idx -= static_cast<int64_t>(1LL);
        }
      } else {
        if ((((key == ben::String("DOWN")) || (key == ben::String("Down"))) || (key == ben::String("j")))) {
          if (((a.signal_idx + static_cast<int64_t>(1LL)) < __ben_field_or_len(sigs))) {
            a.signal_idx += static_cast<int64_t>(1LL);
          }
        } else {
          if (((key == ben::String("ENTER")) || (key == ben::String("Enter")))) {
            auto pid = TuiApp__tui_selected_pid(a);
            if ((((pid > static_cast<int64_t>(0LL)) && (a.signal_idx >= static_cast<int64_t>(0LL))) && (a.signal_idx < __ben_field_or_len(sigs)))) {
              a.status_msg = core_actions__send_signal(pid, sigs[a.signal_idx].num);
            }
            a.show_signal_menu = false;
            TuiApp__tui_refresh(a);
          }
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(68);
  if ((a.detail_pid > static_cast<int64_t>(0LL))) {
    if ((((((key == ben::String("ESC")) || (key == ben::String("Esc"))) || (key == ben::String("q"))) || (key == ben::String("ENTER"))) || (key == ben::String("Enter")))) {
      a.detail_pid = static_cast<int64_t>(0LL);
    }
    return;
  }
  BEN_TRACE_LINE(73);
  if (a.filter_mode) {
    if (((key == ben::String("ENTER")) || (key == ben::String("Enter")))) {
      a.filter_mode = false;
      TuiApp__tui_refresh(a);
    } else {
      if (((key == ben::String("ESC")) || (key == ben::String("Esc")))) {
        a.filter_text = ben::String("");
        a.filter_mode = false;
        TuiApp__tui_refresh(a);
      } else {
        if (((key == ben::String("BACKSPACE")) || (key == ben::String("Backspace")))) {
          if ((__ben_field_or_len(a.filter_text) > static_cast<int64_t>(0LL))) {
            a.filter_text = ben::ben_slice(a.filter_text, static_cast<int64_t>(0LL), (__ben_field_or_len(a.filter_text) - static_cast<int64_t>(1LL)));
            TuiApp__tui_refresh(a);
          }
        } else {
          if (((key == ben::String(" ")) || (key == ben::String("Space")))) {
            a.filter_text += ben::String(" ");
            TuiApp__tui_refresh(a);
          } else {
            if ((__ben_field_or_len(key) == static_cast<int64_t>(1LL))) {
              a.filter_text += key;
              TuiApp__tui_refresh(a);
            }
          }
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(93);
  if (((key == ben::String("q")) || (key == ben::String("F10")))) {
    a.should_quit = true;
  } else {
    if (((key == ben::String("ESC")) || (key == ben::String("Esc")))) {
      if (a.show_help) {
        a.show_help = false;
      } else {
        if ((!a.filter_text.empty())) {
          a.filter_text = ben::String("");
          TuiApp__tui_refresh(a);
        } else {
          if ((a.focus_pid > static_cast<int64_t>(0LL))) {
            a.focus_pid = static_cast<int64_t>(0LL);
            TuiApp__tui_refresh(a);
          } else {
            a.should_quit = true;
          }
        }
      }
    } else {
      if (((key == ben::String("UP")) || (key == ben::String("Up")))) {
        if ((a.selected_idx > static_cast<int64_t>(0LL))) {
          a.selected_idx -= static_cast<int64_t>(1LL);
        }
      } else {
        if ((((key == ben::String("DOWN")) || (key == ben::String("Down"))) || (key == ben::String("j")))) {
          if (((a.selected_idx + static_cast<int64_t>(1LL)) < __ben_field_or_len(a.snap.procs))) {
            a.selected_idx += static_cast<int64_t>(1LL);
          }
        } else {
          if (((key == ben::String("PGUP")) || (key == ben::String("PageUp")))) {
            a.selected_idx -= static_cast<int64_t>(10LL);
            if ((a.selected_idx < static_cast<int64_t>(0LL))) {
              a.selected_idx = static_cast<int64_t>(0LL);
            }
          } else {
            if (((key == ben::String("PGDN")) || (key == ben::String("PageDown")))) {
              a.selected_idx += static_cast<int64_t>(10LL);
              if (((a.selected_idx >= __ben_field_or_len(a.snap.procs)) && (__ben_field_or_len(a.snap.procs) > static_cast<int64_t>(0LL)))) {
                a.selected_idx = (__ben_field_or_len(a.snap.procs) - static_cast<int64_t>(1LL));
              }
            } else {
              if (((key == ben::String("HOME")) || (key == ben::String("Home")))) {
                a.selected_idx = static_cast<int64_t>(0LL);
              } else {
                if (((key == ben::String("END")) || (key == ben::String("End")))) {
                  if ((__ben_field_or_len(a.snap.procs) > static_cast<int64_t>(0LL))) {
                    a.selected_idx = (__ben_field_or_len(a.snap.procs) - static_cast<int64_t>(1LL));
                  }
                } else {
                  if (((key == ben::String("/")) || (key == ben::String("F3")))) {
                    a.filter_mode = true;
                  } else {
                    if ((((key == ben::String(" ")) || (key == ben::String("Space"))) || (key == ben::String("Z")))) {
                      a.held = (!a.held);
                      if (a.held) {
                        a.status_msg = ben::String("Held (Space to resume)");
                      } else {
                        a.status_msg = ben::String("Live");
                        TuiApp__tui_refresh(a);
                      }
                    } else {
                      if (((key == ben::String("t")) || (key == ben::String("F5")))) {
                        if ((a.cfg.view == ben::String("tree"))) {
                          a.cfg.view = ben::String("flat");
                        } else {
                          a.cfg.view = ben::String("tree");
                        }
                        (void)(Settings__save(a.cfg));
                        TuiApp__tui_refresh(a);
                      } else {
                        if ((key == ben::String("c"))) {
                          if ((a.cfg.view == ben::String("containers"))) {
                            a.cfg.view = ben::String("tree");
                          } else {
                            a.cfg.view = ben::String("containers");
                          }
                          (void)(Settings__save(a.cfg));
                          TuiApp__tui_refresh(a);
                        } else {
                          if ((key == ben::String("g"))) {
                            if ((a.cfg.view == ben::String("gpu"))) {
                              a.cfg.view = ben::String("tree");
                            } else {
                              a.cfg.view = ben::String("gpu");
                            }
                            (void)(Settings__save(a.cfg));
                            TuiApp__tui_refresh(a);
                          } else {
                            if ((key == ben::String("K"))) {
                              a.cfg.show_kernel = (!a.cfg.show_kernel);
                              (void)(Settings__save(a.cfg));
                              TuiApp__tui_refresh(a);
                            } else {
                              if ((key == ben::String("P"))) {
                                a.cfg.sort_key = ben::String("cpu");
                                a.cfg.sort_desc = true;
                                (void)(Settings__save(a.cfg));
                                TuiApp__tui_refresh(a);
                              } else {
                                if ((key == ben::String("M"))) {
                                  a.cfg.sort_key = ben::String("mem");
                                  a.cfg.sort_desc = true;
                                  (void)(Settings__save(a.cfg));
                                  TuiApp__tui_refresh(a);
                                } else {
                                  if ((key == ben::String("T"))) {
                                    a.cfg.sort_key = ben::String("time");
                                    a.cfg.sort_desc = true;
                                    (void)(Settings__save(a.cfg));
                                    TuiApp__tui_refresh(a);
                                  } else {
                                    if ((key == ben::String("r"))) {
                                      a.cfg.show_resources = (!a.cfg.show_resources);
                                      (void)(Settings__save(a.cfg));
                                    } else {
                                      if ((key == ben::String("1"))) {
                                        a.cfg.cpu_combined = (!a.cfg.cpu_combined);
                                        (void)(Settings__save(a.cfg));
                                      } else {
                                        if ((((key == ben::String("ENTER")) || (key == ben::String("Enter"))) || (key == ben::String("i")))) {
                                          auto pid = TuiApp__tui_selected_pid(a);
                                          if ((pid > static_cast<int64_t>(0LL))) {
                                            a.detail_pid = pid;
                                            a.detail = core_inspect__inspect_pid(pid);
                                          }
                                        } else {
                                          if ((((key == ben::String("+")) || (key == ben::String("="))) || (key == ben::String("-")))) {
                                            auto pid = TuiApp__tui_selected_pid(a);
                                            if ((pid > static_cast<int64_t>(0LL))) {
                                              TuiApp__tui_toggle_collapsed(a, pid);
                                              TuiApp__tui_refresh(a);
                                            }
                                          } else {
                                            if ((key == ben::String("*"))) {
                                              a.collapsed_pids = {};
                                              TuiApp__tui_refresh(a);
                                            } else {
                                              if ((key == ben::String("_"))) {
                                                ben::Array<int64_t> cps;
                                                { auto __ben_iter = a.snap.procs;
                                                for (const auto& p : __ben_iter) {
                                                  if ((p.has_children && (p.depth == static_cast<int64_t>(0LL)))) {
                                                    cps.push_back(p.pid);
                                                  }
                                                } }
                                                a.collapsed_pids = ben::move(cps);
                                                TuiApp__tui_refresh(a);
                                              } else {
                                                if (((key == ben::String("f")) || (key == ben::String("F")))) {
                                                  auto pid = TuiApp__tui_selected_pid(a);
                                                  if ((pid > static_cast<int64_t>(0LL))) {
                                                    if ((a.focus_pid == pid)) {
                                                      a.focus_pid = static_cast<int64_t>(0LL);
                                                    } else {
                                                      a.focus_pid = ben::move(pid);
                                                    }
                                                    TuiApp__tui_refresh(a);
                                                  }
                                                } else {
                                                  if (((key == ben::String("F9")) || (key == ben::String("k")))) {
                                                    if ((TuiApp__tui_selected_pid(a) > static_cast<int64_t>(0LL))) {
                                                      a.show_signal_menu = true;
                                                      a.signal_idx = static_cast<int64_t>(0LL);
                                                    }
                                                  } else {
                                                    if (((key == ben::String("F7")) || (key == ben::String("]")))) {
                                                      auto pid = TuiApp__tui_selected_pid(a);
                                                      if ((pid > static_cast<int64_t>(0LL))) {
                                                        a.status_msg = core_actions__renice(pid, (-static_cast<int64_t>(1LL)));
                                                        TuiApp__tui_refresh(a);
                                                      }
                                                    } else {
                                                      if (((key == ben::String("F8")) || (key == ben::String("[")))) {
                                                        auto pid = TuiApp__tui_selected_pid(a);
                                                        if ((pid > static_cast<int64_t>(0LL))) {
                                                          a.status_msg = core_actions__renice(pid, static_cast<int64_t>(1LL));
                                                          TuiApp__tui_refresh(a);
                                                        }
                                                      } else {
                                                        if ((key == ben::String("x"))) {
                                                          auto pid = TuiApp__tui_selected_pid(a);
                                                          if ((pid > static_cast<int64_t>(0LL))) {
                                                            a.status_msg = core_actions__send_signal(pid, static_cast<int64_t>(15LL));
                                                            TuiApp__tui_refresh(a);
                                                          }
                                                        } else {
                                                          if ((key == ben::String("9"))) {
                                                            auto pid = TuiApp__tui_selected_pid(a);
                                                            if ((pid > static_cast<int64_t>(0LL))) {
                                                              a.status_msg = core_actions__send_signal(pid, static_cast<int64_t>(9LL));
                                                              TuiApp__tui_refresh(a);
                                                            }
                                                          } else {
                                                            if ((((key == ben::String("h")) || (key == ben::String("?"))) || (key == ben::String("F1")))) {
                                                              a.show_help = (!a.show_help);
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

