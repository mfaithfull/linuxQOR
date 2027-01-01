# QOR TEF Module

## Contract

`qor_tef.cpp` is the module registration translation unit for the QOR Type Erased Function library. It provides the `ThisModule()` function that registers the tef module with the QOR module system.

## Module Registration

```cpp
qor::Module& ThisModule(void) {
    static qor::Module QORModule(
        "Querysoft Open Runtime: Type Erased Function Module", 
        qor_pp_module_ver_string
    );
    return QORModule;
}
```

**Purpose**: Creates and returns the singleton Module instance for the tef library

**Module Name**: "Querysoft Open Runtime: Type Erased Function Module"

**Version**: Provided by `qor_pp_module_ver_string` (compile-time definition from CMake)

## Module System Integration

The tef module participates in QOR's static-construction singleton registration chain:

1. **Module Creation**: `ThisModule()` creates the static Module instance
2. **Registration**: The Module registers itself with the executable's Host
3. **Library Registration**: Libraries within the module register with the Module
4. **Host Discovery**: The Host acts as the dependency injection type registry

## Build Integration

The module is built as a shared library (`qor_tef`) with:

- **Source Files**: `qor_tef.cpp` (module registration) and `allocator.cpp` (custom allocator state)
- **Compile Definitions**: `QOR_TEF`, version major/minor/patch
- **Dependencies**: Links `qor_module`, `qor_host`, `qor_injection`

```cmake
add_library(${target} SHARED qor_tef.cpp allocator.cpp)
target_link_libraries(${target} qor_module qor_host qor_injection)
```

## Version Information

The module version is set at build time via CMake:

```cmake
set(target qor_tef)
target_compile_definitions(${target} PRIVATE 
    QOR_TEF
    qor_pp_ver_major=${PROJECT_VERSION_MAJOR}
    qor_pp_ver_minor=${PROJECT_VERSION_MINOR}
    qor_pp_ver_patch=${PROJECT_VERSION_PATCH})
```

The `qor_pp_module_ver_string` macro expands to a version string from these definitions.

## NDEBUG Handling

The module includes `<buildnumber.h>` in NDEBUG (release) builds:

```cpp
#ifdef NDEBUG
#include <buildnumber.h>
#endif
```

**Purpose**: Provides build number information for release builds (likely for version tracking or diagnostics)

## Singleton Pattern

The `ThisModule()` function uses the Meyers singleton pattern:

```cpp
static qor::Module QORModule(...);
return QORModule;
```

**Guarantees**:
- Thread-safe initialization (C++11 magic statics)
- Single instance per process
- Initialized on first call

## Usage

The module is automatically registered when the library is linked into an executable. The executable's Host will discover the module through the registration chain.

**No explicit usage required**: The registration happens automatically at program startup through static initialization.

## Dependencies

The tef module depends on:
- `qor_module`: Core module system (Module, Library, Host classes)
- `qor_host`: Host registry for dependency injection
- `qor_injection`: Dependency injection infrastructure

These dependencies enable the tef module to participate in QOR's module system and provide its facilities to other modules and applications.

## Contract Guarantees

1. **Single Module Instance**: Only one Module instance exists per process
2. **Automatic Registration**: Module registers itself automatically at startup
3. **Version Accuracy**: Module version reflects the build-time version from CMake
4. **Thread-Safe Initialization**: Singleton initialization is thread-safe

## Limitations

- Module name is hardcoded (not configurable at runtime)
- Version is fixed at build time (not dynamic)
- No runtime module configuration or lifecycle management

## Integration Points

The module registration enables:
- Dependency injection of tef facilities into other modules
- Module-level logging and diagnostics (if the module system provides these)
- Module discovery by the Host for runtime introspection