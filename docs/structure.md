
3rdparty - 3rd party libraries like SSL required by 1 or more QOR modules
build - project files for IDEs
cmake - cmake scripts for cmake based builds
docs - documentation for humans and agents
examples - Example projects using the QOR
memory-bank - Agents only context for contributing to the QOR
sdk - aggregation header for external programs to use the QOR
src - The sources for the QOR
test - The sources for tests for the QOR
tools - Agent tools for common development tasks and wiki management


src/components - extra libraries that depend on but are not depended on by other qor libraries.
src/configuration - main project header and overall configuration headers
src/framework - structural elements from which to put together an application
src/macros - preprocessor header library
src/platform - platform support modules
src/qor - the ubiqitous modules and libraries

src/framework/host - library that forms part of every top level executable that makes it a QOR executable

src/platform/architecture - architecture support module for x86, ARM, RISC-V, 32-bit, 64-bit, big/little endian, etc.
src/platform/compiler - compiler support module for GCC, MSVC, Clang
src/platform/os - operating system support module for Linux, Windows, Mac

src/qor/tdd/assert - fluent assertions header library
src/qor/essentials/datastructures - basic POD types, chains etc. Used everywhere.
src/qor/memory/factory - object factories and factory traits
src/qor/injection - dependency injection support
src/qor/memory/instance - object instancers and instancer traits
src/qor/memory - memory allocation
src/qor/tdd/mock - mock header library for testing with mocks/fakes
src/qor/module - a static library for inclusion in every QOR loadable module. Also provides Library class for static library tagging
src/qor/tdd/profiling - a simple chrono timer profiler for function call tree timing
src/qor/memory/reference - smart references using the instancing, factory and memory support
src/qor/tdd/test - unit testing header library

test - self tests for qor_test
test/assert - tests for qor_assert
test/datastructures - tests for qor_datastructures
test/framework - test for QOR Framework libraries
test/mock - tests for qor_mock