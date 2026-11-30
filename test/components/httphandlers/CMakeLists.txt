set(target QORTestStaticContent)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

add_executable(QORTestStaticContent test_staticcontent.cpp)

set(qor_libraries qor_module qor_compiler qor_host qor_arch qor_current qor_thread
qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_reporting qor_platform
qor_application qor_role qor_pipeline qor_workflow qor_parser qor_http qor_httphandlers
qor_uri qor_filesystem)

target_compile_definitions(QORTestStaticContent PRIVATE CONSOLE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

if(CMAKE_SYSTEM_NAME MATCHES Linux)
target_link_libraries(QORTestStaticContent ${qor_libraries} linqor_filesystem linqor_thread)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
target_link_libraries(QORTestStaticContent ${qor_libraries} winqor_api_kernel winqor_filesystem
winqor_thread winqor_common)
endif()

if (WIN32)
  add_custom_command(
    TARGET QORTestStaticContent POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:QORTestStaticContent> $<TARGET_FILE_DIR:QORTestStaticContent>
    COMMAND_EXPAND_LISTS
  )
endif ()
