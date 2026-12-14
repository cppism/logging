#include <gmock/gmock.h>
#include <gtest/gtest.h>

import std;
import cppism.logging;

using cppism::logging::Logger;
using cppism::logging::LogLevel;
using cppism::logging::formats::Text;
using cppism::logging::mdc::Mdc;
using cppism::logging::sinks::Sink;

namespace {

class SinkMock : public Sink {
  public:
    SinkMock() :
        Sink(std::make_shared<Text>()) {
    }

    MOCK_METHOD(
        void,
        write, (LogLevel logLevel, const Mdc &mdc, const std::string_view &message),
        (const, override)
    );
};

TEST(
    LoggerTests,
    CallsSink
) {
    constexpr LogLevel logLevel(LogLevel::Info);
    constexpr std::string_view message("message");

    const std::shared_ptr<SinkMock> sinkMock(std::make_shared<SinkMock>());
    const Logger logger(sinkMock);

    EXPECT_CALL(*sinkMock, write(logLevel, testing::An<const Mdc &>(), message)).Times(1);
    logger.log(logLevel, message);
}

TEST(
    LoggerTests,
    RespectsLogLevel
) {
    constexpr std::string_view message("message");

    const std::shared_ptr<SinkMock> sinkMock(std::make_shared<SinkMock>());
    const Logger logger(sinkMock, LogLevel::Info);

    EXPECT_CALL(*sinkMock, write(LogLevel::Error, testing::An<const Mdc &>(), message)).Times(1);
    EXPECT_CALL(*sinkMock, write(LogLevel::Warning, testing::An<const Mdc &>(), message)).Times(1);
    EXPECT_CALL(*sinkMock, write(LogLevel::Info, testing::An<const Mdc &>(), message)).Times(1);

    logger.log(LogLevel::Error, message);
    logger.log(LogLevel::Warning, message);
    logger.log(LogLevel::Info, message);
    logger.log(LogLevel::Debug, message);
    logger.log(LogLevel::Trace, message);
}

}