#pragma once
#include <common.h>

u8 create_window(u32 width, u32 height);
u8 message_loop();
u8 should_quit();
void swap_buffers();
void destroy_window();
void start_timer();
double end_timer();