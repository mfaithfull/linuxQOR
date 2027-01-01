# qor_interception

The module representation for the interception module.

## What it is

This translation unit provides the `ThisModule()` accessor that every QOR
module must supply, returning the module object that names the interception
module and carries its version.

## Contract

`ThisModule()` hands back the one module object for this library. It is
constructed on first use and lives for the life of the process. Nothing else in
the module depends on it; it exists so the module can be identified and
registered like every other QOR library.

The version string it carries follows the tree-wide convention: the module
version alone in a debug build, with the build number appended in a release
build.