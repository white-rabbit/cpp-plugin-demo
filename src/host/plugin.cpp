#include "plugin.h"

#include <iostream>

PluginHandle::PluginHandle(const char *path) {
    // TODO: use normal logger
    std::cout << "Loading plugin " << path << std::endl;
    handle = dlopen(path, RTLD_NOW);
    plugin_path = path;

    if (handle == nullptr) {
        std::cerr << "Failed to load plugin: " << dlerror() << std::endl;
        std::abort();
    }

    using GetTypeDescFn = const TypeDesc *(*)();
    using GetTypeDescCountFn = size_t (*)();

    GetTypeDescFn get_type_desc =
        reinterpret_cast<GetTypeDescFn>(dlsym(handle, "get_type_desc"));
    GetTypeDescCountFn get_type_count =
        reinterpret_cast<GetTypeDescCountFn>(dlsym(handle, "get_type_count"));

    for (size_t i = 0; i < get_type_count(); ++i) {
        const TypeDesc *desc = &get_type_desc()[i];
        loaded_types[desc->name] = desc;
        std::cout << "Loaded type: " << desc->name << std::endl;
    }
}

PluginHandle::~PluginHandle() {
    if (handle != nullptr) {
        std::cout << "Unloading plugin " << plugin_path << std::endl;
        dlclose(handle);
    }
}

EntityWrapper PluginHandle::create_entity(const std::string &type_name) {
    auto it = loaded_types.find(type_name);
    if (it == loaded_types.end()) {
        std::cerr << "Type " << type_name << " not found in plugin "
                  << plugin_path << std::endl;
        std::abort();
    }

    const TypeDesc *desc = it->second;
    void *storage = arena.allocate(desc->size, desc->alignment);
    return EntityWrapper(desc, storage);
}

std::vector<std::string> PluginHandle::loaded_type_names() const {
    std::vector<std::string> names;
    for (const auto &pair : loaded_types) {
        names.push_back(pair.first);
    }
    return names;
}
