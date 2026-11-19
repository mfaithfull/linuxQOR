// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PIPELINE_FILTER
#define QOR_PP_H_PIPELINE_FILTER

#include <functional>
#include "source.h"
#include "sink.h"

namespace qor{ namespace pipeline{

    class qor_pp_module_interface_gcc(QOR_PIPELINE) Filter : public Sink, public Source
    {
    public:

        qor_pp_module_interface(QOR_PIPELINE) Filter();
        qor_pp_module_interface(QOR_PIPELINE) virtual ~Filter();
        qor_pp_module_interface(QOR_PIPELINE) Filter(const Filter& src);
        qor_pp_module_interface(QOR_PIPELINE) Filter& operator = (const Filter& src);
        qor_pp_module_interface(QOR_PIPELINE) virtual void SetSink(Element* sink) override;
        qor_pp_module_interface(QOR_PIPELINE) virtual Element* GetSink() const override;
        qor_pp_module_interface(QOR_PIPELINE) virtual bool HasSink() override;
        qor_pp_module_interface(QOR_PIPELINE) virtual void SetSource(Element* source) override;
        qor_pp_module_interface(QOR_PIPELINE) virtual Element* GetSource() const override;
        qor_pp_module_interface(QOR_PIPELINE) virtual bool HasSource() override;
        qor_pp_module_interface(QOR_PIPELINE) virtual bool IsSource() override;
        qor_pp_module_interface(QOR_PIPELINE) virtual bool IsSink() override;
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState PumpSome(size_t& unitsPumped);
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState PumpSome(size_t& unitsPumped, size_t maxUnitsToPump);
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState Pump(size_t& unitsPumped, size_t unitsToPump);
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState Pump(size_t& unitsPumped, size_t unitsToPump, std::function<FlowState(size_t&, size_t)> filterFn);
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState ReadFilter(size_t& unitsProcessed, size_t unitsToProcess);
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState WriteFilter(size_t& unitsProcessed, size_t unitsToProcess);
        qor_pp_module_interface(QOR_PIPELINE) virtual const char* Name() const override;

    protected:
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState Read(size_t& numberOfUnitsRead, size_t numberOfUnitsToRead = 1) override;
        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState Write(size_t& unitsWritten, size_t unitstoWrite = 1 ) override;

    private:

        qor_pp_module_interface(QOR_PIPELINE) FlowState Pull(size_t& unitsRead, size_t unitsToRead) override;
        qor_pp_module_interface(QOR_PIPELINE) FlowState Push(size_t& unitsWritten, size_t unitsToWrite) override;

    };

}}//qor::pipeline

#endif//QOR_PP_H_PIPELINE_FILTER
