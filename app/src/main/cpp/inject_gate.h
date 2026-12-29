#pragma once
#include <string>
#include <unistd.h>

namespace werse::inject {

struct GateResult {
    bool ok;
    std::string detail;
};

GateResult validate_target(pid_t pid, const std::string& module_path);

} // namespace werse::inject
