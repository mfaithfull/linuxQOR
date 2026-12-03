project(QOR VERSION 0.5.0 DESCRIPTION "QOR Workflow Module" LANGUAGES CXX)
set(target qor_workflow)

add_library(${target} SHARED qor_workflow.cpp workflow.cpp
    fastflow.cpp taskflow.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

target_compile_definitions(${target} PRIVATE QOR_WORKFLOW
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

target_link_libraries(${target} qor_module qor_host qor_current qor_issue qor_error qor_log qor_thread qor_tef qor_threadmemory qor_taskengine)
