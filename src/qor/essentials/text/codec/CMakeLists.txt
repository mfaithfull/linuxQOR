set(target qor_codec)

add_library(${target} SHARED
qor_codec.cpp
codepageregistry.cpp
codepages.cpp
codepages/c.cpp
codepages/ascii.cpp
codepages/utf16.cpp
codepages/utf32.cpp
codepages/isolatin1.cpp
codepages/utf8.cpp
codepages/isolatin2.cpp
codepages/iso8859-3.cpp
codepages/iso8859-4.cpp
codepages/isolatin15.cpp
codepages/utf16le.cpp
codepages/euckr.cpp
codepages/utf7.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_CODEC
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_reporting)