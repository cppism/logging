module cppism.logging;

namespace cppism::logging::mdc {

MdcNode::MdcNode(
    std::shared_ptr<MdcNode> parent,
    std::string key,
    std::string value
) :
    parent(std::move(parent)),
    key(std::move(key)),
    value(std::move(value)) {
}

}