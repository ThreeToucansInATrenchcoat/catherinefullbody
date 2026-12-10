#define catherine_announcement_frame_clock fixture_pub_clock
#define catherine_timing_progress fixture_pub_progress
#define catherine_timing_publish fixture_pub_publish
#define catherine_timing_tick fixture_pub_tick
#define catherine_publish_puzzle_visual_actor fixture_pub_publish_actor
#define catherine_animation_render_clock fixture_pub_animation
#define catherine_camera_render_clock fixture_pub_camera
#define catherine_high_refresh_active fixture_pub_high
#define catherine_native_walk_sample fixture_pub_native
#include "timing-publisher.actual.c"
void fixture_pub_reset(void){elapsed_in_tick=0;announcement_frame_epoch=0;atomic_store(&game_tick,1);atomic_store(&producer_progress_bits,0);}
