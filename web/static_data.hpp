#pragma once
#include <cstdint>
#include <cstring>

extern uint8_t *g_mem;

// Addresses here belong to the translated program, never to the host.
namespace initial {
struct Word { uint32_t offset, value; };
struct Address { uint32_t offset, target; };
struct Text { uint32_t offset; const char *value; };
struct Wide { uint32_t offset; const char16_t *value; };
struct Directory { uint32_t offset, flags, timestamp; uint16_t major, minor, names, ids; };
struct Entry { uint32_t offset, id, child; };
struct Resource { uint32_t offset, rva, size, codepage, reserved; };
static_assert(sizeof(Directory)==20 && sizeof(Entry)==12 && sizeof(Resource)==20);
template<class T, unsigned N>
void install(uint8_t *dst, const T (&rows)[N]) {
    for (auto &r : rows)
        std::memcpy(dst + r.offset, reinterpret_cast<const uint8_t *>(&r) + 4, sizeof(T)-4);
}
template<unsigned N>
void install(uint8_t *dst, const Text (&rows)[N]) {
    for (auto &r : rows)
        std::memcpy(dst + r.offset, r.value, std::strlen(r.value));
}
template<unsigned N>
void install(uint8_t *dst, const Wide (&rows)[N]) {
    for (auto &r : rows) {
        unsigned n = 0;
        while (r.value[n]) ++n;
        std::memcpy(dst + r.offset, r.value, n*2);
    }
}
}
