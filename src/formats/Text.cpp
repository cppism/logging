module cppism.logging;

using cppism::logging::mdc::MdcEntry;

namespace cppism::logging::formats {

void Text::print(
    std::ostream &stream,
    const LogLevel level,
    const TimePoint &timePoint,
    const Mdc &mdc,
    const std::string_view &message
) {
    stream << std::format("{:%T} {:<}", timePoint, level) << " ";
    for (const MdcEntry &entry : mdc) {
        stream << entry.key;
        stream << '=';
        stream << entry.value;
        stream << ' ';
    }
    stream << message << std::endl;
}

}