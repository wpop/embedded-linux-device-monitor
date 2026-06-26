add_executable(embedded-monitor-daemon
    src/main.cpp
    src/Telemetry.cpp
    src/AlarmEvaluator.cpp
)

target_compile_features(embedded-monitor-daemon PRIVATE cxx_std_14)

target_include_directories(embedded-monitor-daemon
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
