#pragma once

#include <cstddef>
#include <cstdint>

// Alias types
using Duration = uint64_t;
using Health = int32_t;

extern "C" {

struct FieldDesc {
        const char *name;
        std::size_t offset;
        std::size_t size;
        std::size_t alignment;
};
}

constexpr size_t InvalidOffset = static_cast<size_t>(-1);

template <typename T>
concept HasHealth = requires(T a) { a.hp; };

template <typename T> constexpr FieldDesc field_hp() {
    if constexpr (HasHealth<T>) {
        return {
            "hp",
            offsetof(T, hp),
            sizeof(decltype(T::hp)),
            alignof(decltype(T::hp)),
        };
    } else {
        return {
            "hp",
            InvalidOffset,
            0,
            0,
        };
    }
};

template <typename T>
concept HasMortalityFlag = requires(T a) { a.is_dead; };

template <typename T> constexpr FieldDesc field_is_dead() {
    if constexpr (HasMortalityFlag<T>) {
        return {
            "is_dead",
            offsetof(T, is_dead),
            sizeof(decltype(T::is_dead)),
            alignof(decltype(T::is_dead)),
        };
    } else {
        return {
            "is_dead",
            InvalidOffset,
            0,
            0,
        };
    }
};
