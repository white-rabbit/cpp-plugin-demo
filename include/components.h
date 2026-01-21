#pragma once

#include "fields.h"

#include <cstddef>
#include <type_traits>
#include <iostream>

// TODO: enforce noexcept

// Memento Mori
template <typename Derived> struct Mortal {
        // TODO: it is a problem that the init/think methods
        // have their own names in the base clases, not sure this flaw
        // can be normally resolved
        void init_mortal() {
            Derived &obj = static_cast<Derived &>(*this);
            obj.hp = 100;
            // TODO: this should be probably a state bitmask with mutliple flags
            obj.is_dead = false;
        }

        void think_mortal(Duration) {
            Derived &obj = static_cast<Derived &>(*this);
            if (obj.hp <= 0) {
                obj.is_dead = true;
            }
        }
};

template <typename Derived>
concept IsMortal = std::is_base_of_v<Mortal<Derived>, Derived>;

// Projectile
enum class TrajectoryType { BALLISTIC, RAY };

template <typename Derived> struct Projectile {
        void init_projectile() {
            std::cout << "Base init projectile" << std::endl;
        }

        void think_projectile(Duration) {
            Derived &obj = static_cast<Derived &>(*this);

            // move further
            if (obj.trajectory == TrajectoryType::BALLISTIC) {
                std::cout << "Base ballistic thinking" << std::endl;
            } else if (obj.trajectory == TrajectoryType::RAY) {
                std::cout << "Base ray thinking" << std::endl;
            }
        }
};

template <typename Derived>
concept IsProjectile = std::is_base_of_v<Projectile<Derived>, Derived>;

// Components aware EntityBase
template <typename Derived> struct EntityBase {
        static void init(void *object) {
            Derived *obj = static_cast<Derived *>(object);

            //TODO: the problem is that only the library known
            // components are called here. To introduce a new component
            // in a custom plugin it'll be needed to override this method,
            // call the base and add the missing base class calls.
            // need to think on something better (probably C++26 reflection based solution)
            if constexpr (IsMortal<Derived>) {
                obj->init_mortal();
            }

            if constexpr (IsProjectile<Derived>) {
                obj->init_projectile();
            }

        }

        static void think(void *object, Duration dt) {
            Derived *obj = static_cast<Derived *>(object);

            if constexpr (IsMortal<Derived>) {
                obj->think_mortal(dt);
            }

            if constexpr (IsProjectile<Derived>) {
                obj->think_projectile(dt);
            }

        }
};
