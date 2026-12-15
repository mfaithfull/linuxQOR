// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/mpl/sequence/pushback.md

#ifndef QOR_PP_H_MPL_SEQUENCE_PUSHBACK
#define QOR_PP_H_MPL_SEQUENCE_PUSHBACK

#include "../compatability/dependentcall.h"
#include "../list.h"

namespace qor { namespace mpl {

    template <typename Input, typename C = listify>
    struct push_back 
    {
        template <typename... Ts>
        using f = typename dcall<C, sizeof...(Ts)>::template f<Ts..., Input>;
    };

    namespace eager 
    {
        namespace impl 
        {
            template <typename Elem, typename List>
            struct push_back_impl 
            {
                // invalid lists get ignored
                using f = Elem;
            };

            template <typename Elem, typename... Ts>
            struct push_back_impl<Elem, mpl::list<Ts...>> 
            {
                using f = mpl::list<Ts..., Elem>;
            };
        }//impl

        // Appends Elem to the back of a list. Appending is the linear direction;
        // the in-tree convention is to push to the front and recurse backwards.
        template <typename Elem, typename List>
        using push_back = typename impl::push_back_impl<Elem, List>::f;
    }//eager
}}//qor::mpl

#endif//QOR_PP_H_MPL_SEQUENCE_PUSHBACK