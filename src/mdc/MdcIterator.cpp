module cppism.logging;

namespace cppism::logging::mdc {

MdcIterator::Position::Position(
    std::shared_ptr<MdcEntry> entry,
    std::shared_ptr<Position> next
) :
    entry(std::move(entry)),
    next(std::move(next)) {
}

MdcIterator::MdcIterator(std::shared_ptr<MdcNode> node) :
    current(nullptr) {
    for (; node != nullptr; node = node->parent)
        current = std::make_shared<Position>(node, std::move(current));
}

const MdcEntry &MdcIterator::operator*() const {
    return *current->entry;
}

MdcIterator &MdcIterator::operator++() {
    current = current->next;
    return *this;
}

void MdcIterator::operator++(int) {
    current = current->next;
}

bool MdcIterator::operator==(std::default_sentinel_t) const {
    return current == nullptr;
}

bool MdcIterator::operator!=(std::default_sentinel_t) const {
    return current != nullptr;
}

}