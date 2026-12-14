export module cppism.logging:sinks.Sink;
import :formats.Format;

import std;

using cppism::logging::formats::Format;

namespace cppism::logging::sinks {

export class Sink {
    std::shared_ptr<Format> _format;

  public:
    explicit Sink(std::shared_ptr<Format> format);

    Sink(const Sink &);

    Sink(Sink &&) noexcept;

    Sink &operator=(const Sink &);

    Sink &operator=(Sink &&) noexcept;

    virtual ~Sink();

    virtual void write(
        LogLevel level,
        const Mdc &mdc,
        const std::string_view &message
    ) const = 0;

  protected:
    void writeToStream(
        std::ostream &stream,
        LogLevel level,
        const Mdc &mdc,
        const std::string_view &message
    ) const;

  private:
    static TimePoint getTimePoint();
};

}