#include "ben_common.hpp"

int main(int argc, char** argv) {
  ben::g_argc = argc;
  ben::g_argv = argv;
  ben::install_crash_handler();
  BEN_TRACE_FN("<main>", "src/main.ben", 1);
  BEN_TRACE_LINE(53);
  auto args = ben::cli_args();
  BEN_TRACE_LINE(54);
  if ((has_flag(args, ben::String("-h")) || has_flag(args, ben::String("--help")))) {
    ben::print(ben::String("treetop-ben [--hidden] [--toggle] [--version] [--tui] [--tui-once] [--status] [--inspect PID] [--root-helper] [--audit-ui]"));
  } else {
    if ((has_flag(args, ben::String("--version")) || has_flag(args, ben::String("-V")))) {
      ben::print(ben::String("treetop 0.1.0 (treetop-ben pure BenLang)"));
    } else {
      if (has_flag(args, ben::String("--root-helper"))) {
        core_root__helper_main();
      } else {
        if (has_flag(args, ben::String("--tui"))) {
          tui_main__run_interactive();
        } else {
          if (has_flag(args, ben::String("--tui-once"))) {
            tui_main__run_once(static_cast<int64_t>(20LL));
          } else {
            if (((__ben_field_or_len(args) > static_cast<int64_t>(2LL)) && (ben::get_idx<1>(args) == ben::String("--inspect")))) {
              core_root__inspect_main(ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(args))), static_cast<int64_t>(0LL)));
            } else {
              if (has_flag(args, ben::String("--audit-ui"))) {
                auto m = monitor__new();
                m.persist_cfg = false;
                m.cfg.view = ben::String("tree");
                m.cfg.show_resources = true;
                m.cfg.show_cards = true;
                m.cfg.show_meters = true;
                auto t0 = ui_main_window__render(m, static_cast<int64_t>(1280LL), static_cast<int64_t>(860LL), static_cast<int64_t>(0LL));
                ben::print((ben::String("hit(app_menu 20,19)   = ") + ben::to_str(ui__hit_test(t0, static_cast<int64_t>(20LL), static_cast<int64_t>(19LL)))));
                ben::print((ben::String("hit(view_dd 90,19)    = ") + ben::to_str(ui__hit_test(t0, static_cast<int64_t>(90LL), static_cast<int64_t>(19LL)))));
                ben::print((ben::String("hit(hold 270,19)      = ") + ben::to_str(ui__hit_test(t0, static_cast<int64_t>(270LL), static_cast<int64_t>(19LL)))));
                ben::print((ben::String("hit(resources 60,50)  = ") + ben::to_str(ui__hit_test(t0, static_cast<int64_t>(60LL), static_cast<int64_t>(50LL)))));
                ben::print((ben::String("hit(cpu_card 80,100)  = ") + ben::to_str(ui__hit_test(t0, static_cast<int64_t>(80LL), static_cast<int64_t>(100LL)))));
                Monitor__dispatch(m, ui__hit_test(t0, static_cast<int64_t>(90LL), static_cast<int64_t>(19LL)));
                auto t1 = ui_main_window__render(m, static_cast<int64_t>(1280LL), static_cast<int64_t>(860LL), static_cast<int64_t>(0LL));
                ben::print((ben::String("open_menu after view click = ") + ben::to_str(m.open_menu)));
                ben::print((ben::String("hit(view_dd List 100,82)   = ") + ben::to_str(ui__hit_test(t1, static_cast<int64_t>(100LL), static_cast<int64_t>(82LL)))));
                Monitor__dispatch(m, ui__hit_test(t1, static_cast<int64_t>(100LL), static_cast<int64_t>(82LL)));
                ben::print((ben::String("view after List click      = ") + ben::to_str(m.cfg.view)));
                auto t2 = ui_main_window__render(m, static_cast<int64_t>(1280LL), static_cast<int64_t>(860LL), static_cast<int64_t>(300LL));
                ben::print((ben::String("scroll_value(300)          = ") + ben::to_str(ui__ui_scroll_value(t2))));
                ben::print((ben::String("hit(app_menu when scrolled)= ") + ben::to_str(ui__hit_test(t2, static_cast<int64_t>(20LL), static_cast<int64_t>(19LL)))));
              } else {
                if (has_flag(args, ben::String("--bench-ui"))) {
                  auto m = monitor__new();
                  auto c = ui__canvas_new(static_cast<int64_t>(1280LL), static_cast<int64_t>(860LL));
                  int64_t build_total = static_cast<int64_t>(0LL);
                  int64_t render_total = static_cast<int64_t>(0LL);
                  int64_t fi = static_cast<int64_t>(0LL);
                  while ((fi < static_cast<int64_t>(30LL))) {
                    auto t0 = ben::os_monotonic_ms(ben::Unit{});
                    auto tree = ui_main_window__render(m, static_cast<int64_t>(1280LL), static_cast<int64_t>(860LL), static_cast<int64_t>(0LL));
                    auto t1 = ben::os_monotonic_ms(ben::Unit{});
                    ui__render_tree_hovered(c, tree, ben::String(""));
                    auto t2 = ben::os_monotonic_ms(ben::Unit{});
                    build_total += (t1 - t0);
                    render_total += (t2 - t1);
                    fi += static_cast<int64_t>(1LL);
                  }
                  auto total = (build_total + render_total);
                  ben::print((ben::String("BENCH_UI: 30 frames in ") + ben::to_str(total) + ben::String("ms (avg ") + ben::to_str((total / static_cast<int64_t>(30LL))) + ben::String("ms/frame: build=") + ben::to_str((build_total / static_cast<int64_t>(30LL))) + ben::String("ms render=") + ben::to_str((render_total / static_cast<int64_t>(30LL))) + ben::String("ms) gpu=") + ben::to_str(ui__ui_gpu_name())));
                } else {
                  if (has_flag(args, ben::String("--status"))) {
                    auto m = monitor__new();
                    auto s = m.snap.sys;
                    ben::print((ben::String("treetop-ben: CPU ") + ben::to_str(s.cpu_pct) + ben::String("% (") + ben::to_str(s.cpu_cores) + ben::String(" cores, ") + ben::to_str(s.cpu_temp_c) + ben::String("°C), RAM ") + ben::to_str(core_format__kib_human(s.mem_used_kib)) + ben::String(" / ") + ben::to_str(core_format__kib_human(s.mem_total_kib)) + ben::String(" (") + ben::to_str(SystemSample__mem_pct(s)) + ben::String("%), Disk R ") + ben::to_str(core_format__rate_human(s.disk_read_bps)) + ben::String(" W ") + ben::to_str(core_format__rate_human(s.disk_write_bps)) + ben::String(", Net ↓") + ben::to_str(core_format__rate_human(m.snap.net.rx_bps)) + ben::String(" ↑") + ben::to_str(core_format__rate_human(m.snap.net.tx_bps)) + ben::String(", load ") + ben::to_str(s.load_1) + ben::String(" ") + ben::to_str(s.load_5) + ben::String(" ") + ben::to_str(s.load_15) + ben::String(", up ") + ben::to_str(core_format__uptime_human(s.uptime_secs))));
                    { auto __ben_iter = m.snap.gpus;
                    for (const auto& g : __ben_iter) {
                      ben::print((ben::String("  GPU ") + ben::to_str(g.name) + ben::String(" (") + ben::to_str(g.card) + ben::String(" ") + ben::to_str(g.pdev) + ben::String("): busy=") + ben::to_str(g.busy_pct) + ben::String("% VRAM=") + ben::to_str(core_format__bytes_human(g.vram_used_bytes)) + ben::String("/") + ben::to_str(core_format__bytes_human(g.vram_total_bytes)) + ben::String(" (") + ben::to_str(GpuInfo__vram_pct(g)) + ben::String("%) ") + ben::to_str(g.temp_c) + ben::String("°C ") + ben::to_str(g.power_w) + ben::String("W ") + ben::to_str(g.link)));
                    } }
                    ben::print((ben::String("  Filesystems (") + ben::to_str(__ben_field_or_len(s.filesystems)) + ben::String("):")));
                    { auto __ben_iter = s.filesystems;
                    for (const auto& fsys : __ben_iter) {
                      ben::print((ben::String("    ") + ben::to_str(fsys.mount) + ben::String(" (") + ben::to_str(fsys.fs_type) + ben::String("): ") + ben::to_str(core_format__bytes_human(fsys.used_bytes)) + ben::String(" / ") + ben::to_str(core_format__bytes_human(fsys.total_bytes)) + ben::String(" (") + ben::to_str(FsUsage__pct(fsys)) + ben::String("%)")));
                    } }
                    ben::print((ben::String("  Top processes (") + ben::to_str(__ben_field_or_len(m.snap.procs)) + ben::String(" shown / ") + ben::to_str(m.snap.total_tasks) + ben::String(" total):")));
                    int64_t i = static_cast<int64_t>(0LL);
                    while (((i < __ben_field_or_len(m.snap.procs)) && (i < static_cast<int64_t>(10LL)))) {
                      auto p = m.snap.procs[i];
                      ben::print((ben::String("    ") + ben::to_str(p.pid) + ben::String(" ") + ben::to_str(p.user) + ben::String(" CPU=") + ben::to_str(p.cpu) + ben::String("% MEM=") + ben::to_str(p.mem) + ben::String("% ") + ben::to_str(core_format__kib_human(p.rss_kib)) + ben::String(" ") + ben::to_str(p.prefix) + ben::to_str(p.cmd)));
                      i += static_cast<int64_t>(1LL);
                    }
                  } else {
                    auto m = monitor__new();
                    m.start_hidden = has_flag(args, ben::String("--hidden"));
                    m.hidden_mode = m.start_hidden;
                    if (has_flag(args, ben::String("--toggle"))) {
                      auto cfile = control_file_path();
                      if (fs__path_exists(cfile)) {
                        (void)(fs__write_text(cfile, ben::String("toggle")));
                        ben::print(ben::String("treetop-ben: toggled running window"));
                        ben::os_exit(static_cast<int64_t>(0LL));
                      }
                    }
                    if ((!ben::or_else(ben::env_get(ben::String("BENUI_OPEN_MENU")), ben::String("")).empty())) {
                      m.open_menu = ben::or_else(ben::env_get(ben::String("BENUI_OPEN_MENU")), ben::String(""));
                    }
                    if ((ben::or_else(ben::env_get(ben::String("BENUI_SHOW_RESOURCES")), ben::String("")) == ben::String("1"))) {
                      m.cfg.show_resources = true;
                    }
                    int64_t win_w = static_cast<int64_t>(1280LL);
                    int64_t win_h = static_cast<int64_t>(860LL);
                    int64_t scroll_y = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::or_else(ben::env_get(ben::String("BENUI_SCROLL_Y")), ben::String("")))), static_cast<int64_t>(0LL));
                    if ((m.start_hidden && ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String("")).empty())) {
                      ben::print((ben::String("treetop-ben: started hidden in tray mode (CPU ") + ben::to_str(m.snap.sys.cpu_pct) + ben::String("%, RAM ") + ben::to_str(SystemSample__mem_pct(m.snap.sys)) + ben::String("%)")));
                    } else {
                      if (ui__window_open_app(ben::String("treetop"), ben::String("com.benwbooth.treetop"), true)) {
                        (void)(fs__mkdir_p(fs__parent_dir(control_file_path())));
                        (void)(fs__write_text(control_file_path(), ben::String("visible")));
                        auto init_w = ui__window_width();
                        auto init_h = ui__window_height();
                        if (((init_w >= static_cast<int64_t>(480LL)) && (init_h >= static_cast<int64_t>(360LL)))) {
                          win_w = init_w;
                          win_h = init_h;
                        }
                        auto canvas = ui__canvas_new(win_w, win_h);
                        auto last_tick = ben::os_monotonic_ms(ben::Unit{});
                        auto dirty = true;
                        auto hovered = ben::String("");
                        auto refresh_in_flight = false;
                        ben::Channel<RefreshResult> refresh_ch;
                        auto refresh_done = ben::AtomicI64(static_cast<int64_t>(0LL));
                        auto tree = ui_main_window__render(m, win_w, win_h, scroll_y);
                        while ((!m.should_quit)) {
                          if (dirty) {
                            tree = ui_main_window__render(m, win_w, win_h, scroll_y);
                            scroll_y = ui__ui_scroll_value(tree);
                            ui__render_tree_hovered(canvas, tree, hovered);
                            (void)(ui__window_present(canvas));
                            dirty = false;
                          }
                          auto ev = ui__window_wait_event_timeout(static_cast<int64_t>(100LL));
                          if ((ev < static_cast<int64_t>(0LL))) {
                            m.should_quit = true;
                          } else {
                            if ((ev == static_cast<int64_t>(1LL))) {
                              auto act = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                              if ((!act.empty())) {
                                Monitor__dispatch(m, act);
                                dirty = true;
                              } else {
                                if ((ui__mouse_y() <= static_cast<int64_t>(38LL))) {
                                  ui__window_start_move();
                                }
                              }
                            } else {
                              if ((ev == static_cast<int64_t>(2LL))) {
                                auto nw = ui__window_width();
                                auto nh = ui__window_height();
                                if (((nw >= static_cast<int64_t>(480LL)) && (nh >= static_cast<int64_t>(360LL)))) {
                                  win_w = nw;
                                  win_h = nh;
                                  ui__canvas_resize(canvas, win_w, win_h);
                                  dirty = true;
                                }
                              } else {
                                if ((ev == static_cast<int64_t>(3LL))) {
                                  scroll_y += ui__ui_scroll_dy();
                                  if ((scroll_y < static_cast<int64_t>(0LL))) {
                                    scroll_y = static_cast<int64_t>(0LL);
                                  }
                                  dirty = true;
                                } else {
                                  if ((ev == static_cast<int64_t>(4LL))) {
                                    Monitor__handle_key(m, ui__key_code(), ui__key_char());
                                    dirty = true;
                                  } else {
                                    if ((ev == static_cast<int64_t>(5LL))) {
                                      auto nhov = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                                      if ((nhov != hovered)) {
                                        hovered = nhov;
                                        dirty = true;
                                      }
                                    } else {
                                      if ((ev == static_cast<int64_t>(6LL))) {
                                        auto act = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                                        if (ben::str_starts_with(act, ben::String("proc:select:"))) {
                                          Monitor__dispatch(m, (ben::String("proc:inspect:") + ben::to_str(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())))));
                                          dirty = true;
                                        }
                                      } else {
                                        if ((ev == static_cast<int64_t>(7LL))) {
                                          dirty = true;
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                          if ((refresh_done.load() > static_cast<int64_t>(0LL))) {
                            refresh_done.store(static_cast<int64_t>(0LL));
                            auto rec = refresh_ch.recv();
                            if (rec.is_some()) {
                              auto res = rec.unwrap();
                              m.eng = res.eng;
                              m.snap = res.snap;
                              if (((res.detail_pid > static_cast<int64_t>(0LL)) && (res.detail_pid == m.detail_pid))) {
                                m.detail = res.detail;
                              }
                              refresh_in_flight = false;
                              last_tick = ben::os_monotonic_ms(ben::Unit{});
                              dirty = true;
                            }
                          }
                          auto now_ms = ben::os_monotonic_ms(ben::Unit{});
                          if ((((!m.held) && (!refresh_in_flight)) && ((now_ms - last_tick) >= m.cfg.interval_ms))) {
                            refresh_in_flight = true;
                            spawn_refresh(refresh_ch, refresh_done, m.eng, m.cfg.view, m.cfg.sort_key, m.cfg.sort_desc, m.filter_text, m.cfg.show_kernel, m.cfg.store_style, m.focus_pid, m.collapsed_pids, m.detail_pid);
                          }
                        }
                        (void)(fs__remove_file(control_file_path()));
                      } else {
                        ben::print((ben::String("treetop-ben: CPU ") + ben::to_str(m.snap.sys.cpu_pct) + ben::String("%, RAM ") + ben::to_str(SystemSample__mem_pct(m.snap.sys)) + ben::String("%, ") + ben::to_str(__ben_field_or_len(m.snap.procs)) + ben::String(" procs")));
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
  return 0;
}
