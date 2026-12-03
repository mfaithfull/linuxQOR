Classes in this folder are part of winqor_filesystem.
They provide the Windows implementations of the framework io::FileSystem,
io::File and io::Pipe contracts, calling the kernel32 named-pipe and file
wrappers through the winqor_api_kernel layer.
The pipe sources (pipe.h, pipe.cpp) wrap Windows named pipes: server create
and client open share one registered factory shape, the role selected by the
Flags::Client bit of withFlags.
