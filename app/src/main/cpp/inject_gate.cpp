#include "inject_gate.h"
#include <unistd.h>

namespace werse::inject {

GateResult validate_target(pid_t pid, const std::string& module_path) {
    if (pid <= 0) {
        return {false, "invalid pid"};
    }
    if (module_path.empty() || ::access(module_path.c_str(), R_OK) != 0) {
        return {false, "module path unreadable"};
    }
    // Pre-flight validation only; target attachment and hook deployment stay gated.
    return {true, "preflight valid"};
}

} // namespace werse::inject
