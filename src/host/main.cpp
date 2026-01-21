#include "plugin.h"

#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <cassert>
#include <algorithm>

void create_all_entities(PluginHandle &plugin,
                         std::vector<EntityWrapper> &entities) {
    auto plugin_types = plugin.loaded_type_names();
    std::transform(plugin_types.begin(), plugin_types.end(),
                   std::back_inserter(entities),
                   [&](const std::string &type_name) {
                       auto entity = plugin.create_entity(type_name);
                       entity.init();
                       return entity;
                   });
}

int main() {
    auto enemy_plugin = PluginHandle("./build/enemy_plugin.so");
    auto weapon_plugin = PluginHandle("./build/weapon_plugin.so");

    auto enemy_types = enemy_plugin.loaded_type_names();
    auto weapon_types = weapon_plugin.loaded_type_names();

    std::vector<EntityWrapper> entities;

    create_all_entities(enemy_plugin, entities);
    create_all_entities(weapon_plugin, entities);

    for (auto &entity : entities) {
        entity.think(1);
    }

    return 0;
}
