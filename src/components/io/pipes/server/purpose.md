qor_pipeserver

Serves QOR Framework pipeline protocols over Windows named pipes, mirroring
qor_netserver on the io::Pipe family with the same async (IOCP) plumbing.

PipeServer is a Workflow with create/accept states: each connection is a fresh
pipe instance created and Enrolled in the create state, then connected through
the async connect seam in the accept state; per connection a PipeSession runs a
PipeSessionPipeline (Push mode, PipeConnector in session mode + PipeSource/
PipeSink + the protocol's InlineFilter), exactly like the socket server.

No TLS decorator: named pipes are local IPC, so transport security is not
applied. Access control is the pipe security descriptor (SDAC) - deferred.
No idle read timeout: connected pipes never really time out, so PipeSession
drops the socket SetRecvTimeout policy. Note the thread-per-connection model:
each session pins a pool thread until the pipe closes.
