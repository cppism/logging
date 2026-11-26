#include <gtest/gtest.h>

import std;
import cppism.logging;

using cppism::logging::mdc::Mdc;
using cppism::logging::mdc::MdcEntry;
using cppism::logging::mdc::MdcIterator;

namespace {

TEST(
    MdcTests,
    PutAddsNode
) {
    const std::string key("key");
    const std::string value("value");

    Mdc mdc;
    ASSERT_EQ(mdc.begin(), mdc.end());

    mdc.put(key, value);
    ASSERT_EQ(++mdc.begin(), mdc.end());
    for (const MdcEntry &node : mdc) {
        ASSERT_EQ(node.key, key);
        ASSERT_EQ(node.value, value);
    }
}

TEST(
    MdcTests,
    PutsMultiple
) {
    const std::string key1("1st");
    const std::string value1("first");
    const std::string key2("2nd");
    const std::string value2("second");

    Mdc mdc;
    ASSERT_EQ(mdc.begin(), mdc.end());

    mdc.put({
        {key1, value1},
        {key2, value2},
    });

    MdcIterator iterator(mdc.begin());
    ASSERT_NE(iterator, mdc.end());
    ASSERT_EQ(iterator.current->entry->key, key1);
    ASSERT_EQ(iterator.current->entry->value, value1);

    ASSERT_NE(++iterator, mdc.end());
    ASSERT_EQ(iterator.current->entry->key, key2);
    ASSERT_EQ(iterator.current->entry->value, value2);

    ASSERT_EQ(++iterator, mdc.end());
}

}