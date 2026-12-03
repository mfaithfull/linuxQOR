qor_pipeconnector

Interfaces between Windows named pipes and the QOR Framework Pipeline classes
Provides Pipe based Sink, Source and Connector.
The Connector is a plain pipeline Plug (no socket-style interface): it carries an
io::Pipe handle and an async Context::Session, connecting server-side through the
async connect seam and client-side by opening the named pipe through the
framework io::Pipe factory.
