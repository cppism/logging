module cppism.logging;

namespace cppism::logging::formats {

Format::Format() = default;

Format::Format(const Format &) = default;

Format::Format(Format &&) noexcept = default;

Format &Format::operator=(const Format &) = default;

Format &Format::operator=(Format &&) noexcept = default;

Format::~Format() = default;

}