add_library(holysecure-patch STATIC
    patch_manager.cpp
    patch_downloader.cpp
    signature_verifier.cpp
)

target_link_libraries(holysecure-patch
    holysecure-common
    OpenSSL::Crypto
)
