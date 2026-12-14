module cppism.logging;

namespace cppism::logging::sinks {

Sink::Sink(std::shared_ptr<Format> format) :
    _format(std::move(format)) {
}

Sink::~Sink() = default;

Sink::Sink(const Sink &) = default;

Sink::Sink(Sink &&) noexcept = default;

Sink &Sink::operator=(const Sink &) = default;

Sink &Sink::operator=(Sink &&) noexcept = default;

void Sink::writeToStream(
    std::ostream &stream,
    const LogLevel level,
    const Mdc &mdc,
    const std::string_view &message
) const {
    _format->print(stream, level, getTimePoint(), mdc, message);
}

TimePoint Sink::getTimePoint() {
    return std::chrono::floor<std::chrono::milliseconds>(std::chrono::system_clock::now());
}

}