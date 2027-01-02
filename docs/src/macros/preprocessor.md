# preprocessor contract

The top-level entry point of the QOR preprocessor library, a port of the Boost.Preprocessor library in which every macro is renamed from `BOOST_PP_*` to `qor_pp_*`. Including it brings the whole ported library, via library.hpp, plus `qor_pp_module_ver_string` into scope.

The port is deliberately a subset: only the macro families the QOR code uses are carried over, and the family umbrella headers record the missing Boost macros as commented-out includes. Including this header is how a consumer gets the full library surface in one step.