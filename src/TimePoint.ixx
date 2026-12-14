export module cppism.logging:TimePoint;

import std;

namespace cppism::logging {

using TimePoint = std::chrono::time_point<std::chrono::system_clock, std::chrono::milliseconds>;

}