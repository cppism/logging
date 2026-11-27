export module cppism.logging:LoggerBuilder;
import :Logger;

import std;

namespace cppism::logging {

export class LoggerBuilder {
    Mdc _mdc;
    std::shared_ptr<Writer> _writer;
    LogLevel _logLevel;

    LoggerBuilder(
        Mdc mdc,
        std::shared_ptr<Writer> writer,
        LogLevel logLevel
    );

  public:
    explicit LoggerBuilder(std::shared_ptr<Writer> writer);

    explicit LoggerBuilder(const Logger &proto);

    [[nodiscard]]
    Logger build() const;

    LoggerBuilder &withMdc(const std::function<void(Mdc &)> &block);

    LoggerBuilder &withWriter(std::shared_ptr<Writer> writer);

    LoggerBuilder &withLogLevel(LogLevel logLevel);
};

}