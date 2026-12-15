# qor_reporting module contract

The translation unit that registers the `qor_reporting` library with the QOR
module system. It defines the module accessor that describes the library by
name and version, and nothing else: the three reporting proxies live in their
own translation units.

## Contract

- The module accessor returns a function-local static module object, so the
  module is described once per process and available on first use.
- The version string is assembled by the build from the project version, so
  the module reports the library version rather than a hardcoded one.
- The library exports its interface under the `QOR_REPORTING` compile
  definition, which is what makes the marked interfaces and the
  implementation-registration accessors visible across the library boundary.
- The library's purpose is to let low-level modules report errors, assertion
  failures and test failures without depending on the error library: it
  provides the forwarding proxies and their fallbacks, and the registration
  seams the error library installs into.

## What it assumes

- It assumes the build supplies the generated version header in release
  builds; the include is conditioned on the release configuration.
- It assumes consumers that want routing through the error library load that
  library; without it, reports use the console fallbacks.