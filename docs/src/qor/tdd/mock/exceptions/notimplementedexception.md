# exceptions/notimplementedexception.h contract

The exception for "a virtual function was dispatched on a mock with no registration for it":
raised by the `UnknownFunction` report when a synthetic-table stub for an unregistered slot
runs (see mock.md).

As with the other Linux stack-dump exceptions, the message embeds a backtrace on Linux and
the repository dump everywhere.