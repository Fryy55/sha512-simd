#include <sha512-simd/hash.hpp>

#include <sha512-simd/impl/macros.hpp>

#include <fstream>
#ifdef _MSC_VER
	#include <intrin.h>
#endif

using namespace sha512simd;


SHA512 sha512simd::hash(std::filesystem::path const& file) noexcept {
	std::ifstream I(file, std::ios::binary);

	alignas(std::hardware_constructive_interference_size)
		std::array<std::uint8_t, 1024z * 64z> buf;
	SHA512 ret{};

	//! TODO: addition for a total byte count
	/* std::uint64_t bytesHigh = 0u;
	std::uint64_t bytesLow = 0u;
	static auto addBytes = [&bytesHigh, &bytesLow](std::uint64_t bytes) {
		#if defined (__clang__) || defined (__GNUC__)
			__builtin_add_overflow();
		#elif defined(_MSC_VER) && defined(_M_X64)
			_addcarry_u64();
		#else

		#endif
	}; */

	static auto handleBlock = [&ret](std::uint8_t const* SHA512SIMD_RESTRICT block) {
		// a single block is 128 bytes/1024 bits = 2 ZMMs/4 YMMs
		// state is 64 bytes/512 bits = ZMM/2 YMMs
		auto statePtr = ret.data.data();

		auto state1 = _mm256_load_si256(reinterpret_cast<__m256i*>(statePtr));
		auto state2 = _mm256_load_si256(reinterpret_cast<__m256i*>(statePtr + 4u));
		// for adding at the end
		auto initState1 = state1;
		auto initState2 = state2;

		// w1-w4 - W0-W15 (4 words per YMM)
		// w1[W0-W3] w2[W4-W7] w3[W8-W11] w4[W12-W15]
		auto w1 = _mm256_load_si256(reinterpret_cast<__m256i const*>(block));
		auto w2 = _mm256_load_si256(reinterpret_cast<__m256i const*>(block + 32u));
		auto w3 = _mm256_load_si256(reinterpret_cast<__m256i const*>(block + 64u));
		auto w4 = _mm256_load_si256(reinterpret_cast<__m256i const*>(block + 96u));

		#ifdef __LITTLE_ENDIAN__
			auto litToBigMask = _mm256_setr_epi8(
				7, 6, 5, 4, 3, 2, 1, 0,
				15, 14, 13, 12, 11, 10, 9, 8,
				7, 6, 5, 4, 3, 2, 1, 0,
				15, 14, 13, 12, 11, 10, 9, 8
			);
			w1 = _mm256_shuffle_epi8(w1, litToBigMask);
			w2 = _mm256_shuffle_epi8(w2, litToBigMask);
			w3 = _mm256_shuffle_epi8(w3, litToBigMask);
			w4 = _mm256_shuffle_epi8(w4, litToBigMask);
		#endif

		__m256i w5, w6, w7, w8, w9, w10,
				w11, w12, w13, w14, w15,
				w16, w17, w18, w19, w20;

		SHA512SIMD_SCHEDULE_MESSAGE(w1, w2, w4, w5);
		SHA512SIMD_SCHEDULE_MESSAGE(w2, w3, w5, w6);
		SHA512SIMD_SCHEDULE_MESSAGE(w3, w4, w6, w7);
		SHA512SIMD_SCHEDULE_MESSAGE(w4, w5, w7, w8);
		SHA512SIMD_SCHEDULE_MESSAGE(w5, w6, w8, w9);
		SHA512SIMD_SCHEDULE_MESSAGE(w6, w7, w9, w10);
		SHA512SIMD_SCHEDULE_MESSAGE(w7, w8, w10, w11);
		SHA512SIMD_SCHEDULE_MESSAGE(w8, w9, w11, w12);
		SHA512SIMD_SCHEDULE_MESSAGE(w9, w10, w12, w13);
		SHA512SIMD_SCHEDULE_MESSAGE(w10, w11, w13, w14);
		SHA512SIMD_SCHEDULE_MESSAGE(w11, w12, w14, w15);
		SHA512SIMD_SCHEDULE_MESSAGE(w12, w13, w15, w16);
		SHA512SIMD_SCHEDULE_MESSAGE(w13, w14, w16, w17);
		SHA512SIMD_SCHEDULE_MESSAGE(w14, w15, w17, w18);
		SHA512SIMD_SCHEDULE_MESSAGE(w15, w16, w18, w19);
		SHA512SIMD_SCHEDULE_MESSAGE(w16, w17, w19, w20);

		SHA512SIMD_HASH_ROUND(w1, 0);
		SHA512SIMD_HASH_ROUND(w2, 4);
		SHA512SIMD_HASH_ROUND(w3, 8);
		SHA512SIMD_HASH_ROUND(w4, 12);
		SHA512SIMD_HASH_ROUND(w5, 16);
		SHA512SIMD_HASH_ROUND(w6, 20);
		SHA512SIMD_HASH_ROUND(w7, 24);
		SHA512SIMD_HASH_ROUND(w8, 28);
		SHA512SIMD_HASH_ROUND(w9, 32);
		SHA512SIMD_HASH_ROUND(w10, 36);
		SHA512SIMD_HASH_ROUND(w11, 40);
		SHA512SIMD_HASH_ROUND(w12, 44);
		SHA512SIMD_HASH_ROUND(w13, 48);
		SHA512SIMD_HASH_ROUND(w14, 52);
		SHA512SIMD_HASH_ROUND(w15, 56);
		SHA512SIMD_HASH_ROUND(w16, 60);
		SHA512SIMD_HASH_ROUND(w17, 64);
		SHA512SIMD_HASH_ROUND(w18, 68);
		SHA512SIMD_HASH_ROUND(w19, 72);
		SHA512SIMD_HASH_ROUND(w20, 76);

		_mm256_store_si256(
			reinterpret_cast<__m256i*>(statePtr),
			_mm256_add_epi64(
				state1,
				initState1
			)
		);
		_mm256_store_si256(
			reinterpret_cast<__m256i*>(statePtr + 4u),
			_mm256_add_epi64(
				state2,
				initState2
			)
		);
	};

	while (I.read(reinterpret_cast<char*>(buf.data()), buf.size())) {
		for (std::size_t i = 0z; i < buf.size(); i += 1024z)
			handleBlock(buf.data() + i);
	}

	return ret;
}