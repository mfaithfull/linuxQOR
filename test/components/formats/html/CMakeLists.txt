set(target QORTestHTML)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

add_executable(${target} main.cpp parse_tests.cpp node_tests.cpp element_tests.cpp collection_tests.cpp markup_tests.cpp style_tests.cpp traversal_tests.cpp selector_tests.cpp range_tests.cpp event_tests.cpp signal_tests.cpp)

target_compile_definitions(${target} PRIVATE CONSOLE 
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

set(qor_libraries qor_module qor_compiler qor_host qor_arch qor_current qor_thread
qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_reporting qor_platform
qor_application qor_role qor_html qor_sgml qor_signals)

if(CMAKE_SYSTEM_NAME MATCHES Linux)
target_link_libraries(${target} ${qor_libraries} linqor_filesystem linqor_thread)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
target_link_libraries(${target} ${qor_libraries} winqor_api_kernel winqor_filesystem 
winqor_thread winqor_common) 
endif()

if (WIN32)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
    COMMAND_EXPAND_LISTS
  )
endif ()
