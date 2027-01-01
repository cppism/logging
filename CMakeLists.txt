cmake_minimum_required(VERSION 4.5)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PROJECT_GROUP_NAME "cppism")
include(CMakeOptions.cmake)
include(CMakeArtifact.cmake)
project(
        "${PROJECT_GROUP_NAME}.${PROJECT_ARTIFACT_NAME}"
        VERSION ${PROJECT_ARTIFACT_VERSION}
        LANGUAGES CXX
)
add_subdirectory(src)
add_subdirectory(test)
include(CMakeInstall.cmake)
include(CPackSettings.cmake)