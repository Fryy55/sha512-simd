#pragma once


#if defined(__clang__) || defined (__GNUC__)
	#define SHA512SIMD_RESTRICT __restrict__
#elif defined (_MSC_VER)
	#define SHA512SIMD_RESTRICT __restrict
#else
	#define SHA512SIMD_RESTRICT
#endif

#define SHA512SIMD_SCHEDULE_MESSAGE(word1, word2, word4, word5) \
	do { \
		word5 = _mm256_sha512msg2_epi64( \
			_mm256_sha512msg1_epi64(word1, _mm256_castsi256_si128(word2)), \
			word4 \
		); \
	} while (false)

#define SHA512SIMD_HASH_ROUND(wi, offset) \
	do { \
		auto kYmm = _mm256_load_si256(reinterpret_cast<__m256i const*>(constants::K.data() + offset)); \
		auto wK = _mm256_add_epi64(wi, kYmm); \
		auto newState2 = _mm256_sha512rnds2_epi64(state2, state1, _mm256_castsi256_si128(wK)); \
		auto newState1 = _mm256_sha512rnds2_epi64(state1, newState2, _mm256_extracti128_si256(wK, 1)); \
		state1 = newState1; \
		state2 = newState2; \
	} while (false)