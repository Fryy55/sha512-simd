#pragma once

#include <sha512-simd/types/SHA512.hpp>
#include <sha512-simd/impl/macros.hpp>
#include <sha512-simd/impl/constants.hpp>

#include <filesystem>

#include <print>
namespace sha512simd {

constexpr SHA512 hash(std::span<std::uint8_t const> data) noexcept {
	auto* SHA512SIMD_RESTRICT dataPtr = data.data();
	auto size = data.size();

	SHA512 ret{};

	std::println("{}", ret.data);

	return ret;
}

SHA512 hash(std::filesystem::path const& file) noexcept;

} // namespace sha512simd