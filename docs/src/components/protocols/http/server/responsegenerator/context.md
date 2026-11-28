# responsegenerator/context

`qor::components::protocols::http::responsegenerator::Context` is the output space an
`HTTPResponseGenerator` writes into: a caller-owned byte buffer plus a write
position.

## Contract

- The context owns no storage. `SetSpace` (and the two-argument constructor)
  point the context at a caller buffer; the caller must keep that buffer
  alive for as long as the generator may write into it.
- `PutOctet` appends one octet at the write position and returns false when
  the space is full; it never writes past the end of the space.
- `HasSpace` reports whether at least one more octet fits; the generator
  uses it to stop cleanly at an octet boundary.
- `GetPosition` returns how many octets have been written since the space
  was last set, which is also how much of the buffer the caller should
  consume before refilling.
- `SetSpace` resets the write position to zero, so refilling the same or a
  new buffer starts appending at the buffer start. The generator's workflow
  state, not the context, remembers where in the message it stopped.

## Decisions

- The context is a separate type from the request generator's context rather
  than a shared one: the two generators are independent module surfaces and
  the type is a trivial octet writer, so duplication keeps each side's
  contract local.
