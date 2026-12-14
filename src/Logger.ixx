export module cppism.logging:Logger;
import :mdc.Mdc;
import :sinks.Sink;

import std;

using cppism::logging::mdc::Mdc;
using cppism::logging::sinks::Sink;

namespace cppism::logging {

export class Logger {
    friend class LoggerBuilder;

    Mdc _mdc;
    std::shared_ptr<Sink> _sink;
    LogLevel _logLevel;

    Logger(
        Mdc mdc,
        std::shared_ptr<Sink> sink,
        LogLevel logLevel
    );

  public:
    explicit Logger(
        std::shared_ptr<Sink> sink,
        LogLevel logLevel = LogLevel::Trace
    );

    template <std::derived_from<Sink> TSink, std::derived_from<Format> TFormat>
    static constexpr Logger of(LogLevel level = LogLevel::Trace) {
        return Logger(std::make_shared<TSink>(std::make_shared<TFormat>()), level);
    }

    [[nodiscard]]
    LogLevel logLevel() const;

    [[nodiscard]]
    Mdc &mdc();

    [[nodiscard]]
    const Mdc &mdc() const;

    void
    log(LogLevel level,
        const std::string_view &message) const;

    template <typename... TArgs>
    void
    log(const LogLevel level,
        const std::format_string<TArgs...> &message,
        TArgs &&...args) const {
        if (level >= _logLevel)
            write(level, std::format(message, std::forward<TArgs>(args)...));
    }

    void debug(std::string_view const &message) const;

    template <typename... TArgs>
    void debug(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) const {
        log(LogLevel::Debug, message, std::forward<TArgs>(args)...);
    }

    void trace(std::string_view const &message) const;

    template <typename... TArgs>
    void trace(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) const {
        log(LogLevel::Trace, message, std::forward<TArgs>(args)...);
    }

    void info(std::string_view const &message) const;

    template <typename... TArgs>
    void info(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) const {
        log(LogLevel::Info, message, std::forward<TArgs>(args)...);
    }

    void warn(std::string_view const &message) const;

    template <typename... TArgs>
    void warn(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) const {
        log(LogLevel::Warning, message, std::forward<TArgs>(args)...);
    }

    void error(std::string_view const &message) const;

    template <typename... TArgs>
    void error(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) const {
        log(LogLevel::Error, message, std::forward<TArgs>(args)...);
    }

  private:
    void write(
        LogLevel level,
        const std::string_view &message
    ) const;
};

}