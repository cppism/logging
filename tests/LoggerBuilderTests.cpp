#include <gmock/gmock.h>
#include <gtest/gtest.h>

import std;
import cppism.logging;

using cppism::logging::Logger;
using cppism::logging::LoggerBuilder;
using cppism::logging::LogLevel;
using cppism::logging::formats::Text;
using cppism::logging::mdc::Mdc;
using cppism::logging::mdc::MdcIterator;
using cppism::logging::sinks::Terminal;

namespace {

TEST(
    LoggerBuilderTests,
    Clone
) {
    constexpr LogLevel logLevel(LogLevel::Warning);
    Logger proto(std::make_shared<Terminal>(std::make_shared<Text>()), logLevel);
    proto.mdc().put("key", "value");

    Logger copy(LoggerBuilder(proto).build());

    ASSERT_EQ(proto.logLevel(), logLevel);
    ASSERT_EQ(copy.logLevel(), proto.logLevel());

    MdcIterator protoMdcIterator(proto.mdc().begin());
    MdcIterator copyMdcIterator(copy.mdc().begin());
    ASSERT_NE(protoMdcIterator, proto.mdc().end());
    ASSERT_NE(copyMdcIterator, copy.mdc().end());
    ASSERT_EQ(protoMdcIterator.current->entry, copyMdcIterator.current->entry);
    ASSERT_EQ(++protoMdcIterator, proto.mdc().end());
    ASSERT_EQ(++copyMdcIterator, copy.mdc().end());
}

}