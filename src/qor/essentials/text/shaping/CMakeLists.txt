# qor_textshaping: the ported OpenType shaping module.
# Step A/B: the module-registration TU plus the copy's implementation TU
# (qor_textshaping_impl.cpp compiles qor_textshaping.h, which now carries the
# implementation itself). Steps C/D decompose the copy into extracted headers
# and per-header TUs.
set(target qor_textshaping)

# Converted implementation TUs (plan Step D): one .cpp per extracted header whose
# bodies have been moved out of the header. The shared library and the drift
# executable both compile this list, so they cannot drift apart. As each
# extracted header gains its .cpp, it is added here.
set(QOR_TEXTSHAPING_CONVERTED_SOURCES
    codec/utf.cpp
    core/types.cpp
    engine/pipeline.cpp)

# The shared library additionally pulls in the aggregate (and whatever is still
# inline in the headers) via qor_textshaping_impl.cpp.
set(QOR_TEXTSHAPING_PORTED_SOURCES
    qor_textshaping_impl.cpp
    ${QOR_TEXTSHAPING_CONVERTED_SOURCES})

add_library(${target} SHARED qor_textshaping.cpp ${QOR_TEXTSHAPING_PORTED_SOURCES})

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

# Drift driver: emits the same glyph output as the reference golden tool so the
# port is checked against the committed goldens (plan Step D / D7).
# golden_ported.cpp pulls in the aggregate itself (replacing
# qor_textshaping_impl.cpp's role) and provides main(); it must not also compile
# qor_textshaping_impl.cpp, which would multiply-define the public API functions
# that still live in the unconverted headers.
add_executable(qor_textshaping_golden_ported golden_ported.cpp ${QOR_TEXTSHAPING_CONVERTED_SOURCES})
target_link_libraries(qor_textshaping_golden_ported qor_module qor_host qor_reporting qor_current)