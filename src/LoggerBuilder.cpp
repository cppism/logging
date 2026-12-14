module cppism.logging;

namespace cppism::logging {

LoggerBuilder::LoggerBuilder(
    Mdc mdc,
    std::shared_ptr<Sink> sink,
    const LogLevel logLevel
) :
    _mdc(std::move(mdc)),
    _sink(std::move(sink)),
    _logLevel(logLevel) {
}

LoggerBuilder::LoggerBuilder(std::shared_ptr<Sink> sink) :
    LoggerBuilder(Mdc(), std::move(sink), LogLevel::Trace) {
}

LoggerBuilder::LoggerBuilder(const Logger &proto) :
    LoggerBuilder(std::move(proto._mdc), std::move(proto._sink), proto._logLevel) {
}

Logger LoggerBuilder::build() const {
    return Logger(_mdc, _sink, _logLevel);
}

LoggerBuilder &LoggerBuilder::withLogLevel(LogLevel logLevel) {
    _logLevel = logLevel;
    return *this;
}

LoggerBuilder &LoggerBuilder::withSink(std::shared_ptr<Sink> sink) {
    _sink = std::move(sink);
    return *this;
}

LoggerBuilder &LoggerBuilder::withMdc(const std::function<void(Mdc &)> &block) {
    block(_mdc);
    return *this;
}

}