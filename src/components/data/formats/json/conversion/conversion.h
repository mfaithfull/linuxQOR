// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/json/conversion/conversion.md

#ifndef QOR_PP_H_DATA_JSON_CONVERSION_CONVERSION
#define QOR_PP_H_DATA_JSON_CONVERSION_CONVERSION

#include <cstddef>

#include "src/qor/property/property.h"
#include "src/components/data/formats/json/model/value.h"

namespace qor { namespace data { namespace model { namespace json {

    //Feasibility checkers for the JSON model <-> qor::Property tree pair.
    inline constexpr std::size_t MaxConversionDepth = 64;

    //True when the JSON model can be represented as a Property tree.
    qor_pp_module_interface(QOR_JSON) bool canBePropertyConverted(Value& value);

    //True when the Property tree can be represented as a JSON model.
    qor_pp_module_interface(QOR_JSON) bool canBeJSONConverted(const qor::Property& property);

}}}}//qor::data::model::json

#endif//QOR_PP_H_DATA_JSON_CONVERSION_CONVERSION
