# scheme (HttpScheme)

`enum class HttpScheme { Http, Https }` names the endpoint scheme an HTTP
protocol instance serves. It is distinct from the `Scheme` parser node, which
recognizes scheme tokens inside a request line.

## Contract

- The scheme is a property of the endpoint, not of the request: it is fixed
  when the `HTTPProtocol`/`HTTPFilter` is constructed and does not change per
  connection.
- It exists so endpoint-aware behaviour (redirect `Location` targets, request
  logging) can name the scheme it serves without re-deriving it from the
  transport.
- Default-constructing to `Http` keeps existing plaintext call sites valid.
