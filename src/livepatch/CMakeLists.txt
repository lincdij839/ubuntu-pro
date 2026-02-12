add_library(holysecure-livepatch STATIC
    kernel_patcher.cpp
    module_loader.cpp
)

target_link_libraries(holysecure-livepatch
    holysecure-common
)
