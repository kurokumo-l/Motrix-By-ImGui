module motrix.core;

import std;

#ifndef MOTRIX_VERSION_STRING
#define MOTRIX_VERSION_STRING "0.0.0"
#endif

namespace motrix::core {

std::string_view AppVersion() noexcept {
    return MOTRIX_VERSION_STRING;
}

}  // namespace motrix::core
