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
    ucd/tables.cpp)

# Step F2: the interface wrapper TUs (Shaping_StepF_design.md section 7). One
# .cpp per exported category class under interface/. Compiled into the shared
# library only — never into the drift driver, which compiles without
# QOR_TEXTSHAPING defined, so an export-marked wrapper class there would resolve
# to dllimport and defining its members would error.
set(QOR_TEXTSHAPING_INTERFACE_SOURCES
    interface/shape_context.cpp
    interface/shape_config.cpp
    interface/shape_font.cpp
    interface/shape_glyphs.cpp
    interface/shape_direct.cpp
    interface/shape_other.cpp)

# The shared library compiles the module-registration TU, the converted
# per-header TUs and the interface wrapper TUs (library-only, Step F). The
# aggregate qor_textshaping.h is declarations-only and is not compiled here; the
# drift driver (golden_ported.cpp) includes it.
add_library(${target} SHARED qor_textshaping.cpp ${QOR_TEXTSHAPING_CONVERTED_SOURCES} ${QOR_TEXTSHAPING_INTERFACE_SOURCES})

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_TEXTSHAPING
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

# Step E2: qor_textshaping takes the qor_unicode data dependency (Step E seam,
# Shaping_StepE_design.md section 5). The dependency is cycle-free: qor_unicode
# links nothing back into essentials/text. The shipped module does not yet call
# any qor_unicode symbol (that is E3+); the link wires the seam so the adapter TU
# can include ucdfunctions.h. Mirrors qor_text -> qor_unicode.
# qor_text_plan_3 (D-1): the segment subsystem is carved out into qor_textsegment.
# qor_textsegment exports the segmentation tables (segment/tables.cpp), so its import
# lib exists; shaping links it and imports the table accessors (break engine, glyph
# lookup, shaping_ops).
target_link_libraries(${target} qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode)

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
# Step E2: the drift driver carries the same qor_unicode dependency as the library
# so the two cannot drift apart on the seam.
target_link_libraries(qor_textshaping_golden_ported qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode)

# Step F2: copy the drift driver's runtime DLLs beside the executable so the sweep
# runs without PATH setup — the driver imports qor_unicode.dll, which imports
# qor_host.dll (mirrors the examples' POST_BUILD copy).
if (WIN32)
add_custom_command(
	TARGET qor_textshaping_golden_ported POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_RUNTIME_DLLS:qor_textshaping_golden_ported> $<TARGET_FILE_DIR:qor_textshaping_golden_ported>
	COMMAND_EXPAND_LISTS
)
endif ()

# Step E1 equivalence sweep: reference-only tool that compares the ported
# ucd/tables.cpp against qor_unicode across the full codepoint range and reports
# every mismatch with its rule gap (Shaping_StepE_design.md section 7). Never
# linked into the shipped module; it compiles the ported table TU itself because
# the ported copy exports nothing. qor_text_plan_3 D-1: the moved segmentation
# accessors are imported from qor_textsegment (segment/tables.h via ucd/tables.h);
# segment/tables.cpp is never compiled here (it would clash with the imported
# definitions). The mismatch report is the work order for each
# B1 derivation; tables that cannot be reproduced exactly are reclassified B2.
add_executable(qor_textshaping_ucd_sweep ucd_sweep.cpp ucd/tables.cpp)
target_link_libraries(qor_textshaping_ucd_sweep qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode)

# Step E3 gap analysis: reference-only companion to the sweep. Enumerates the
# codepoints behind the sweep's rule gaps for the re-indexed bucket-A enums
# (word break, line break, bidi) with unassigned/category/script histograms, so
# E3 can decide per gap whether the KBTS table is recoverable from qor_unicode
# data (substitute) or KBTS-specific/stale (keep and document). Never linked
# into the shipped module; compiles the ported table TU itself, like the sweep.
add_executable(qor_textshaping_ucd_gap_analysis ucd_gap_analysis.cpp ucd/tables.cpp)
target_link_libraries(qor_textshaping_ucd_gap_analysis qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode)

# Step E4 recoverability analysis: reference-only companion that decides, per
# bucket-B1 table (decomposition, flags, syllabic info, grapheme break class),
# whether the KBTS table is an exact function of the data qor_unicode exposes
# across the full codepoint range (Shaping_StepE_design.md sections 7 and 9). A
# table that is not an exact function cannot be substituted and is reclassified
# B2. Never linked into the shipped module; compiles the ported table TU itself.
add_executable(qor_textshaping_ucd_e4_analysis ucd_e4_analysis.cpp ucd/tables.cpp)
target_link_libraries(qor_textshaping_ucd_e4_analysis qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode)

# Step E5 script-identity analysis: reference-only companion that does the
# codepoint-level work E5 needs (Shaping_StepE_design.md sections 5.3 and 7). It
# decodes the ported packed (count, offset) script-extension value into the
# ported set of uint8 TS_script ids, derives the set qor_unicode's
# script_extensions() produces through a candidate script-identity mapping, and
# reports every disagreeing codepoint plus the mapping to hard-code in the
# adapter. Never linked into the shipped module; compiles the ported table TU
# itself, like the sweep.
add_executable(qor_textshaping_ucd_e5_analysis ucd_e5_analysis.cpp ucd/tables.cpp)
target_link_libraries(qor_textshaping_ucd_e5_analysis qor_module qor_host qor_reporting qor_current qor_textsegment qor_unicode)