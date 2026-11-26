export module cppism.logging:writers.ConsoleWriter;
import :writers.Writer;

import std;

namespace cppism::logging::writers {

export class ConsoleWriter : public Writer {
    void write(
        LogLevel level,
        const Mdc &mdc,
        const std::string_view &message
    ) override;
};

}