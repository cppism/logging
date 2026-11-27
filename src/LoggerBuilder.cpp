module cppism.logging;

namespace cppism::logging {

LoggerBuilder::LoggerBuilder(
    Mdc mdc,
    std::shared_ptr<Writer> writer,
    const LogLevel logLevel
) :
    _mdc(std::move(mdc)),
    _writer(std::move(writer)),
    _logLevel(logLevel) {
}

LoggerBuilder::LoggerBuilder(std::shared_ptr<Writer> writer) :
    LoggerBuilder(Mdc(), std::move(writer), LogLevel::Trace) {
}

LoggerBuilder::LoggerBuilder(const Logger &proto) :
    LoggerBuilder(std::move(proto._mdc), std::move(proto._writer), proto._logLevel) {
}

Logger LoggerBuilder::build() const {
    return Logger(_mdc, _writer, _logLevel);
}

LoggerBuilder &LoggerBuilder::withMdc(const std::function<void(Mdc &)> &block) {
    block(_mdc);
    return *this;
}

LoggerBuilder &LoggerBuilder::withWriter(std::shared_ptr<Writer> writer) {
    _writer = std::move(writer);
    return *this;
}

LoggerBuilder &LoggerBuilder::withLogLevel(LogLevel logLevel) {
    _logLevel = logLevel;
    return *this;
}

}