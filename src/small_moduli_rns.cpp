// small_moduli_rns.cpp
// Pure 0-FP, 0-divq, 0-malloc Small-Moduli Residue Number System (RNS) C++17 library.
// Uses small coprime moduli {3, 5, 7, 11} (dynamic range M = 1155) for carry-free
// parallel fixed-point arithmetic and DSP experiments. Zero division instructions.

#include <cstdint>

namespace {

static inline uint32_t mod3_u32(uint32_t x) noexcept {
    x = (x & 0xFFFFU) + (x >> 16);
    x = (x & 0xFFU) + (x >> 8);
    x = (x & 0xFU) + (x >> 4);
    x = (x & 0x3U) + (x >> 2);
    x = (x & 0x3U) + (x >> 2);
    return (x >= 3U) ? (x - 3U) : x;
}

static inline uint32_t mod5_u32(uint32_t x) noexcept {
    uint32_t q = static_cast<uint32_t>((static_cast<uint64_t>(x) * 3435973837ULL) >> 34);
    uint32_t r = x - q * 5U;
    return (r >= 5U) ? (r - 5U) : r;
}

static inline uint32_t mod7_u32(uint32_t x) noexcept {
    uint32_t q = static_cast<uint32_t>((static_cast<uint64_t>(x) * 2454267027ULL) >> 34);
    uint32_t r = x - q * 7U;
    return (r >= 7U) ? (r - 7U) : r;
}

static inline uint32_t mod11_u32(uint32_t x) noexcept {
    uint32_t q = static_cast<uint32_t>((static_cast<uint64_t>(x) * 3123612579ULL) >> 35);
    uint32_t r = x - q * 11U;
    return (r >= 11U) ? (r - 11U) : r;
}

static inline uint32_t mod1155_u32(uint32_t x) noexcept {
    uint32_t q = static_cast<uint32_t>((static_cast<uint64_t>(x) * 951958120ULL) >> 40);
    uint32_t r = x - q * 1155U;
    return (r >= 1155U) ? (r - 1155U) : r;
}

} // namespace

extern "C" {

struct Rns4 {
    uint32_t r3;
    uint32_t r5;
    uint32_t r7;
    uint32_t r11;
};

Rns4 rns4_encode(uint32_t x) noexcept {
    return { mod3_u32(x), mod5_u32(x), mod7_u32(x), mod11_u32(x) };
}

Rns4 rns4_add(Rns4 a, Rns4 b) noexcept {
    return {
        mod3_u32(a.r3 + b.r3),
        mod5_u32(a.r5 + b.r5),
        mod7_u32(a.r7 + b.r7),
        mod11_u32(a.r11 + b.r11),
    };
}

Rns4 rns4_mul(Rns4 a, Rns4 b) noexcept {
    return {
        mod3_u32(a.r3 * b.r3),
        mod5_u32(a.r5 * b.r5),
        mod7_u32(a.r7 * b.r7),
        mod11_u32(a.r11 * b.r11),
    };
}

uint32_t rns4_decode(Rns4 a) noexcept {
    uint32_t acc = a.r3 * 385U + a.r5 * 231U + a.r7 * 330U + a.r11 * 210U;
    return mod1155_u32(acc);
}

} // extern "C"
