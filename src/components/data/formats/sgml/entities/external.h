// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/entities/external.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_EXTERNAL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_EXTERNAL

#include "src/configuration/configuration.h"

#include <string>

#include "src/components/data/formats/sgml/entities/entitymodel.h"

namespace qor { namespace data { namespace sgml {

    class ExternalSourceProvider
    {
    public:
        virtual ~ExternalSourceProvider() = default;

        virtual bool Resolve(const EntityRecord& entity, const std::u32string& referringSystemId, std::u32string& text) = 0;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_EXTERNAL
