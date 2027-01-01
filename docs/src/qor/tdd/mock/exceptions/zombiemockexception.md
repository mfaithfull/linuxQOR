# exceptions/zombiemockexception.h contract

The exception for "a call reached a mock whose destructor has already run": raised by the
`FunctionCallToZombie` report.

The mock flags itself zombie after its destructor expectation is verified (mockimpl.md); any
dispatch after that point is reported through this exception, with a Linux stack dump as
usual.