export module cppism.logging:sinks.Terminal;
import :sinks.Sink;

import std;

namespace cppism::logging::sinks {

export class Terminal : public Sink {
  public:
    explicit Terminal(std::shared_ptr<Format> format);

    void write(
        LogLevel level,
        const Mdc &mdc,
        const std::string_view &message
    ) const override;
};

}