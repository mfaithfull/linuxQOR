# api_surface

Breadth test over the C++ qurses surface: attribute constant families, the COLOR_PAIR/PAIR_NUMBER inverse, ACS constants, the Screen::AcsMap equivalence against the ACS_* family and plain entries, mouse and clipboard return codes, bare key macros feeding HasKey, the pre-init screen lifecycle, window factories with touch state and line sharing, and GetVersion.

The ACS map is populated at Screen construction, so the equivalence needs no live screen. The pre-init lifecycle cases must run before the console cases bring the screen up.