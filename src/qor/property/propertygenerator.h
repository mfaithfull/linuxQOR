// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/property/propertygenerator.md

#ifndef QOR_PP_H_PROPERTY_GENERATOR
#define QOR_PP_H_PROPERTY_GENERATOR

#include <cstddef>
#include <string>
#include <type_traits>
#include <utility>

#include "src/qor/reflection/reflection.h"

namespace qor {

    template <std::size_t I, std::size_t N>
    struct PropertyGenerator
    {
        template< class T, class R>
        static void Generate(PropertyVector& container, const T& value, const R& org_val)
        {
            auto val = qor::reflection::detail::sequence_tuple::get<I>(value);
            auto c = qor::reflection::get_name<I, R>();
            Property prop{ PropertyName(std::string(c)) };
            //A nested struct becomes a nested Property so the whole tree is
            //inspectable; anything else is held as a scalar in std::any
            if constexpr (qor_property_struct_v<std::remove_reference_t<decltype(val)>>)
            {
                prop.Set(Property::FromStruct(val));
            }
            else
            {
                prop.Set(val);
            }
            container.push_back(std::move(prop));
            PropertyGenerator<I + 1, N>::Generate(container, value, org_val);
        }
    };

    template <std::size_t I>
    struct PropertyGenerator<I, I>
    {
        template <class T, class R> static void Generate(PropertyVector& /*container*/, const T& /*value*/, const R& /*org_val*/) noexcept {}
    };
}

#endif//QOR_PP_H_PROPERTY_GENERATOR
