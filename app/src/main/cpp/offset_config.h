#pragma once
#include <cstdint>
#include <optional>

namespace werse::config {

struct BuildOffsets {
    std::optional<uintptr_t> view_matrix_rva;
    std::optional<uintptr_t> entity_list_rva;
    std::optional<uintptr_t> head_bone_index;
};

inline bool is_ready(const BuildOffsets& cfg) {
    return cfg.view_matrix_rva.has_value() &&
           cfg.entity_list_rva.has_value() &&
           cfg.head_bone_index.has_value();
}

} // namespace werse::config
