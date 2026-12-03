set(target httpserver)

add_executable(${target} main.cpp httpserver.cpp httpserverrole.cpp httpredirect.cpp httpserverfeature.cpp httpsserverfeature.cpp handlers.cpp)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")
include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")

target_compile_definitions(${target} PRIVATE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH}
QOR_EXAMPLE_TLS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tls"
QOR_EXAMPLE_WEBROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/webroot")

set(portable_libraries qor_module qor_host qor_current qor_compiler
qor_platform qor_application qor_thread qor_role qor_workflow qor_filesystem qor_pipeline qor_error qor_sockets
qor_asyncioservice qor_socketconnector qor_log qor_logaggregator qor_loghandler qor_asyncioservice
qor_netserver qor_http qor_httphandlers qor_parser qor_generator qor_uri
qor_pipeserver qor_pipeconnector qor_jip qor_jsondata)

if(CMAKE_SYSTEM_NAME MATCHES Linux)
set(os_libraries linqor_sockets linqor_asyncioservice linqor_filesystem linqor_thread)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
set(os_libraries winqor_sockets winqor_asyncioservice winqor_filesystem winqor_thread
qor_base64encodefilter qor_base64decodefilter qor_fileconnector qor_netclient)
endif()

target_link_libraries(${target} ${portable_libraries} ${os_libraries})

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
