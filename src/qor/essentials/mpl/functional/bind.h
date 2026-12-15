// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/mpl/functional/bind.md

#ifndef QOR_PP_H_MPL_FUNCTIONAL_BIND
#define QOR_PP_H_MPL_FUNCTIONAL_BIND

#include "../compatability/dependentcall.h"
#include "identity.h"

namespace qor { namespace mpl {

    // cfl: continuation from a lazy metafunction; F<Ts...> must have a nested ::type.
    template <template <typename...> class F, typename C = identity>
    struct cfl 
    {
        template <typename... Ts>
        using f = typename dcall<C, sizeof...(Ts)>::template f<
                typename dcallf<bool(sizeof...(Ts) > 0)>::template f1<F, Ts...>::type>;
    };
    
    template <template <typename...> class F>
    struct cfl<F, identity> 
    {
        template <typename... Ts>
        using f = typename dcallf<bool(sizeof...(Ts) > 0)>::template f1<F, Ts...>::type;
    };

    // cfe: continuation from an eager metafunction; F is applied directly to the pack.
    template <template <typename...> class F, typename C = identity>
    struct cfe 
    {
        template <typename... Ts>
        using f = typename dcall<C, sizeof...(Ts)>::template f<
                typename dcallf<bool(sizeof...(Ts) > 0)>::template f1<F, Ts...>>;
    };
    
    template <template <typename...> class F>
    struct cfe<F, identity> 
    {
        template <typename... Ts>
        using f = typename dcallf<bool(sizeof...(Ts) > 0)>::template f1<F, Ts...>;
    };

}}//qor::mpl

#endif//QOR_PP_H_MPL_FUNCTIONAL_BIND