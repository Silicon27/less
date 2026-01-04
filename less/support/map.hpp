//
// Created by David Yang on 2025-12-28.
//

#ifndef MAP_HPP
#define MAP_HPP

#include <cstddef>

#include <support/string.hpp>

namespace less {

    consteval std::size_t hash_combine(const std::size_t seed, const std::size_t value) noexcept {
        // 64-bit variant of boost::hash_combine
        return seed ^ (value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
    }

    template <typename T>
    struct Hash {
        static std::size_t hash(const T& value) noexcept = delete;
    };

    template <>
    struct Hash<int> {
        static consteval std::size_t hash(const int value) noexcept {
            std::size_t x = static_cast<std::size_t>(value);

            x ^= x >> 33;
            x *= 0xff51afd7ed558ccdULL;
            x ^= x >> 33;
            x *= 0xc4ceb9fe1a85ec53ULL;
            x ^= x >> 33;

            return hash_combine(0xdeadbeefcafebabeULL, x);
        }
    };

    template <>
    struct Hash<float> {
        static consteval std::size_t hash(const float value) noexcept {
            // Preserve IEEE-754 bit pattern
            const std::uint32_t bits = std::bit_cast<std::uint32_t>(value);

            std::size_t x = bits;
            x ^= x >> 16;
            x *= 0x7feb352dU;
            x ^= x >> 15;
            x *= 0x846ca68bU;
            x ^= x >> 16;

            return hash_combine(0x123456789abcdef0ULL, x);
        }
    };

    template <>
    struct Hash<char*> {
        static consteval std::size_t hash(const char* value) noexcept {
            return hash_combine(0xdeadbeefcafebabeULL, reinterpret_cast<std::size_t>(value));
        }
    };

    template <template <char...> class Str, char... Cs>
    requires (std::is_same_v<Str<Cs...>, string<Cs...>>)
    struct Hash<Str<Cs...>> {
        static consteval std::size_t hash(const Str<Cs...>&) noexcept {
            std::size_t seed = 0xcbf29ce484222325ULL; // FNV offset basis

            ((seed = hash_combine(seed, static_cast<unsigned char>(Cs))), ...);

            return seed;
        }
    };



    template <typename K, typename V>
    struct Entry {
        K key;
        V value;
    };
}

#endif //MAP_HPP
