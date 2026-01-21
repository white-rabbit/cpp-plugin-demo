#include "abi.h"
#include "abi_helper.h"
#include "components.h"
#include <iostream>

#include <cstring>

// NOTE: Here we use CRTP (Curiously Recurring Template Pattern) for
// polymorphic behavior, relying on Empty Base Optimization (EBO).
// This works only if the base types are empty (no data-members) and do not
// have virtual functions.
// Thus, even though behavior is kinda polymorphic, the struct still has
// standard layout, so it is (in practice) safe to pass such objects across the
// DLL/shared library boundary. This enables ABI stability and zero-overhead
// polymorphism, while preserving standard layout for POD-like interaction (as
// no virtual methods are used).
struct Zombie : EntityBase<Zombie>, Mortal<Zombie> {
        Health hp;
        bool is_dead;

        void think_mortal(Duration dt) {
            std::cout << "Zombie is thinking about death..." << std::endl;

            // call base implementation
            Mortal<Zombie>::think_mortal(dt);

            if (is_dead) {
                std::cout << "Not thinking anymore..." << std::endl;
            } else {
                std::cout << "Zombie is still alive!" << std::endl;
            }
        }
};

const TypeDesc enemy_type_desc = make_type_desc<Zombie>("Zombie");

extern "C" const TypeDesc *get_type_desc() {
    return &enemy_type_desc;
}

extern "C" size_t get_type_count() {
    return 1;
}
