# qor_textshaping: the ported OpenType shaping module.
# Step A/B: the module-registration TU plus the copy's implementation TU
# (qor_textshaping_impl.cpp compiles qor_textshaping.h, which now carries the
# implementation itself). Steps C/D decompose the copy into extracted headers
# and per-header TUs.
set(target qor_textshaping)
add_library(${target} SHARED qor_textshaping.cpp qor_textshaping_impl.cpp
    codec/utf.cpp
    core/types.cpp
    engine/pipeline.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_TEXTSHAPING
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_reporting qor_current)

# Reference: the unmodified kb_text_shape.h implementation as a dedicated static
# library. Never linked into qor_textshaping so the vendored kbts_* symbols stay
# isolated from the ported copy (plan D7 / Step 0).
add_library(qor_textshaping_reference STATIC kb_text_shape.c)

# Golden tooling: drives the reference shaper and emits the baseline glyph output
# the ported copy is checked against (plan D7 / Step G).
add_executable(qor_textshaping_golden golden.cpp)
target_link_libraries(qor_textshaping_golden qor_textshaping_reference)