# test_main

Entry point of the Qurses test application. Builds a QOR application with a no-op role and runs the qor::test Factory over the registered suite cases; defines the test app's module.

Forces the modules the tests need at link time: ICurrentThread, IFileSystem, and Qurses. The Qurses requirement resolves against the linked platform backend (winqor_qurses on Windows, linqor_qurses on Linux), which defines ImplementsQurses via qor_pp_module_provide — the framework module declares it but does not define it, so a build with no backend linked fails.

Adds the FileSystem subsystem to the platform, mirroring the terminal test app.