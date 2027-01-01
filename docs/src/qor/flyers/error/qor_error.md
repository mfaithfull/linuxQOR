# qor_error

The module representation for the error module.

## What it is

This translation unit provides the `ThisModule()` accessor that every
QOR module must supply, returning the module object that names the error
module and carries its version.

## Contract

`ThisModule()` hands back the one module object for this library,
constructed on first use and living for the life of the process. The
error module's `Where` depends on it: a `Where` built without an explicit
module context resolves its module through this accessor.

Touching the module also installs the error module's reporting
implementation: the process-global error, assertion-failure and
test-failure reporting slots are pointed at this module's long-lived
implementation object, so reports issued through the reporting
interfaces reach the error raise path from this point on. The same
object is installed on every call, so repeating the installation is
harmless.

The version string it carries follows the tree-wide convention: the
module version alone in a debug build, with the build number appended in
a release build.