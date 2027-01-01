// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// doc: docs/src/platform/compiler/gcc/gcc15_2_0/gcc15_2_0.md

#ifndef QOR_PP_H_COMPILER_GCC_15_2_0
#define QOR_PP_H_COMPILER_GCC_15_2_0

#define QOR_PP_GCCVER_13_3_0_USED_AS_BASE 1
#include "../gcc13_3_0/gcc13_3_0.h"

#ifndef QOR_PP_GCCVER_15_2_0_USED_AS_BASE
qor_pp_compiler_message("Compiling with GCC 15.2.0")
#endif

namespace qor { namespace compiler {

    typedef GCC13_3_0 GCC15_2_0;

}}//qor::compiler

#endif//QOR_PP_H_COMPILER_GCC_15_2_0