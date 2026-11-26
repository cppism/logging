module cppism.logging;

namespace cppism::logging::mdc {

MdcEntry::MdcEntry(
    std::string key,
    std::string value
) :
    key(std::move(key)),
    value(std::move(value)) {
}

}