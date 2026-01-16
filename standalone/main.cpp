#include <sha512-simd/sha512-simd.hpp>

using namespace sha512simd;


int main() {
	std::array<std::uint8_t, 4z> a;
	sha512simd::hash(a);

	return 0;
}