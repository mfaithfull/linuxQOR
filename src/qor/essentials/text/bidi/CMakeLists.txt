# qor_bidi: UAX #9 (tr9-52) bidirectional resolution, raised above qor_unicode
# beside qor_textsegment (qor_text_plan_4 D-2, decision Q-6). The resolver reads
# qor_unicode's BIDI_CLASS property and Bidi_Mirroring_Glyph; it links nothing
# back into qor_textsegment, qor_textshaping or qor_text.
set(target qor_bidi)

add_library(${target} SHARED
qor_bidi.cpp
api.h
definitions.h
resolver.h
resolver.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_BIDI
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

# qor_unicode is required: the resolver reads the UCDFunctions adapter (the
# BIDI_CLASS property and mirroring). Mirrors segment/CMakeLists.txt minus
# qor_current (the resolver reads no current-context state).
target_link_libraries(${target} qor_module qor_host qor_reporting qor_unicode)