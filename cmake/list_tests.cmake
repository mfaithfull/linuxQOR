# Runs the test executable in --list-tests mode and writes the discovered case
# names, one per line, to the file named by QOR_TEST_LIST. Invoked as a
# POST_BUILD step by the discovery block in test/CMakeLists.txt; both
# QOR_TEST_EXE and QOR_TEST_LIST must be defined by the caller.

if(NOT DEFINED QOR_TEST_EXE OR NOT DEFINED QOR_TEST_LIST)
    message(FATAL_ERROR "list_tests.cmake requires QOR_TEST_EXE and QOR_TEST_LIST to be defined")
endif()

execute_process(
    COMMAND "${QOR_TEST_EXE}" --list-tests
    OUTPUT_VARIABLE qor_test_output
    RESULT_VARIABLE qor_test_result
    ERROR_VARIABLE qor_test_error
)

if(NOT "${qor_test_result}" EQUAL 0)
    message(FATAL_ERROR "Test executable --list-tests failed (code ${qor_test_result}): ${qor_test_error}")
endif()

if(NOT qor_test_output)
    message(FATAL_ERROR "Test executable --list-tests reported no test cases")
endif()

file(WRITE "${QOR_TEST_LIST}" "${qor_test_output}")