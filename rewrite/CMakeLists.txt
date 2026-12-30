cmake_minimum_required(VERSION 3.16)
project(ascendancy_rewrite CXX)

# ---------------------------------------------------------------------------
# Evidence rule (docs/PLAN.md rule 1): every constant in this tree cites a
# file under docs/. See src/formats/*.cpp for the format citations.
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wno-unused-parameter)

find_package(PkgConfig REQUIRED)
# zlib: savestate ZIP reader (formats/shipsave.cpp, t360). System lib, no vendoring.
find_package(ZLIB REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_MIXER REQUIRED SDL2_mixer)
# NOTE: SDL2_ttf was dropped 2026-10-05f — UI text now renders from the
# vendor .fnt faces (docs/re/fnt.md, OQ-017 CLOSED), no TTF substitute.

# Project root lets the runtime locate extracted/ and docs/ without an install
# step (the gate builds in-tree and runs headless).
add_compile_definitions(ASCENDANCY_SOURCE_DIR="${CMAKE_SOURCE_DIR}/..")

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_MIXER_INCLUDE_DIRS} src)

# ---- core: no SDL dependency, so the sim is testable headless -------------
add_library(ascend_core STATIC
  src/formats/cob.cpp
  src/formats/bin_table.cpp
  src/formats/gif.cpp
  src/formats/voc.cpp
  src/formats/flic.cpp
  src/formats/fnt.cpp
  src/formats/gamepal.cpp
  src/formats/shp.cpp
  src/formats/shipsave.cpp
  src/game/starstat.cpp
  src/game/mapgen.cpp
  src/game/research.cpp
  src/game/economy.cpp
  src/game/diplomacy.cpp
  src/game/species.cpp
  src/game/campaign.cpp
  src/game/camsave.cpp
  src/game/launchpaths.cpp  # tLAUNCH-0ARGS: zero-switch data/saves law (D47)
  src/game/shipsim.cpp
  src/game/observer.cpp
  src/game/campaign_fleet_bridge.cpp
  src/game/aggregate_oracle.cpp
)
# shipsave.cpp inflates savestate ZIPs; PUBLIC so consumers (run_tests) link it.
target_link_libraries(ascend_core PUBLIC ZLIB::ZLIB)

# ---- importer + game ------------------------------------------------------
add_library(ascend_ui STATIC
  src/ui/layout.cpp
  src/ui/boot.cpp
  src/ui/menulaw.cpp
  src/ui/vendortext.cpp
  src/ui/titlepalette.cpp
  src/ui/title.cpp
  src/ui/hudlayout.cpp
  src/ui/mapchrome.cpp
  src/ui/cam3d.cpp
  src/ui/statuslaw.cpp
  src/ui/statusbg.cpp
  src/ui/statuslist.cpp
  src/ui/fleetlist.cpp
  src/ui/planetview.cpp
  src/ui/researchview.cpp
  src/ui/exitpopup.cpp
  src/ui/abilitylaw.cpp
  src/ui/speciesmenu.cpp
  src/ui/sysview.cpp
  src/ui/raceintro.cpp
  src/ui/poppanel.cpp
  src/ui/planetwin.cpp
  src/ui/planetstrip.cpp
  src/ui/projbox.cpp
  src/ui/shipdesign.cpp
  src/ui/indpopups.cpp
  src/ui/ui.cpp
  src/ui/audio.cpp
)
target_include_directories(ascend_ui PUBLIC src ${SDL2_INCLUDE_DIRS} ${SDL2_MIXER_INCLUDE_DIRS})
target_link_libraries(ascend_ui PUBLIC ascend_core ${SDL2_LIBRARIES} ${SDL2_MIXER_LIBRARIES})

add_executable(ascendancy
  src/main.cpp
)
target_link_libraries(ascendancy PRIVATE ascend_ui)

# ---- tests ----------------------------------------------------------------
enable_testing()
add_executable(run_tests
  tests/main.cpp
  tests/test_cob.cpp
  tests/test_bin_table.cpp
  tests/test_mapgen.cpp
  tests/test_research.cpp
  tests/test_economy.cpp
  tests/test_diplomacy.cpp
  tests/test_species.cpp
  tests/test_campaign.cpp
  tests/test_timecontrols_tPF1.cpp
  tests/test_quitcause_tPF1d.cpp
  tests/test_toTitle_tESC1.cpp
  tests/test_planetescape_tp10.cpp
  tests/test_shipname_tp10shipname.cpp
  tests/test_savetitle_tp9savetitle.cpp
  tests/test_windowcount_tWIN1.cpp
  tests/test_indframe_tpf5a.cpp
  tests/test_prodboxpopup_t631.cpp
  tests/test_popupframe_t631.cpp
  tests/test_noticechrome_tp9popupchrome.cpp
  tests/test_stripanchor_tpf5.cpp
  tests/test_optionsfilter_tpf6.cpp
  tests/test_starttech_tpf8.cpp
  tests/test_strays_tpf9.cpp
  tests/test_hoverselect_tpf10.cpp
  tests/test_hoverpane_t631rshover.cpp
  tests/test_campaign_fleet_t365.cpp
  tests/test_camsave_tshipyard5.cpp
  tests/test_loadentry_tp10load.cpp
  tests/test_launchpaths_tlaunch0args.cpp
  tests/test_launchpaths_tdatacob1.cpp
  tests/test_diponattack_t204.cpp
  tests/test_dipdrift_taidf.cpp
  tests/test_invasion_war_t207.cpp
  tests/test_peace_start_txt1.cpp
  tests/test_capture_law_tD34.cpp
  tests/test_freeplanet_t631.cpp
  tests/test_shiporder_t631.cpp
  tests/test_create_colony_t631.cpp
  tests/test_pendinghull_t631shipinprog.cpp
  tests/test_pendingdesign_t631shipinproga2.cpp
  tests/test_buildpaint_t631shipinprog.cpp
  tests/test_drydock_t631shipbuild2r1.cpp
  tests/test_ghostoutline_t631.cpp
  tests/test_ruinart_t631.cpp
  tests/test_popuptext_t631popuptext.cpp
  tests/test_popupqueue_t631.cpp
  tests/test_newshipnotice_tp9nobuildpopup.cpp
  tests/test_noticering_tp9evqreplay.cpp
  tests/test_firstcontact_tFIRSTCONTACT.cpp
  tests/test_ailaunch_tAIl.cpp
  tests/test_secondstructure_tbl1.cpp
  tests/test_hovercpu_tpf6cpu.cpp
  tests/test_emergency_t201.cpp
  tests/test_demolish_t202b.cpp
  tests/test_events_tEVENTS.cpp
  tests/test_freetech_t203.cpp
  tests/test_ui_layout.cpp
  tests/test_boot_t385.cpp
  tests/test_menulaw_t387.cpp
  tests/test_newgame_t393.cpp
  tests/test_poppanel_t263.cpp
  tests/test_hudlayout_t264.cpp
  tests/test_mapchrome_t394.cpp
  tests/test_mapctl_t425.cpp
  tests/test_mapwell_t425c.cpp
  tests/test_resface_t435.cpp
  tests/test_plaque_t426.cpp
  tests/test_bandgrad_t426c.cpp
  tests/test_cam3d_t399.cpp
  tests/test_axis_t416.cpp
  tests/test_fov_tcosfov1.cpp
  tests/test_rail_t400.cpp
  tests/test_railhover_tp16hotrail.cpp
  tests/test_newgame_t401.cpp
  tests/test_racecolour_t423c.cpp
  tests/test_statuslaw_t388.cpp
  tests/test_statuslist_t402.cpp
  tests/test_planetview_t406.cpp
  tests/test_placecell_tplace1.cpp
  tests/test_projbox_tprojeta.cpp
  tests/test_planetview_t418b.cpp
  tests/test_humanbuild_thb1.cpp
  tests/test_tileoverlay_tpf3b.cpp
  tests/test_rampfill_tpf3e.cpp
  tests/test_rowart_tpf4.cpp
  tests/test_planetview_tplv2.cpp
  tests/test_listlabel_tll1.cpp
  tests/test_planame_t631.cpp
  tests/test_statusnav_t405.cpp
  tests/test_statusbg_t417b.cpp
  tests/test_reschrome_tpf11.cpp
  tests/test_statusrow_t427.cpp
  tests/test_starclick_tstarclick.cpp
  tests/test_planetstrip_t428.cpp
  tests/test_indpopups_tplb2.cpp
  tests/test_squarepopup_tpf2.cpp
  tests/test_popuplaw_tpf2d.cpp
  tests/test_abandon_tpln2.cpp
  tests/test_hover_tpln2.cpp
  tests/test_diggate_tpln24.cpp
  tests/test_hullcycle_tshipyard2.cpp
  tests/test_hullgrid_tshipyard3.cpp
  tests/test_shipdesignrail_tshipyard4b.cpp
  tests/test_shipbgr_tp10shipbgr.cpp
  tests/test_shipdeschrome_t631shipbuild2a.cpp
  tests/test_tabface_t631shipbuild2r2.cpp
  tests/test_hotface_tp14hotface.cpp
  tests/test_maphotface_tp15hotmap.cpp
  tests/test_racehothover_tp18racectrl.cpp
  tests/test_raceslotface_tp19d.cpp
  tests/test_hullgrid_spritelaw_tshipyard4c.cpp
  tests/test_designdays_tshipyard6.cpp
  tests/test_readoutrace_trosterreadout.cpp
  tests/test_seldevice_tp9shipb2.cpp
  tests/test_designblack_tp9shipb3.cpp
  tests/test_readoutanchor_tstyleblock.cpp
  tests/test_statbars_tshipyard6b.cpp
  tests/test_shipname_tshipyard5.cpp
  tests/test_shipbuilder_t5.cpp
  tests/test_tpln25_wiring_t5.cpp
  tests/test_poplayout_tPOPUPLAYOUT.cpp
  tests/test_homeplanets_tpld1.cpp
  tests/test_species_pick_tspec1.cpp
  tests/test_name_seed_tname1.cpp
  tests/test_planetfield_t428d.cpp
  tests/test_fleetlist_t407.cpp
  tests/test_fleetlist_t434.cpp
  tests/test_fleetrowclick_tfleetrowclick.cpp
  tests/test_fleethover_tfleetmap.cpp
  tests/test_fleetgutter_tfleetlistr8.cpp
  tests/test_fleetbandtop_tfleetlistr9.cpp
  tests/test_fleetrightpress_tmsg45gesture.cpp
  tests/test_fleetrowart_tfleetrow1.cpp
  tests/test_fleetrowclip_tfleetrow2clip.cpp
  tests/test_researchview_t408.cpp
  tests/test_research3d_t419.cpp
  tests/test_cornercursor_tp19ec.cpp
  tests/test_shiftshape_tp19es.cpp
  tests/test_researchhit_trsb1.cpp
  tests/test_researchgeom_trsvc.cpp
  tests/test_rescontrols_tpf7.cpp
  tests/test_resscroll_tRS_SC.cpp
  tests/test_reswinkey_treswinkey.cpp
  tests/test_pumpscale_tcospumpscale.cpp
  tests/test_releaseparam_tpf7a.cpp
  tests/test_campump_tpf7b.cpp
  tests/test_pumpcatchup_t631rsscroll.cpp
  tests/test_researchanchor_tRSV1d.cpp
  tests/test_researchfill_trsv2p.cpp
  tests/test_resapply_trsv2w.cpp
  tests/test_resevent_tresevent.cpp
  tests/test_researchnotice_tres21.cpp
  tests/test_researchedge_tres22.cpp
  tests/test_abilityfire_tres23.cpp
  tests/test_abilitygate_tabiluse.cpp
  tests/test_speciesmenu_t409.cpp
  tests/test_speciesmenu_t436.cpp
  tests/test_speciesportrait_t441.cpp
  tests/test_sysdepth_tp9sysdepth1.cpp
  tests/test_sysview_t410.cpp
  tests/test_sysfield_tsysscr2.cpp
  tests/test_bgstars_tsys2bg.cpp
  tests/test_focalpin_tsys2focal2.cpp
  tests/test_nebring_tsys2bg2.cpp
  tests/test_sundisc_tsysscr7.cpp
  tests/test_rowplanet_tsysscr8.cpp
  tests/test_planetart_tsys2pa.cpp
  tests/test_lanesprite_tsys2lanes4.cpp
  tests/test_laneconn_tsys2lanes7.cpp
  tests/test_laneconn_tsys2lanes10.cpp
  tests/test_laneconn_tsys2lanes9.cpp
  tests/test_detailart_tsys2detail2.cpp
  tests/test_rowclick_tsys2rowclick.cpp
  tests/test_shipctx_tp10l2.cpp
  tests/test_rowship_tsysscr9h.cpp
  tests/test_shiporbit_tshiporbit.cpp
  tests/test_orbitslot_tp10shiporderg.cpp
  tests/test_orbitcell_torbitcell.cpp
  tests/test_orbitalship_tpln23.cpp
  tests/test_teamblock_tsysscr9i.cpp
  tests/test_shippip_tsysscr9j.cpp
  tests/test_shipart_tsysscr9k.cpp
  tests/test_hullclass_torbitcellc.cpp
  tests/test_sysheader_tsysscr10.cpp
  tests/test_sysviewhold_tsys2rotate.cpp
  tests/test_shipfield_tp9shipgone.cpp
  tests/test_shipselect_tp10shiporder.cpp
  tests/test_pointorder_tp10l4.cpp
  tests/test_repeat_tp10rep.cpp
  tests/test_attackreq_tp10l6.cpp
  tests/test_laneblock_tp10lane.cpp
  tests/test_gizmotarget_tp10tm.cpp
  tests/test_planetpos_tp10shipcmd.cpp
  tests/test_syszoomclamp_tsysartflicker.cpp
  tests/test_syszoomlaw_t631syszoom.cpp
  tests/test_planetcount_t631planetcount.cpp
  tests/test_planetlayout_tq11planetpos.cpp
  tests/test_seenbadge_tsysscr12.cpp
  tests/test_orbitalbuild_tadjai.cpp
  tests/test_terraform_tsysscr13.cpp
  tests/test_automation_tsysscr14.cpp
  tests/test_automate_tpln26.cpp
  tests/test_homeorbit_tsysscr16.cpp
  tests/test_colonorbit_tsysscr18.cpp
  tests/test_roster_tsysscr21.cpp
  tests/test_maplook_t411.cpp
  tests/test_raceintro_t412.cpp
  tests/test_introspeckle_t424b.cpp
  tests/test_econres_t274.cpp
  tests/test_planetwin_t276.cpp
  tests/test_score_t284.cpp
  tests/test_control_t291.cpp
  tests/test_terrain_t294.cpp
  tests/test_audio.cpp
  tests/test_musiccycle_tp9musicport.cpp
  tests/test_altchordm_taltchordm.cpp
  tests/test_altchordx_taltchordx.cpp
  tests/test_altchordf_taltchordf.cpp
  tests/test_sound_t395.cpp
  tests/test_sfxpress_t404.cpp
  tests/test_ships.cpp
  tests/test_flic.cpp
  tests/test_gif_t390.cpp
  tests/test_gifport_taltchordg.cpp
  tests/test_gamepal_t398.cpp
  tests/test_fnt.cpp
  tests/test_shp.cpp
  tests/test_shipsave_t360.cpp
  tests/test_shipsave_t366.cpp
  tests/test_observer_t382.cpp
  tests/test_shipsim_t361.cpp
  tests/test_shipsim_t362.cpp
  tests/test_shipsim_t363.cpp
  tests/test_shipsim_t364.cpp
  tests/test_shipsim_t377.cpp
  tests/test_shipsim_t378.cpp
  tests/test_shipsim_t379.cpp
  tests/test_shipsim_t380.cpp
  tests/test_shipsim_t381.cpp
  tests/test_titletext_t392.cpp
  tests/test_textlaw_tA3.cpp
  tests/test_newgame_content_tNGC.cpp
  tests/test_newgame_behavior_tNGB.cpp
  src/ui/layout.cpp
  src/ui/boot.cpp
  src/ui/menulaw.cpp
  src/ui/hudlayout.cpp
  src/ui/mapchrome.cpp
  src/ui/cam3d.cpp
  src/ui/statuslaw.cpp
  src/ui/statusbg.cpp
  src/ui/statuslist.cpp
  src/ui/planetview.cpp
  src/ui/sysview.cpp
  src/ui/raceintro.cpp
  src/ui/poppanel.cpp
  src/ui/planetwin.cpp
  src/ui/planetstrip.cpp
  src/ui/projbox.cpp
  src/ui/shipdesign.cpp
  src/ui/indpopups.cpp
)
target_link_libraries(run_tests PRIVATE ascend_core ascend_ui)
add_test(NAME unit_tests COMMAND run_tests)
