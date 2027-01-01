# exceptions/callmissingexception.h contract

The exception raised when a registered expectation was never satisfied: the message names the
miss and appends the repository's full state dump — which registrations exist and whether
each was used — so a failing test explains itself from the exception text alone.

It carries the reporter's `CallMissing` event (detail/reporter.md), raised during
verification at repository teardown or at a dying mock's destructor check.