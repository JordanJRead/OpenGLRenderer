#ifndef DEBUG_DEFINES_HPP
#define DEBUG_DEFINES_HPP

#include <string_view>

namespace DebugDefines {
#ifdef _DEBUG
    inline constexpr bool msvcDebug = true;
#else
    inline constexpr bool msvcDebug = false;
#endif

    inline constexpr std::string_view msvcConfigName = msvcDebug ? "Debug" : "Release";
} // namespace DebugDefines

#endif