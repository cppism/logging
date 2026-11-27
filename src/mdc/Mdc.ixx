export module cppism.logging:mdc.Mdc;
import :mdc.MdcIterator;
import :mdc.MdcNode;

import std;

namespace cppism::logging::mdc {

export class Mdc {
    std::shared_ptr<MdcNode> _node;

  public:
    Mdc();

    [[nodiscard]]
    MdcIterator begin() const;

    [[nodiscard]]
    static std::default_sentinel_t end();

    void reset();

    void
    put(std::string key,
        std::string value);

    void put(std::initializer_list<std::pair<std::string, std::string>> entries);
};

}