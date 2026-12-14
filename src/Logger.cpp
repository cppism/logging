module cppism.logging;

namespace cppism::logging {

Logger::Logger(
    Mdc mdc,
    std::shared_ptr<Sink> sink,
    const LogLevel logLevel
) :
    _mdc(std::move(mdc)),
    _sink(std::move(sink)),
    _logLevel(logLevel) {
}

Logger::Logger(
    std::shared_ptr<Sink> sink,
    const LogLevel logLevel
) :
    Logger(Mdc(), std::move(sink), logLevel) {
}

LogLevel Logger::logLevel() const {
    return _logLevel;
}

Mdc &Logger::mdc() {
    return _mdc;
}

const Mdc &Logger::mdc() const {
    return _mdc;
}

void Logger::log(
    const LogLevel level,
    const std::string_view &message
) const {
    if (level >= _logLevel)
        write(level, message);
}

void Logger::trace(const std::string_view &message) const {
    log(LogLevel::Trace, message);
}

void Logger::debug(const std::string_view &message) const {
    log(LogLevel::Trace, message);
}

void Logger::info(const std::string_view &message) const {
    log(LogLevel::Info, message);
}

void Logger::warn(const std::string_view &message) const {
    log(LogLevel::Warning, message);
}

void Logger::error(const std::string_view &message) const {
    log(LogLevel::Error, message);
}

void Logger::write(
    const LogLevel level,
    const std::string_view &message
) const {
    _sink->write(level, _mdc, message);
}

}