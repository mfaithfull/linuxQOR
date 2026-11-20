// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <stdio.h>
#include "stdifstreamsource.h"
#include "src/framework/data/pipeline/sink.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace io{ namespace components{

    stdifstreamSource::stdifstreamSource() = default;
    stdifstreamSource::~stdifstreamSource() = default;

    size_t stdifstreamSource::ReadBytes(byte* space, size_t bytesToRead)
    {
        size_t result = 0;
        if(m_Connector && m_Connector->IsConnected())
        {
            m_Connector->Stream().read(reinterpret_cast<std::ifstream::char_type*>(space), bytesToRead);
            result = m_Connector->Stream().gcount();
        }
        else
        {
            continuable("Attempting to read from closed stream.");
        }
        return result;
    }

}}}//qor::io::components
