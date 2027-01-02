# config contract

The compiler-configuration layer of the preprocessor library. Every other header in the library selects its implementation from what is defined here: `qor_pp_config_flags()` yields a bit set naming the compiler family in use, drawn from the `qor_pp_config_*` flag macros, and `qor_pp_variadics` / `qor_pp_variadics_msvc` report whether variadic macro support is available and whether it is the MSVC flavour.

The automatic detection applies only where the caller has not already defined the knob: `qor_pp_config_flags` can be predefined to force a specific flag set, `qor_pp_variadics` can be predefined to force variadic support on (1) or off (0), and `qor_pp_config_errors` and `qor_pp_config_extended_line_info` carry defaults of their own — `qor_pp_config_errors` is 0 when NDEBUG is defined and 1 otherwise, `qor_pp_config_extended_line_info` defaults to off.

This header includes nothing else: it is the root of the library's include graph and carries no ordering constraints for callers.