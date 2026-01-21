#pragma once

#include "fields.h"
#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

// TODO: add error handling

using InitFn = void (*)(void *);
using ThinkFn = void (*)(void *, Duration);

struct TypeDesc {
        const char *name;
        std::size_t size;
        std::size_t alignment;

        // TODO: generated but not tested yet
        FieldDesc const *fields;
        size_t field_count;

        InitFn init;
        ThinkFn think;
};

// Every plugin MUST export this
const TypeDesc *get_type_desc();
size_t get_type_count();

#ifdef __cplusplus
}
#endif
