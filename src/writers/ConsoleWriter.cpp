module cppism.logging;

namespace cppism::logging::writers {

void ConsoleWriter::write(
    LogLevel level,
    const Mdc &mdc,
    const std::string_view &message
) {
    std::ostream &stream(level == LogLevel::Error ? std::cerr : std::cout);
    stream << std::format("{:%T} {:<}", getTimePoint(), level) << " ";
    for (const auto &node : mdc) {
        stream << node.key;
        stream << '=';
        stream << node.value;
        stream << ' ';
    }
    stream << message << std::endl;
}

}