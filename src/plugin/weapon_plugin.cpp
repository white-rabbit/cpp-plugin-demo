#include "abi.h"
#include "abi_helper.h"
#include "components.h"
#include <iostream>

#include <cstring>

struct Rocket : EntityBase<Rocket>, Projectile<Rocket> {
        TrajectoryType trajectory;

        void init_projectile() {
            std::cout << "Rocket init overrides base initialization"
                      << std::endl;
            trajectory = TrajectoryType::RAY;
        }
};

struct Grenade : EntityBase<Grenade>, Projectile<Grenade> {
        TrajectoryType trajectory;

        void init_projectile() {
            std::cout << "Grenade init overrides base initialization"
                      << std::endl;
            trajectory = TrajectoryType::BALLISTIC;
        }
};

const TypeDesc weapon_type_desc[] = {
    make_type_desc<Rocket>("Rocket"),
    make_type_desc<Grenade>("Grenade"),
};

extern "C" const TypeDesc *get_type_desc() {
    return weapon_type_desc; // decay to pointer
}

extern "C" size_t get_type_count() {
    return sizeof(weapon_type_desc) / sizeof(TypeDesc);
}
