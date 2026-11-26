module cppism.logging;

using cppism::logging::mdc::MdcEntry;

namespace cppism::logging::writers {

void ConsoleWriter::write(
    LogLevel level,
    const Mdc &mdc,
    const std::string_view &message
) {
    std::ostream &stream(level == LogLevel::Error ? std::cerr : std::cout);
    stream << std::format("{:%T} {:<}", getTimePoint(), level) << " ";
    for (const MdcEntry &entry : mdc) {
        stream << entry.key;
        stream << '=';
        stream << entry.value;
        stream << ' ';
    }
    stream << message << std::endl;
}

}