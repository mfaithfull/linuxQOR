# ExpectedBufferLengthHandler

A module-internal issue handler that swallows the recoverable Setup API outcomes so a two-pass sizing probe
can run without the issue escalating.

## Contract

- Derives from `qor::IssueHandler<qor::ErrorBase>`, so constructing it pushes it onto the current thread's
  issue-handler chain and destroying it pops it; the handler is active only for the scope it is constructed
  in (the sizing-probe block).
- `Handle` returns true (swallow) only for a continuable error whose `GetLastError()` is one of:
  `ERROR_INSUFFICIENT_BUFFER` (the sizing probe reports the needed size this way), `ERROR_INVALID_DATA`
  (`SetupDiGetCustomDeviceProperty` for a custom property no device exposes),
  `ERROR_NOT_FOUND` (a device property key the device does not carry), `ERROR_INVALID_REG_PROPERTY`
  (a registry property the device does not expose). In the absent cases the required size stays 0 and the
  read folds to `RegNone` / empty.
- Any other failure - an invalid handle, access denied - returns false and propagates through the api_layer.
- The class is declared in `bufferlengthhandler.h` and defined in `deviceinfo.cpp`; it is not part of the
  exported device surface, and the tests carry their own local swallower rather than linking against it.

## Assumptions

- `GetLastError()` is read at `Handle` time, before any other call in the scope can clobber it.
- The api_layer raises a continuable issue for any FALSE return, so the handler is reached for the outcomes
  it swallows.

## Related

- `deviceinfo.cpp` - defines `Handle` and is the first consumer.
- `deviceinfolist.cpp`, `deviceinterface.cpp`, `driverstore.cpp`, `oemmedia.cpp`, `devicemanager.cpp`,
  `classinfo.cpp` - include this header for their sizing probes.