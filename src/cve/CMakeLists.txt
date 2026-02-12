add_library(holysecure-cve STATIC
    cve_tracker.cpp
    nvd_client.cpp
)

target_link_libraries(holysecure-cve
    holysecure-common
    ${PostgreSQL_LIBRARIES}
)
