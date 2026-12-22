# qor_textsegment: the UAX #29/#14 text segmentation subsystem, carved out of
# qor_textshaping under decision D-1 (docs/qor_text_opportunities.md, 21 Dec 2026).
# The break engine, the classification machines, the text-property guesser, the
# segmentation tables and the segment-owned vocabulary live here; qor_textshaping
# links this module (its engine calls the break engine), and qor_text links it as
# the String-level segmentation seam.
set(target qor_textsegment)

add_library(${target} SHARED
qor_textsegment.cpp
api.h
definitions.h
classification.h
classification.cpp
break_engine.h
break_engine.cpp
break_entry.cpp
text_properties.cpp
tables.h
tables.cpp
interface/shape_breaking.h
interface/shape_breaking.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_TEXTSEGMENT
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

# qor_unicode is required: tables.cpp reads TSUnicodeUCD (the UCDFunctions adapter)
# and definitions.h pulls scripts_ts.h. Mirrors qor_textshaping's qor_unicode link.
target_link_libraries(${target} qor_module qor_host qor_reporting qor_unicode)