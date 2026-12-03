set(target httpctrl)

add_executable(${target} main.cpp httpctrlapp.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")

target_compile_definitions(${target} PRIVATE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

set(portable_libraries qor_module qor_host qor_current qor_compiler
qor_platform qor_application qor_thread qor_role qor_workflow qor_filesystem qor_pipeline qor_error
qor_asyncioservice qor_pipeconnector qor_log qor_logaggregator qor_loghandler
qor_jip qor_jsondata qor_parser)

if(CMAKE_SYSTEM_NAME MATCHES Linux)
set(os_libraries linqor_filesystem linqor_thread linqor_asyncioservice)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
set(os_libraries winqor_filesystem winqor_thread winqor_asyncioservice winqor_common)
endif()

target_link_libraries(${target} ${portable_libraries} ${os_libraries})

if (WIN32)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
    COMMAND_EXPAND_LISTS
  )
endif ()
