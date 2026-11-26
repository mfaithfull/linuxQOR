// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uri.md

#include "src/configuration/configuration.h"
#include "uri.h"

namespace qor { namespace components { namespace protocols {

    URI::URI(std::string_view uri)
    {

    }

    //URI::URI(StreamingContext); //i.e. from a DataSource
    URI::URI(std::string_view, URICreationOptions )
    {

    }

    URI::URI(std::string_view, URIKind)
    {

    }

    URI::URI(URI&, std::string_view)
    {

    }

    URI::URI(URI&, URI&)
    {

    }

}}}//qor::components::protocols