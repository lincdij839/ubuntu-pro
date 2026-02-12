add_library(holysecure-compliance STATIC
    cis_checker.cpp
    fips_module.cpp
    audit_engine.cpp
)

target_link_libraries(holysecure-compliance
    holysecure-common
    OpenSSL::Crypto
)
