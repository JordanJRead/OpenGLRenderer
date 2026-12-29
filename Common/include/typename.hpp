#ifndef TYPE_NAME_HPP
#define TYPE_NAME_HPP

#include <source_location>
#include <string_view>

namespace TypeName {
    template <typename T>
    consteval std::string_view getTypeName() {
        // Capture the signature of this exact template function instantiation
        const auto&      loc  = std::source_location::current();
        std::string_view name = loc.function_name();

        // Parse out the type T from the compiler-specific signature string
#if defined(__clang__)
        // Clang format: "auto getTypeName() [T = YourType]"
        size_t prefix = name.find("T = ") + 4;
        size_t suffix = name.rfind("]");
        return name.substr(prefix, suffix - prefix);
#elif defined(__GNUC__)
        // GCC format: "consteval auto getTypeName() [with T = YourType]"
        size_t prefix = name.find("with T = ") + 9;
        size_t suffix = name.rfind("]");
        return name.substr(prefix, suffix - prefix);
#elif defined(_MSC_VER)
        // MSVC format: "auto __cdecl getTypeName<YourType>(void)"
        size_t prefix = name.find("getTypeName<") + 12;
        size_t suffix = name.rfind(">");
        name = name.substr(prefix, suffix - prefix); // [optionalPrefix ]MyClass

        if (name.starts_with("class ") || name.starts_with("struct ")
            || name.starts_with("enum ") || name.starts_with("union ")) {
            size_t start = name.find(" ") + 1;
            return name.substr(start, name.size() - start);
        }

        return name;

#else
#error Unsupported compiler!
#endif
    }
} // namespace TypeName

#endif