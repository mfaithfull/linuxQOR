# smoke_headless

Headless smoke test for the portable qurses core: layout constants (pinned static asserts), the Platform interface through a NullPlatform double, the pre-init screen singleton state, and the detached-window lifecycle (geometry, attributes, delete).

The NullPlatform double is installed through the injection seam (Screen::SetPlatform) as a process-lifetime instance, because the Screen singleton holds the injected pointer. The pre-init-state cases assert that the screen has not been brought up, so they must run before the console cases, which call Screen::InitScr; the test CMake lists the headless sources first to preserve that order.