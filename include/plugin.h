#include "abi.h"
#include <cstdlib>
#include <dlfcn.h>

#include <unordered_map>
#include <vector>
#include <string>
#include <memory_resource>

struct EntityWrapper {
        const TypeDesc *type_desc;
        void *storage;

        EntityWrapper(const TypeDesc *desc, void *stor)
            : type_desc(desc), storage(stor) {
        }

        void init() {
            type_desc->init(storage);
        }

        void think(int delta_time) {
            type_desc->think(storage, delta_time);
        }
};

class PluginHandle {
    private:
        std::pmr::monotonic_buffer_resource arena;
        std::unordered_map<std::string, const TypeDesc *> loaded_types;
        std::string plugin_path;
        void *handle;

    public:
        PluginHandle(const char *path);
        ~PluginHandle();

        EntityWrapper create_entity(const std::string &type_name);
        std::vector<std::string> loaded_type_names() const;

    private:
        PluginHandle(const PluginHandle &) = delete;
        PluginHandle &operator=(const PluginHandle &) = delete;
        PluginHandle(PluginHandle &&) = delete;
        PluginHandle &operator=(PluginHandle &&) = delete;
};
