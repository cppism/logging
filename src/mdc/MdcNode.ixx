export module cppism.logging:mdc.MdcNode;

import std;

namespace cppism::logging::mdc {

export struct MdcNode {
    std::shared_ptr<MdcNode> parent;
    std::string key;
    std::string value;

    MdcNode(
        std::shared_ptr<MdcNode> parent,
        std::string key,
        std::string value
    );
};

}