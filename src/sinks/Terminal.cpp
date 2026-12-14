module cppism.logging;

namespace cppism::logging::sinks {

Terminal::Terminal(std::shared_ptr<Format> format) :
    Sink(std::move(format)) {
}

void Terminal::write(
    const LogLevel level,
    const Mdc &mdc,
    const std::string_view &message
) const {
    std::ostream &stream(level == LogLevel::Error ? std::cerr : std::cout);
    writeToStream(stream, level, mdc, message);
}

}