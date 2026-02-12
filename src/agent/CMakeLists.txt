add_executable(holysecure-agent
    main.cpp
)

target_link_libraries(holysecure-agent
    holysecure-common
    holysecure-patch
    holysecure-livepatch
    holysecure-compliance
    holysecure-ids
    OpenSSL::SSL
    OpenSSL::Crypto
    Threads::Threads
)
