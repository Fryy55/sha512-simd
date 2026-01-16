#pragma once


#if defined(__SSE__)
	#include <immintrin.h>
#elif defined(__ARM_NEON)
	#include <arm_neon.h>
#endif