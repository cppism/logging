if (NOT BUILD_TESTING)
    return()
endif ()

find_package(GTest CONFIG REQUIRED)
enable_testing()

set(TEST_TARGET_NAME ${PROJECT_NAME}.test)
add_executable(${TEST_TARGET_NAME})
add_test(
        NAME ${PROJECT_NAME}
        COMMAND ${TEST_TARGET_NAME}
)

file(
        GLOB_RECURSE TARGET_SOURCE_FILES
        CONFIGURE_DEPENDS *.cc
)
file(
        GLOB_RECURSE TARGET_TEST_FILES
        CONFIGURE_DEPENDS *.cpp
)
target_sources(
        ${TEST_TARGET_NAME}
        PRIVATE FILE_SET CXX_MODULES FILES ${TARGET_SOURCE_FILES}
        PRIVATE ${TARGET_TEST_FILES}
)

target_link_libraries(
        ${TEST_TARGET_NAME} PRIVATE
        ${PROJECT_NAME}
        GTest::gtest
        GTest::gmock_main
)