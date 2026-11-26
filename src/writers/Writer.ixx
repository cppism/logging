export module cppism.logging:writers.Writer;
import :LogLevel;
import :mdc.Mdc;

import std;

using cppism::logging::mdc::Mdc;

namespace cppism::logging::writers {

export class Writer {
  public:
    virtual ~Writer();

    virtual void write(
        LogLevel level,
        const Mdc &mdc,
        const std::string_view &message
    ) = 0;

  protected:
    static std::chrono::sys_time<std::chrono::milliseconds> getTimePoint();
};

}