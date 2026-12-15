# qor_textshaping contract

The module registration translation unit for the text shaping library.
`ThisModule()` returns a process-wide `qor::Module` describing the
shaping module and its version string, following the same pattern as the
text module's registration TU.

## Contract

- The module identity is a function-local static: constructed on first
  use, never destroyed, shared by all callers.
- The version string comes from the build-number macros supplied by the
  build; the owning target defines the module token `QOR_TEXTSHAPING`
  privately.
- This TU registers module identity only. The shaping entry points live
  in the textshaping translation unit and are not exported through here.

Provenance: QOR-authored, not vendored.