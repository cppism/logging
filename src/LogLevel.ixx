export module cppism.logging:LogLevel;

import std;

namespace cppism::logging {
export enum class LogLevel : std::uint8_t {
    Trace,
    Debug,
    Info,
    Warning,
    Error,
};
}

template <>
struct std::formatter<cppism::logging::LogLevel> {
    using value_type = cppism::logging::LogLevel;

    enum class Padding : std::uint8_t { None, Left, Right };

    Padding padding;

    constexpr formatter() :
        padding(Padding::None) {
    }

    [[nodiscard]]
    constexpr auto parse(const std::format_parse_context &ctx) {
        for (auto i(ctx.begin()); i != ctx.end(); ++i) {
            switch (*i) {
                case '<':
                    padding = Padding::Left;
                    break;
                case '>':
                    padding = Padding::Right;
                    break;
                default:
                    return i;
            }
        }
        return ctx.end();
    }

    [[nodiscard]]
    auto format(
        const value_type &value,
        auto &ctx
    ) const {
        return std::format_to(ctx.out(), getFormat(padding), getString(value));
    }

  private:
    static std::format_string<std::string_view> getFormat(const Padding padding) {
        switch (padding) {
            case Padding::None:
                return "{}";
            case Padding::Left:
                return "{:<5}";
            case Padding::Right:
                return "{:>5}";
        }
        return "";
    }

    static constexpr std::string_view getString(const value_type level) {
        switch (level) {
            case value_type::Trace:
                return "TRACE";
            case value_type::Debug:
                return "DEBUG";
            case value_type::Info:
                return "INFO";
            case value_type::Warning:
                return "WARN";
            case value_type::Error:
                return "ERROR";
        }
        return "";
    }
};