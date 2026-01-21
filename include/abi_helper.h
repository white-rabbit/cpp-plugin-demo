#pragma once

#include "abi.h"

// Helper to build a TypeDesc for a given Derived type.
template <typename Derived>
constexpr TypeDesc make_type_desc(const char *name) {
    static constexpr FieldDesc flds[] = {
        field_hp<Derived>(),
        field_is_dead<Derived>(),
    };

    return TypeDesc{
        name,
        sizeof(Derived),
        alignof(Derived),
        flds,
        sizeof(flds) / sizeof(FieldDesc),
        &Derived::init,
        &Derived::think,
    };
}
