export module cppism.logging:mdc.MdcIterator;
import :mdc.MdcNode;

import std;

namespace cppism::logging::mdc {

export struct MdcIterator {
    struct Position {
        std::shared_ptr<MdcEntry> entry;
        std::shared_ptr<Position> next;

        Position(
            std::shared_ptr<MdcEntry> entry,
            std::shared_ptr<Position> next
        );
    };

    using difference_type = std::ptrdiff_t;
    using value_type = MdcEntry;

    std::shared_ptr<Position> current;

    explicit MdcIterator(std::shared_ptr<MdcNode> node);

    [[nodiscard]]
    const MdcEntry &operator*() const;

    MdcIterator &operator++();

    void operator++(int);

    [[nodiscard]]
    bool operator==(std::default_sentinel_t) const;

    [[nodiscard]]
    bool operator!=(std::default_sentinel_t) const;

  private:
    static std::shared_ptr<Position> reverse(std::shared_ptr<MdcNode> node);
};

}