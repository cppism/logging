#include <gmock/gmock.h>
#include <gtest/gtest.h>

import std;
import cppism.logging;

using cppism::logging::Logger;
using cppism::logging::LogLevel;
using cppism::logging::mdc::Mdc;
using cppism::logging::mdc::MdcNode;
using cppism::logging::writers::Writer;

namespace {

class WriterMock : public Writer {
  public:
    MOCK_METHOD(
        void,
        write, (LogLevel logLevel, const Mdc &mdc, const std::string_view &message), (override)
    );
};

TEST(
    MdcTests,
    PutAddsNode
) {
    constexpr LogLevel logLevel(LogLevel::Info);
    constexpr std::string_view message("message");
    const std::string key("key");
    const std::string value("value");

    const std::shared_ptr<WriterMock> writerMock(std::make_shared<WriterMock>());
    Logger logger(writerMock);
    Mdc mdc;

    EXPECT_CALL(*writerMock, write(logLevel, testing::An<const Mdc &>(), message))
        .WillRepeatedly(testing::SaveArg<1>(&mdc));

    logger.log(logLevel, message);
    ASSERT_EQ(mdc.begin(), mdc.end());

    logger.mdc().put("key", "value");
    logger.log(logLevel, message);
    ASSERT_EQ(++mdc.begin(), mdc.end());
    for (const MdcNode &node : mdc) {
        ASSERT_EQ(node.key, key);
        ASSERT_EQ(node.value, value);
    }
}

}