// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/mpl/functional/identity.md

#ifndef QOR_PP_H_MPL_FUNCTIONAL_IDENTITY
#define QOR_PP_H_MPL_FUNCTIONAL_IDENTITY

namespace qor { namespace mpl {

    // The default continuation: reaching it terminates a chain. It also serves
    // as the no-change placeholder where an algorithm needs no predicate or transform.
    struct identity 
    {
        template <typename T>
        using f = T;
    };

    namespace eager 
    {
        template <typename T>
        using identity = T;
    }

}}//qor::mpl

#endif//QOR_PP_H_MPL_FUNCTIONAL_IDENTITY