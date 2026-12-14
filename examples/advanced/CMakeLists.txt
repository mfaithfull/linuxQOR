add_subdirectory(httpserver)
add_subdirectory(httpctrl)
add_subdirectory(jsonrpcserver)
if(WIN32)
add_subdirectory(pipeserver)
add_subdirectory(obexserver)
endif()

