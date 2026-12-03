// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/pipeline/iosink.md

#include "src/configuration/configuration.h"
#include "src/framework/data/pipeline/source.h"
#include "iosink.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace pipeline{

    iosink_base::iosink_base() : pipeline::Sink(), m_plug(nullptr) { }

    iosink_base::~iosink_base() = default;

    void iosink_base::SetPlug(Element* source)
    {
        m_plug = source;
    }

    pipeline::Element* iosink_base::GetPlug() const
    {
        return m_plug;
    }

    bool iosink_base::HasPlug()
    {
        return m_plug != nullptr;
    }

    pipeline::Plug* iosink_base::ActualPlug()
    {
        return dynamic_cast<pipeline::Plug*>(m_plug);
    }

    void iosink_base::ReportPlugFailure(Element* /*plug*/)
    {
        continuable("Pipeline plug failure. Plug is not of the correct type for this iosink.");
    }


    FlowState iosink_base::Write(size_t& unitsWritten, size_t unitsToWrite)
    {
        FlowState flowResult = unitsToWrite == 0 ? FlowState::Empty : Pull(unitsWritten, unitsToWrite);

        if(IsProgress(flowResult))
        {
            flowResult = Push(unitsWritten, unitsToWrite);
        }
        return flowResult;
    }

    const char* iosink_base::Name() const
    {
        return "iosink_base";
    }

}}//qor::components
