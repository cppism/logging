module cppism.logging;

namespace cppism::logging::mdc {

MdcNode::MdcNode(
    std::shared_ptr<MdcNode> parent,
    std::string key,
    std::string value
) :
    MdcEntry(std::move(key), std::move(value)),
    parent(std::move(parent)) {
}

}