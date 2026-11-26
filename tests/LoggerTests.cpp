#include <gmock/gmock.h>
#include <gtest/gtest.h>

import std;
import cppism.logging;

using cppism::logging::Logger;
using cppism::logging::LogLevel;
using cppism::logging::mdc::Mdc;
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
    LoggerTests,
    CallsWriter
) {
    constexpr LogLevel logLevel(LogLevel::Info);
    constexpr std::string_view message("message");

    std::shared_ptr<WriterMock> writerMock(std::make_shared<WriterMock>());
    Logger logger(writerMock);

    EXPECT_CALL(*writerMock, write(logLevel, testing::An<const Mdc &>(), message)).Times(1);
    logger.log(logLevel, message);
}

}