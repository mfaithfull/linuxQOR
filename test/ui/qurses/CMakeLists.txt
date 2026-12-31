project(QORQursesTests VERSION 1.0.0 DESCRIPTION "Querysoft Open Runtime Qurses Tests" LANGUAGES C CXX)
set(target QORTestQurses)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")

set(qurses_test_sources
  test_main.cpp
  smoke_headless.cpp
  wide_unify.cpp
  core_conversion.cpp
  api_surface.cpp
  backend_platform.cpp)

if(CMAKE_SYSTEM_NAME MATCHES Windows)
  list(APPEND qurses_test_sources
    smoke_console.cpp
    core_conversion_console.cpp)
endif()

add_executable(QORTestQurses ${qurses_test_sources})

include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")

target_compile_definitions(${target} PRIVATE
  qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
  qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
  qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

set(qor_libraries qor_compiler qor_module qor_host qor_reporting
  qor_thread qor_interception qor_injection qor_sync qor_text qor_issue qor_error qor_log qor_signals
  qor_pipeline qor_workflow qor_role qor_application qor_filesystem
  qor_log qor_loghandler qor_logaggregator
  qor_task qor_threadmemory qor_platform qor_stdinsource qor_stdoutsink qor_console
  qor_qurses)

if(CMAKE_SYSTEM_NAME MATCHES Linux)
  target_include_directories(${target} PRIVATE /usr/include /usr/include/X11)
  target_link_libraries(${target} ${qor_libraries}
    linqor_filesystem linqor_thread linqor_process uring linqor_console linqor_qurses)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
  target_link_libraries(${target} ${qor_libraries}
    winqor_api_kernel winqor_api_user winqor_filesystem winqor_thread winqor_process winqor_console winqor_common winqor_qurses)
endif()

if (WIN32)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
    COMMAND_EXPAND_LISTS
  )
endif ()