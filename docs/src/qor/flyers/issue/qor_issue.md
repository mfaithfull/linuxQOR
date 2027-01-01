# qor_issue

The module representation for the issue module.

## What it is

This translation unit provides the `ThisModule()` accessor that every
QOR module must supply, returning the module object that names the
issue module and carries its version.

## Contract

`ThisModule()` hands back the one module object for this library. It is
constructed on first use and lives for the life of the process. The
issue module's `Where` depends on it: a `Where` built without an
explicit module context resolves its module through this accessor, so
the module object is the identity a raise site inherits when it does
not name one itself.

The version string it carries follows the tree-wide convention: the
module version alone in a debug build, with the build number appended
in a release build.