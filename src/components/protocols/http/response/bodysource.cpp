// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/response/bodysource.md

#include "src/configuration/configuration.h"
#include "bodysource.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //A file-backed response body: path plus the size declared for
    //Content-Length, streamed by the response generator (D76).

    const std::string& HTTPBodySource::GetPath() const
    {
        return m_path;
    }

    size_t HTTPBodySource::GetSize() const
    {
        return m_size;
    }

}}}}//qor::components::protocols::http
