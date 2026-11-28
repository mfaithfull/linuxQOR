set(target QORTestHTTPRequestParse)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

add_executable(QORTestHTTPRequestGen test_httprequestgen.cpp)
add_executable(QORTestHTTPRequestParse test_httprequestparse.cpp)
add_executable(QORTestHTTPResponseGen test_httpresponsegen.cpp)
add_executable(QORTestHTTPResponseParse test_httpresponseparse.cpp)
add_executable(QORTestHTTPResponseSink test_httpresponsesink.cpp)
add_executable(QORTestHTTPFilter test_httpfilter.cpp)

set(test_targets QORTestHTTPRequestGen QORTestHTTPRequestParse QORTestHTTPResponseGen QORTestHTTPResponseParse QORTestHTTPResponseSink QORTestHTTPFilter)

set(qor_libraries qor_module qor_compiler qor_host qor_arch qor_current qor_thread
qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_reporting qor_platform
qor_application qor_role qor_pipeline qor_workflow qor_parser qor_http qor_uri qor_filesystem)

foreach(test_target ${test_targets})

target_compile_definitions(${test_target} PRIVATE CONSOLE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

if(CMAKE_SYSTEM_NAME MATCHES Linux)
target_link_libraries(${test_target} ${qor_libraries} linqor_filesystem linqor_thread)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
target_link_libraries(${test_target} ${qor_libraries} winqor_api_kernel winqor_filesystem
winqor_thread winqor_common)
endif()

if (WIN32)
  add_custom_command(
    TARGET ${test_target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${test_target}> $<TARGET_FILE_DIR:${test_target}>
    COMMAND_EXPAND_LISTS
  )
endif ()

endforeach()
