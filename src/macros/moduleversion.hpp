// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/macros/moduleversion.md

#ifdef NDEBUG
#define qor_pp_module_ver_string qor_pp_stringize(qor_pp_ver_major) "." \
			qor_pp_stringize(qor_pp_ver_minor) "." \
			qor_pp_stringize(qor_pp_ver_patch) "." \
			qor_pp_stringize(qor_pp_buildnumber)
#else
#define qor_pp_module_ver_string qor_pp_stringize(qor_pp_ver_major) "." \
			qor_pp_stringize(qor_pp_ver_minor) "." \
			qor_pp_stringize(qor_pp_ver_patch)
#endif
