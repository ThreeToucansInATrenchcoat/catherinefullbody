#define catherine_announcement_frame_clock fixture_pub_announcement_frame_clock
#define catherine_timing_progress fixture_pub_timing_progress
#define catherine_timing_publish fixture_pub_timing_publish
#define catherine_timing_tick fixture_pub_timing_tick
#define catherine_publish_puzzle_visual_actor fixture_pub_publish_puzzle_visual_actor
#define catherine_animation_render_clock fixture_pub_animation_render_clock
#define catherine_camera_render_clock fixture_pub_camera_render_clock
#define catherine_high_refresh_active fixture_pub_high
#define catherine_native_walk_sample fixture_pub_native
#include "timing-publisher.actual.c"

/* Test-only state setup; actual publisher body remains unchanged. */
void fixture_pub_set_epoch(uint32_t epoch){announcement_frame_epoch=epoch;}
