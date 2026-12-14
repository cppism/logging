export module cppism.logging:formats.Text;
import :formats.Format;

import std;

namespace cppism::logging::formats {

export class Text : public Format {
  public:
    void print(
        std::ostream &stream,
        LogLevel level,
        const TimePoint &timePoint,
        const Mdc &mdc,
        const std::string_view &message
    ) override;
};

}