# obexservicefilter.h / obexservicefilter.cpp — class ObExServiceFilter

The server side OBEX filter for `qor_obex`. Namespace
`qor::components::protocols::obex`.

## Contract

- Transport agnostic: driven by the pipeline source and sink buffers, never touching
  sockets. It owns packet framing, the connection and operation state machine, PUT
  body reassembly, handler dispatch and response generation.
- Framing is length prefixed: opcode plus two length bytes, the length including
  those three bytes. A packet whose declared length cannot describe a packet is a
  fatal framing error — answered with Bad Request and the session closed, because no
  boundary past it is discoverable. A malformed header inside a well-framed packet is
  answered with Bad Request but the framing survives, so the session stays open.
- Bytes accumulate in a carry buffer that persists across pumps, so a packet split
  mid-header or mid-body reassembles.
- `WriteAcknowledge` reports through its argument how many units the filter placed in
  the sink buffer, so the pipeline pushes the response size rather than the request
  size it read.
- PUT accumulates object headers and body chunks across packets and completes on the
  Final bit or an End-of-Body header; a non-final packet is acknowledged with a bare
  Continue packet. The operation state is reset before the handler runs, so a throw
  cannot leave a half-consumed operation behind.
- GET with an empty body is answered in one packet. A non-empty body streams: the
  first packet carries the object headers and a Body chunk, further Continue packets
  carry Body chunks, and the last carries End-of-Body under Success.
  `HasPendingOutput` and `ProducePendingOutput` drive the remainder across pumps, and
  a pipelined request is not handled while a body is still streaming.
- DISCONNECT answers and then closes the session. ABORT discards the in-flight
  operation, answers Success and closes the session.
- `KeepAlive` is true while the session is live and false once a DISCONNECT, ABORT or
  fatal framing error has been answered.
- An unrecognised operation, including SETPATH, ACTION and SESSION, is answered with
  General Error. ABORT is the one opcode whose reserved bits are part of its value.

## Members

`m_carry` holds bytes awaiting a complete packet. `m_pendingBody`, `m_pendingOffset`,
`m_pendingHeaders` and `m_pendingHeadersEmitted` drive GET streaming. `m_putActive`,
`m_putHeaders` and `m_putBody` hold the PUT being reassembled. `m_keepAlive` is the
session policy and `m_handler` the dispatch seam.