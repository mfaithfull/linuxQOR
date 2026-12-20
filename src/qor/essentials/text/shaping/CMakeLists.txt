# qor_textshaping: the ported OpenType shaping module.
# Step D complete: the copy is decomposed into one TU per extracted header
# (QOR_TEXTSHAPING_CONVERTED_SOURCES). The aggregate qor_textshaping.h is now
# declarations-only and is exercised by the drift driver (golden_ported.cpp),
# which includes it; the implementation TU (qor_textshaping_impl.cpp) was
# deleted once the last header was converted, having nothing left to compile.
set(target qor_textshaping)

# Converted implementation TUs (plan Step D): one .cpp per extracted header whose
# bodies have been moved out of the header. The shared library and the drift
# executable both compile this list, so they cannot drift apart. As each
# extracted header gains its .cpp, it is added here.
set(QOR_TEXTSHAPING_CONVERTED_SOURCES
    codec/utf.cpp
    core/allocator.cpp
    core/macros.cpp
    core/types.cpp
    core/hash.cpp
    core/language_ids.cpp
    engine/iteration.cpp
    engine/glyph_list.cpp
    engine/glyph_storage.cpp
    engine/lookup_filter.cpp
    engine/pipeline.cpp
    engine/script_shaper.cpp
    engine/shape_scratchpad.cpp
    engine/bucketed_glyphs.cpp
    engine/glyph_storage_ops.cpp
    engine/sequence_lookup.cpp
    engine/gpos_adjust.cpp
    engine/shaper_support.cpp
    engine/gsub_substitution.cpp
    engine/driver_support.cpp
    engine/shaping_ops.cpp
    engine/cluster.cpp
    engine/op_reader.cpp
    engine/shape_config.cpp
    engine/shape_context.cpp
    engine/variation.cpp
    engine/context_font.cpp
    engine/glyph_storage_lifecycle.cpp
    engine/glyph_config.cpp
    engine/shape_api.cpp
    engine/input_codepoints.cpp
    engine/segmentation.cpp
    engine/shape_input.cpp
    engine/shape_direct.cpp
    engine/shape_run.cpp
    engine/shape_variation.cpp
    engine/config_cache.cpp
    engine/run_driver.cpp
    font/blob.cpp
    font/glyph_lookup.cpp
    font/ttf_access.cpp
    font/ttf_byteswap.cpp
    font/ttf_byteswap_subtables.cpp
    font/ttf_byteswap_tables.cpp
    font/ttf_classdef.cpp
    font/ttf_unpack.cpp
    font/load.cpp
    font/matrix.cpp
    font/blob_place.cpp
    font/info.cpp
    font/lifecycle.cpp
    font/name_lookup.cpp
    segment/classification.cpp
    segment/break_engine.cpp
    segment/text_properties.cpp
    segment/break_entry.cpp
    ucd/tables.cpp)

# The shared library compiles the module-registration TU plus the converted
# per-header TUs. The aggregate qor_textshaping.h is declarations-only and is
# not compiled here; the drift driver (golden_ported.cpp) includes it.
add_library(${target} SHARED qor_textshaping.cpp ${QOR_TEXTSHAPING_CONVERTED_SOURCES})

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
# golden_ported.cpp pulls in the aggregate itself (declarations-only, so it
# contributes no definitions) and provides main(); it compiles the same converted
# sources as the library.
add_executable(qor_textshaping_golden_ported golden_ported.cpp ${QOR_TEXTSHAPING_CONVERTED_SOURCES})
target_link_libraries(qor_textshaping_golden_ported qor_module qor_host qor_reporting qor_current)