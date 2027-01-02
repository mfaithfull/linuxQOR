# moduleversion contract

`qor_pp_module_ver_string` builds the module version string from the version definitions the build supplies: the major, minor and patch numbers are always included, and the build number is appended when NDEBUG is defined. The parts are stringized and joined with dots, so the result is a string literal usable wherever a version string is expected.

The header assumes `qor_pp_stringize` from stringize.hpp is already defined — the library's aggregate headers establish that ordering — and assumes `qor_pp_ver_major`, `qor_pp_ver_minor`, `qor_pp_ver_patch` and `qor_pp_buildnumber` are provided as compile definitions by the consuming target.