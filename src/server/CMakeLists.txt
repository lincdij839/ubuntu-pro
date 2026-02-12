add_executable(holysecure-server
    main.cpp
)

target_link_libraries(holysecure-server
    holysecure-common
    holysecure-patch
    holysecure-cve
    holysecure-monitoring
    OpenSSL::SSL
    OpenSSL::Crypto
    ${PostgreSQL_LIBRARIES}
    Threads::Threads
)
