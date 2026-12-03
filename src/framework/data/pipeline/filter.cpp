// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/pipeline/filter.md

#include "src/configuration/configuration.h"

#include "filter.h"
#include "src/qor/flyers/log/debug.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"

namespace qor{ namespace pipeline{

    Filter::Filter() : Sink(), Source() {}

    Filter::Filter(const Filter& src) : Element(), Sink(), Source()
    {
        *this = src;
    }

    Filter::~Filter() = default;

    Filter& Filter::operator = (const Filter& src)
    {
        if(&src != this)
        {
            Source::operator = (src);
            Sink::operator = (src);
        }
        return *this;
    }

    void Filter::SetSource(Element* source)
    {
        if(source && source->IsSource())
        {
            m_source = source;
            if(!m_source->HasSink())
            {
                m_source->SetSink(this);
            }
        }
        else
        {
            continuable("Pipeline filter failure. Source is not of the correct type for this filter.");
        }
    }

    Element* Filter::GetSource() const
    {
        return m_source;
    }

    bool Filter::HasSource()
    {
        return m_source != nullptr;
    }

    void Filter::SetSink(Element* sink)
    {
        if(sink && sink->IsSink())
        {
            m_sink = sink;
            if(!m_sink->HasSource())
            {
                m_sink->SetSource(this);
            }
        }
        else
        {
            continuable("Pipeline filter failure. Sink is not of the correct type for this filter.");
        }
    }

    Element* Filter::GetSink() const
    {
        return m_sink;
    }

    bool Filter::HasSink()
    {
        return m_sink != nullptr;
    }

    bool Filter::IsSource()
    {
        return true;
    }

    bool Filter::IsSink()
    {
        return true;
    }

    //Pump up to the buffer capacity. In Pull mode the Sink owns the relevant buffer as it's pulling. In Push mode it's the Source.
    FlowState Filter::PumpSome(size_t& unitsPumped)
    {
        size_t unitsToPump = GetFlowMode() == FlowMode::Pull ?
        ActualSink()->GetBuffer()->WriteCapacity() :
        ActualSource()->GetBuffer()->WriteCapacity();
        return PumpSome(unitsPumped, unitsToPump);
    }

    //Pump up to the ammount requested.
    //In Pull mode this is a request to write that much into the sink. It will pull what it needs to achieve that
    //In Push mode this is a request to push that much from the source. What arrives at the sink will depend on any filters present
    FlowState Filter::PumpSome(size_t& unitsPumped, size_t unitsToPump)
    {
        if(GetFlowMode() == FlowMode::Pull)
        {
            return ActualSink()->Write(unitsPumped, unitsToPump);
        }
        else
        {
            return ActualSource()->Read(unitsPumped, unitsToPump);
        }
    }

    //Keep pumping until the requests units have been pumped or the well is empty
    //returns Ok if we got all the units we asked for without breaking the pipe
    FlowState Filter::Pump(size_t& unitsPumped, size_t unitsToPump)
    {
        qor_pp_ofcontext;
        FlowState result = unitsToPump > 0 ? FlowState::Ok : FlowState::Empty;
        while(ShouldContinue(result) && unitsToPump > 0)
        {
            size_t unitsPumpedAtOnce = 0;
            if(GetFlowMode() == FlowMode::Pull)
            {
                result = ActualSink()->Write(unitsPumpedAtOnce, unitsToPump);
            }
            else
            {
                result = ActualSource()->Read(unitsPumpedAtOnce, unitsToPump);
            }
            unitsToPump -= unitsPumpedAtOnce;
            unitsPumped += unitsPumpedAtOnce;
        };
        return result;
    }

    FlowState Filter::Read(size_t& unitsRead, size_t unitsToRead)
    {
        return (GetFlowMode() == FlowMode::Pull) ?
            (ReadFilter(unitsRead, unitsRead)) :
            ActualSource()->Read(unitsRead, unitsToRead);
    }

    FlowState Filter::Write(size_t& unitsWritten, size_t unitsToWrite)
    {
        FlowState flowResult = Pull(unitsWritten, unitsToWrite);
        if(IsProgress(flowResult))
        {
            flowResult = WriteFilter(unitsWritten, unitsWritten);
            if(IsProgress(flowResult))
            {
                flowResult = ActualSink()->Write(unitsWritten, unitsToWrite);
            }
        }
        return flowResult;
    }

    FlowState Filter::Pull(size_t& unitsRead, size_t unitsToRead)
    {
        return (GetFlowMode() == FlowMode::Pull) ? ActualSource()->Read(unitsRead, unitsToRead) : FlowState::Ok;
    }

    FlowState Filter::Push(size_t& unitsWritten, size_t unitsToWrite)
    {
        return (GetFlowMode() == FlowMode::Push) ? ActualSink()->Write(unitsWritten, unitsToWrite) : FlowState::Ok;
    }

    FlowState Filter::Pump(size_t& unitsPumped, size_t unitsToPump, std::function<FlowState(size_t&, size_t)> filterFn)
    {
        if(GetFlowMode() == FlowMode::Pull)
        {
            FlowState flowResult = Pull(unitsPumped, unitsToPump);
            if(IsProgress(flowResult))
            {
                flowResult = filterFn(unitsPumped, unitsPumped);
                if(IsProgress(flowResult))
                {
                    flowResult = Push(unitsPumped, unitsToPump);
                }
            }
            return flowResult;
        }
        else
        {
            FlowState flowResult = filterFn(unitsPumped, unitsPumped);
            if(IsProgress(flowResult))
            {
                flowResult = Push(unitsPumped, unitsToPump);
                if(IsProgress(flowResult))
                {
                    flowResult = Pull(unitsPumped, unitsToPump);
                }
            }
            return flowResult;
        }
    }

    FlowState Filter::ReadFilter(size_t& unitsProcessed, size_t unitsToProcess)
    {
        unitsProcessed = unitsToProcess;
        return FlowState::Ok;
    }

    FlowState Filter::WriteFilter(size_t& unitsProcessed, size_t unitsToProcess)
    {
        unitsProcessed = unitsToProcess;
        return FlowState::Ok;
    }

    const char* Filter::Name() const
    {
        return "Filter";
    }

}}//qor::pipeline
