// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/quantities.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_QUANTITIES
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_QUANTITIES

#include "src/configuration/configuration.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace qor { namespace data { namespace sgml {

    enum class Quantity
    {
        ATTCNT, ATTSPLEN, BSEQLEN, DTAGLEN, DTEMPLEN, ENTLVL, GRPCNT, GRPGTCNT,
        GRPLVL, LITLEN, NAMELEN, NORMSEP, PILEN, TAGLEN, TAGLVL,
        QuantityCount
    };

    enum class Capacity
    {
        TOTALCAP, ENTCAP, ENTCHCAP, ELEMCAP, GRPCAP, EXGRPCAP, EXNMCAP, ATTCAP,
        ATTCHCAP, AVGRPCAP, NOTCAP, NOTCHCAP, IDCAP, IDREFCAP, MAPCAP, LKSETCAP,
        LKNMCAP,
        CapacityCount
    };

    struct QuantitySet
    {
        static constexpr std::size_t EntryCount = static_cast<std::size_t>(Quantity::QuantityCount);

        std::array<std::int32_t, EntryCount> Values{};

        constexpr std::int32_t Get(Quantity name) const
        {
            return Values[static_cast<std::size_t>(name)];
        }
    };

    struct CapacitySet
    {
        static constexpr std::size_t EntryCount = static_cast<std::size_t>(Capacity::CapacityCount);

        std::array<std::int32_t, EntryCount> Values{};

        constexpr std::int32_t Get(Capacity name) const
        {
            return Values[static_cast<std::size_t>(name)];
        }
    };

    constexpr QuantitySet MakeQuantitySet(std::int32_t value)
    {
        QuantitySet set{};
        for(std::size_t i = 0; i < QuantitySet::EntryCount; ++i) set.Values[i] = value;
        return set;
    }

    constexpr CapacitySet MakeCapacitySet(std::int32_t value)
    {
        CapacitySet set{};
        for(std::size_t i = 0; i < CapacitySet::EntryCount; ++i) set.Values[i] = value;
        return set;
    }

    inline constexpr QuantitySet SGMLREF_QUANTITIES{ {
        40, 960, 960, 16, 16, 16, 32, 96, 16, 240, 8, 2, 240, 960, 24
    } };

    inline constexpr CapacitySet SGMLREF_CAPACITIES = MakeCapacitySet(35000);

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_QUANTITIES
