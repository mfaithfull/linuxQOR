A Windows-only example serving the jip/jsonrpc protocol over a named pipe.

The counterpart to jsonrpcserver: the protocol filters are transport-agnostic
pipeline::Protocols, so this example swaps the NetworkServer/SessionPipeline
wiring for PipeServer/PipeSessionPipeline over the io::Pipe family with the
same IOCP plumbing the socket stack uses.

The pipe name comes from argv[1] (the leaf under \\.\pipe\), defaulting to
qorexample/jsonrpc when absent. The server runs until killed; a clean jip
shutdown command is a later change.
