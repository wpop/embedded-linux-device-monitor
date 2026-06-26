find_package(PkgConfig REQUIRED)
pkg_check_modules(LUA REQUIRED lua5.4)

add_executable(embedded-monitor-daemon
    src/main.cpp
    src/Telemetry.cpp
    src/AlarmEvaluator.cpp
    src/LuaRuleEngine.cpp
)

target_compile_features(embedded-monitor-daemon PRIVATE cxx_std_14)

target_include_directories(embedded-monitor-daemon
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${LUA_INCLUDE_DIRS}
)

target_link_libraries(embedded-monitor-daemon
    PRIVATE
        ${LUA_LIBRARIES}
)
