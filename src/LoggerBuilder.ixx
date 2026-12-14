export module cppism.logging:LoggerBuilder;
import :Logger;

import std;

namespace cppism::logging {

export class LoggerBuilder {
    Mdc _mdc;
    std::shared_ptr<Sink> _sink;
    std::shared_ptr<Format> _format;
    LogLevel _logLevel;

    LoggerBuilder(
        Mdc mdc,
        std::shared_ptr<Sink> sink,
        LogLevel logLevel
    );

  public:
    explicit LoggerBuilder(std::shared_ptr<Sink> sink);

    explicit LoggerBuilder(const Logger &proto);

    [[nodiscard]]
    Logger build() const;

    LoggerBuilder &withLogLevel(LogLevel logLevel);

    LoggerBuilder &withSink(std::shared_ptr<Sink> sink);

    LoggerBuilder &withMdc(const std::function<void(Mdc &)> &block);
};

}