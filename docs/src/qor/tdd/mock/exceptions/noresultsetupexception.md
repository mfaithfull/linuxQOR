# exceptions/noresultsetupexception.h contract

The exception for "a mocked function was called but neither a result nor an exception was
configured for it": raised by the `NoResultSetUp` report when a handled call reaches the
return-value step with nothing set.

On Linux the message also embeds a stack dump (backtrace symbols) so the call site is visible
in the exception text; on other platforms the message is the plain report plus the repository
dump.