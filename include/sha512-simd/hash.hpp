#pragma once

#include <sha512-simd/types/SHA512.hpp>

#include <filesystem>


namespace sha512simd {

SHA512 hash(std::filesystem::path const& file) noexcept;

} // namespace sha512simd