project(QOR VERSION 0.5.0 DESCRIPTION "QOR Text Module" LANGUAGES CXX)

add_subdirectory(shaping)
add_subdirectory(unicode)
add_subdirectory(codec)

set(target qor_text)

add_library(${target} SHARED
qor_text.cpp
buffers/constbuffer.cpp
buffers/mutablebuffer.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_TEXT
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_reporting qor_unicode qor_codec)
