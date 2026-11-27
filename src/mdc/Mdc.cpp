module cppism.logging;

namespace cppism::logging::mdc {

Mdc::Mdc() :
    _node(nullptr) {
}

MdcIterator Mdc::begin() const {
    return MdcIterator(_node);
}

std::default_sentinel_t Mdc::end() {
    return std::default_sentinel;
}

void Mdc::reset() {
    _node.reset();
}

void Mdc::put(
    std::string key,
    std::string value
) {
    _node = std::make_shared<MdcNode>(std::move(_node), std::move(key), std::move(value));
}

void Mdc::put(const std::initializer_list<std::pair<std::string, std::string>> entries) {
    for (auto const &[key, value] : entries)
        put(key, value);
}

}