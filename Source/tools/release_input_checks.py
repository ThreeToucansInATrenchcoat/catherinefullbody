"""Small regression checks for the Alpha 2 fixes; no game assets or saves needed."""
import json
import sys
import subprocess
from pathlib import Path
root = Path(__file__).resolve().parents[2]
m = json.loads((root / 'Source/build-manifest.json').read_text())
include = root / 'Source/imports/base/guest-timing/include'
piano = root / 'Source/imports/timing-audit/frame-advance-audit-2026-11-20/icon-babel-mouse-1795344580423916400'
for source in ['Source/tests/menu_navigation_test.cpp', 'Source/tests/camera_keyboard_test.cpp', 'Source/tests/window_voice_title_test.cpp', 'Source/tests/config_native_localization_test.cpp', 'Source/tests/menu_mouse_test.c', 'Source/tests/phone_mouse_test.c', 'Source/tests/puzzle_player_timing.cpp', 'Source/tests/frontend_timing_input.cpp', 'Source/tests/regional_phone_mail_test.cpp', 'Source/tools/multiplayer_input_scope_check.cpp']:
    exe = root / 'Build' / (Path(source).stem + '.exe')
    compiler = m['compiler'] if source.endswith('.c') else m['linker']
    subprocess.run([compiler, *(['-std=c++20'] if source.endswith('.cpp') else []), '-O2', '-I'+str(include), '-I'+str(root/'Source/imports/base'), '-I'+str(piano), '-I'+str(root/'Source/imports/graphics/src'), str(root/source), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
subprocess.run(['python', str(root/'Source/tests/question_animation_stack_test.py')], check=True)
subprocess.run(["python", str(root/"Source/tests/piano_language_stack_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/bindings_page_input_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/live_voice_reload_test.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/sheep_push_stack_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/sheep_transition_handoff_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/summon_movement_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/boss_camera_presentation_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/cpu_compute_fallback_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/cpu_buffer_fallback_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/render_fallback_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/texture_write_fallback_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/save_io_cadence_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_save_menu_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_distortion_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_task_filter_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_boss_feedback_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_stage_alpha_qa_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_stage_alpha_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_goal_ornament_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_qa_ornament_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_load_icon_qa_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_load_icon_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_confessional_qa_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_bar_msgwindow_qa_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_bar_mode0_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_bar_alternate_bridge_controls_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_bar_alternate_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_bar_alternate_test.py"), "--disabled", "--output-root", str(root/"Build/native-bar-alternate-disabled-test")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_confessional_model_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_confessional_post_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_camera_neutral_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_rotation_job_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_boss_shake_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_boss_shake_done_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/persistent_unlocks_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/regional_archive_lifecycle_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tools/settings_ini_check.py")], check=True)
subprocess.run(["python", str(root/"Source/tools/native_renderer_checks.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/launcher_startup_check.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/nup_setup_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/community_regional_packs_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/config_utf8_literal_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/confessional_poll_routing_test.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/puzzle_orbit_clock_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tools/test_lounge_clone_cleanup.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/dev_intoxication_test.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/fused_skin_snapshot_test.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/stencil_dynamic_test.py")], check=True)

subprocess.run(["python", str(root/"Source/tests/asset_decoder_test.py")], check=True)
subprocess.run(["python", str(root/"Source/tests/asset_decoder_cpu_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/ideal_voice_selection_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/head_attachment_geometry_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/regional_voice_config_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/regional_audio_loader_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/phone_tutorial_lock_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/version_file_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/movie_voice_track_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tools/test_cpk_translation.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/classic_font_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/classic_font_routing_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/classic_font_live_cache_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/config_graphics_scroll_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/skip_intro_menu_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tools/generate_advanced_heading.py"), "--check"], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/retired_fast_skip_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/cutscene_skip_handler_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_boss_grid_interval_test.py")], check=True)

subprocess.run([sys.executable, str(root/"Source/tests/native_boss_grid_step_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_boss_recurring_event_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_scripted_boss_camera_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_gauge_compatibility_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_gauge_curve_test.py")], check=True)
subprocess.run([sys.executable, str(root/"Source/tests/native_gauge_curve_test.py"), "--disabled"], check=True)

for test in (
    "title_skip_intro_test.py",
    "title_movie_return_test.py",
    "rapunzel_warp_lifecycle_test.py",
    "native_motion_reaction_test.py",
    "native_item_use_test.py",
    "native_colosseum_terminal_test.py",
    "native_colosseum_vm_test.py",
    "native_colosseum_results_test.py",
):
    subprocess.run([sys.executable, str(root/"Source/tests"/test)], check=True)
