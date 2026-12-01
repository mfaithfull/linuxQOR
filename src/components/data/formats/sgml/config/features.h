// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/features.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_FEATURES
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_FEATURES

#include "src/configuration/configuration.h"

#include <cstdint>

namespace qor { namespace data { namespace sgml {

    struct FeatureUse
    {
        bool DataTag{ false };
        bool OmitTag{ false };
        bool Rank{ false };
        bool ShortTag{ true };

        bool LinkSimple{ false };
        bool LinkImplicit{ false };
        bool LinkExplicit{ false };
        std::int32_t LinkMax{ 0 };

        bool Concur{ false };
        std::int32_t ConcurMax{ 0 };
        bool SubDoc{ false };
        std::int32_t SubDocMax{ 0 };
        bool Formal{ false };
    };

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_FEATURES
