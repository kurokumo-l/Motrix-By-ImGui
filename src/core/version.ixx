export module motrix.core:version;

import std;

namespace motrix::core {

export [[nodiscard]] std::string_view AppVersion() noexcept;

}  // namespace motrix::core
