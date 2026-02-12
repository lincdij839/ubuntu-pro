add_library(holysecure-common STATIC
    config.cpp
    logger.cpp
    crypto.cpp
)

target_include_directories(holysecure-common PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)
