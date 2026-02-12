add_library(holysecure-ids STATIC
    intrusion_detector.cpp
    log_analyzer.cpp
    network_monitor.cpp
)

target_link_libraries(holysecure-ids
    holysecure-common
)
