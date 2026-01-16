#pragma once


#if defined(__clang__) || defined (__GNUC__)
	#define SHA512SIMD_RESTRICT __restrict__
#elif defined (_MSC_VER)
	#define SHA512SIMD_RESTRICT __restrict
#else
	#define SHA512SIMD_RESTRICT
#endif