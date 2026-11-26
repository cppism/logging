export module cppism.logging:mdc.MdcIterator;
import :mdc.MdcNode;

import std;

namespace cppism::logging::mdc {

struct MdcIterator {
    std::shared_ptr<MdcNode> current;

    explicit MdcIterator(std::shared_ptr<MdcNode> node);

    [[nodiscard]]
    const MdcNode &operator*() const;

    MdcIterator &operator++();

    [[nodiscard]]
    bool operator==(std::default_sentinel_t) const;

    [[nodiscard]]
    bool operator!=(std::default_sentinel_t) const;
};

}