set(target plumbing)

include ("${CMAKE_SOURCE_DIR}/cmake/flags.cmake")
add_executable(${target} main.cpp)
include ("${CMAKE_SOURCE_DIR}/cmake/updatebuildnumber.cmake")

target_compile_definitions(${target} PRIVATE
qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
qor_pp_ver_patch=${PROJECT_VERSION_PATCH})

if(CMAKE_SYSTEM_NAME MATCHES Linux)
    set(platformlibs linqor_filesystem linqor_thread)
endif()

if(CMAKE_SYSTEM_NAME MATCHES Windows)
  set(platformlibs winqor_filesystem winqor_thread)
endif()

target_link_libraries(${target} ${platformlibs} qor_module qor_host qor_compiler
qor_platform qor_thread qor_application qor_filesystem qor_pipeline qor_error
qor_log qor_fileconnector qor_base64encodefilter)

if(WIN32)
  add_custom_command(
    TARGET ${target} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
    COMMAND_EXPAND_LISTS
  )
endif()

#test data files to copy to the build directory for the plumbing example
#needed on Windows and Linux to ensure the example can find the test data files
#the repo file is Alice.txt; the example expects alice.txt, so copy with a rename
#(Linux CI checkouts are case-sensitive, so the name must match exactly)
add_custom_command(
  TARGET ${target} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          ${CMAKE_SOURCE_DIR}/test/data/Alice.txt $<TARGET_FILE_DIR:${target}>/alice.txt
)
