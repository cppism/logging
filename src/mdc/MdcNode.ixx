export module cppism.logging:mdc.MdcNode;
import :mdc.MdcEntry;

import std;

namespace cppism::logging::mdc {

struct MdcNode : public MdcEntry {
    std::shared_ptr<MdcNode> parent;

    MdcNode(
        std::shared_ptr<MdcNode> parent,
        std::string key,
        std::string value
    );
};

}