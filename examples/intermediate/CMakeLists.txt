add_subdirectory(client)
add_subdirectory(server)
add_subdirectory(terminal)
if(CMAKE_SYSTEM_NAME MATCHES Windows)
#only on Windows at the moment
add_subdirectory(serialui)
endif()
