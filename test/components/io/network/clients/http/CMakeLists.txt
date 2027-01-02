set(target QORTestHTTPClient)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

add_executable(QORTestHTTPClient test_httpclient.cpp test_loopbacklistener.cpp test_testserver.cpp test_httpclient_integration.cpp)

set(qor_libraries qor_httpclient qor_module qor_compiler qor_host qor_arch qor_current qor_thread
qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_reporting qor_platform
qor_application qor_role qor_pipeline qor_workflow qor_parser qor_http qor_uri qor_filesystem
qor_netserver qor_asyncioservice qor_logaggregator)

target_compile_definitions(${target} PRIVATE CONSOLE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

if(CMAKE_SYSTEM_NAME MATCHES Linux)
target_link_libraries(${target} ${qor_libraries} linqor_filesystem linqor_thread
linqor_sockets linqor_asyncioservice)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
target_link_libraries(${target} ${qor_libraries} winqor_api_kernel winqor_filesystem
winqor_thread winqor_common winqor_sockets winqor_asyncioservice)
endif()

if (WIN32)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
    COMMAND_EXPAND_LISTS
  )
  if(EXISTS "${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64")
    add_custom_command(
      TARGET ${target} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              $<IF:$<CONFIG:Debug>,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/debug/bin/libssl-3-x64.dll,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/bin/libssl-3-x64.dll>
              $<IF:$<CONFIG:Debug>,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/debug/bin/libcrypto-3-x64.dll,${CMAKE_SOURCE_DIR}/3rdparty/openssl/openssl-x64/bin/libcrypto-3-x64.dll>
              $<TARGET_FILE_DIR:${target}>
      COMMAND_EXPAND_LISTS
    )
  endif()
endif ()
