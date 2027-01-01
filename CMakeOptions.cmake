option(BUILD_TESTING "Enable tests build" ON)
option(CODE_COVERAGE "Enable code coverage" OFF)
foreach (option IN ITEMS BUILD_TESTING CODE_COVERAGE)
    get_property(description CACHE ${option} PROPERTY HELPSTRING)
    message(STATUS "${description} (${option}): ${${option}}")
endforeach ()

add_compile_options(
        -Wall -Wextra -Wpedantic
        $<$<CONFIG:Debug>:-fsanitize=address>
        $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
        $<$<BOOL:${CODE_COVERAGE}>:--coverage>
)
add_link_options(
        $<$<CONFIG:Debug>:-fsanitize=address>
        $<$<CONFIG:Debug>:-rdynamic>
        $<$<BOOL:${CODE_COVERAGE}>:--coverage>
)