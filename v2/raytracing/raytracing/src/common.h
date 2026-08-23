#pragma once

#include <stdint.h>
#include <float.h>

#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

#define i8 int8_t
#define i16 int16_t
#define i32 int32_t
#define i64 int64_t

#define u8 uint8_t
#define u16 uint16_t
#define u32 uint32_t
#define u64 uint64_t

#ifndef __cplusplus
	#define true 1
	#define false 0
#endif

#define real float

#define infinity FLT_MAX

#define WIDTH 1080
#define HEIGHT 1080