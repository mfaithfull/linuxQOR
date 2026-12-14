# qor_obex

The OBEX (Object Exchange) protocol module, modelled on the JIP module and the
pipeline architecture. OBEX is a connection-oriented, length-prefixed protocol
carried over a byte-stream transport (RFCOMM, BTH, pipes, or TCP); this module
is transport-agnostic. It provides `ObExProtocol : qor::pipeline::Protocol` as a
stateless factory plus a service-side `ObExServiceFilter` that frames, dispatches,
and generates OBEX packets, with an `IOBexHandler` seam for application code.
The Bluetooth server transport is a separate concern and is not part of this module.