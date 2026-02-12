add_library(holysecure-monitoring STATIC
    health_monitor.cpp
    metrics_collector.cpp
)

target_link_libraries(holysecure-monitoring
    holysecure-common
)
