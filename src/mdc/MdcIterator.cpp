module cppism.logging;

namespace cppism::logging::mdc {

MdcIterator::MdcIterator(std::shared_ptr<MdcNode> node) :
    current(std::move(node)) {
}

const MdcNode &MdcIterator::operator*() const {
    return *current;
}

MdcIterator &MdcIterator::operator++() {
    current = current->parent;
    return *this;
}

bool MdcIterator::operator==(std::default_sentinel_t) const {
    return current == nullptr;
}

bool MdcIterator::operator!=(std::default_sentinel_t) const {
    return current != nullptr;
}

}