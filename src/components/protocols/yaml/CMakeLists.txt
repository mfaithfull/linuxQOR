set(target qor_yaml)

add_library(${target} SHARED qor_yaml.cpp yaml.cpp
parser/env.cpp
parser/charclass.cpp
parser/states/foundational.cpp
parser/states/directives.cpp
parser/states/tagprops.cpp
parser/states/flow_quoted.cpp
parser/states/flow_collections.cpp
parser/states/block_scalars.cpp
parser/states/block_collections.cpp
parser/states/document.cpp
parser/states/value.cpp
parser/states/base/char_run_probe_base.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_YAML
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_current qor_sync qor_injection qor_parser qor_workflow qor_pipeline qor_issue qor_error qor_log)