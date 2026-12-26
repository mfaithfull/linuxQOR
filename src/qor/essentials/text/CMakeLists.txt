project(QOR VERSION 0.5.0 DESCRIPTION "QOR Text Module" LANGUAGES CXX)

add_subdirectory(shaping)
add_subdirectory(unicode)
add_subdirectory(codec)
add_subdirectory(extracodecs)
add_subdirectory(segment)
add_subdirectory(bidi)

set(target qor_text)

add_library(${target} SHARED
qor_text.cpp
buffers/constbuffer.cpp
buffers/mutablebuffer.cpp
normalize.cpp
titlecase.cpp
segmentation.cpp
textproperties.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_TEXT
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

# qor_text_plan_3 (D-1): the qor_text -> qor_textsegment seam. The segmentation
# subsystem is carved out into qor_textsegment; qor_text links it as the
# String-level segmentation seam the Group A features (A2 titlecase, A5 grapheme
# iteration, A6 Words(), A7 BreakLines()) land on. Zero callers today; acyclic
# (segment links nothing back into text). Mirrors the Step E2 seam-wiring
# precedent (shaping/CMakeLists.txt).
target_link_libraries(${target} qor_module qor_host qor_reporting qor_unicode qor_codec qor_textsegment)
