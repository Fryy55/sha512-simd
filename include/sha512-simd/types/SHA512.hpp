#pragma once

#include <sha512-simd/impl/constants.hpp>
#include <sha512-simd/impl/simd.hpp>

#include <cstring> // IWYU pragma: keep
#include <array>
#include <cstdint>
#include <span>


namespace sha512simd {

struct alignas(64) SHA512 final {
	constexpr SHA512() noexcept {
		#ifdef __AVX512F__d
			_mm512_store_si512(data.data(), _mm512_load_si512(constants::H.data()));
		#elifdef __AVX__d
			// YMM (32 bytes)
			for (std::uint8_t i = 0u; i < 8u; i += 4u) {
				_mm256_store_si256(
					reinterpret_cast<__m256i*>(data.data() + i),
					_mm256_load_si256(
						reinterpret_cast<__m256i const*>(constants::H.data() + i)
					)
				);
			}
		#elifdef __SSE__d
			// XMM (16 bytes)
			for (std::uint8_t i = 0u; i < 8u; i += 2u) {
				_mm_store_si128(
					reinterpret_cast<__m128i*>(data.data() + i),
					_mm_load_si128(
						reinterpret_cast<__m128i const*>(constants::H.data() + i)
					)
				);
			}
		#elifdef __ARM_NEON
			// 16 bytes
			for (std::uint8_t i = 0u; i < 8u; i += 2u) {
				vst1q_u64(
					data.data() + i,
					vld1q_u64(constants::H.data() + i)
				);
			}

		#else
			std::memcpy(data.data(), constants::H.data(), 64u);
		#endif
	}

	[[nodiscard]] constexpr std::span<std::uint8_t const> asBytes() const noexcept {
		return { reinterpret_cast<std::uint8_t const*>(data.data()), 64z };
	}

	// Fields
	std::array<std::uint64_t, 8z> data;
};

} // namespace sha512simd