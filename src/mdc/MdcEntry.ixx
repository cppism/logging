export module cppism.logging:mdc.MdcEntry;

import std;

namespace cppism::logging::mdc {

export struct MdcEntry {
    std::string key;
    std::string value;

    MdcEntry(
        std::string key,
        std::string value
    );
};

}