# qor_obex.cpp — module registration

The module entry point for `qor_obex`.

## Contract

- Registers the module under the name "Querysoft Open Runtime: OBEX Protocol Module"
  so the runtime can resolve and load it.
- The module declares no subsystems and installs no global state: OBEX behaviour is
  carried entirely by `ObExProtocol` and `ObExServiceFilter`, which are driven by the
  pipeline rather than by the module itself.