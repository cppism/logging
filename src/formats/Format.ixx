export module cppism.logging:formats.Format;
import :LogLevel;
import :TimePoint;
import :mdc.Mdc;

namespace cppism::logging {
using mdc::Mdc;

namespace formats {
export class Format {
  public:
    Format();

    Format(const Format &);

    Format(Format &&) noexcept;

    Format &operator=(const Format &);

    Format &operator=(Format &&) noexcept;

    virtual ~Format();

    virtual void print(
        std::ostream &stream,
        LogLevel level,
        const TimePoint &timePoint,
        const Mdc &mdc,
        const std::string_view &message
    ) = 0;
};
}
}