// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_FRAMEWORK_PIPELINE_IOSINK
#define QOR_PP_H_FRAMEWORK_PIPELINE_IOSINK

#include "src/framework/data/pipeline/sink.h"
#include "src/framework/data/pipeline/plug.h"

namespace qor{ namespace pipeline{

    class qor_pp_module_interface_gcc(QOR_PIPELINE) iosink_base : public Sink
    {
    public:

        qor_pp_module_interface(QOR_PIPELINE) iosink_base();
        qor_pp_module_interface(QOR_PIPELINE) virtual ~iosink_base();

        qor_pp_module_interface(QOR_PIPELINE) virtual FlowState Write(size_t& unitsWritten, size_t unitsToWrite = 1 ) override;
        qor_pp_module_interface(QOR_PIPELINE) virtual void SetPlug(Element* pPlug) override;
        qor_pp_module_interface(QOR_PIPELINE) virtual Element* GetPlug() const override;
        qor_pp_module_interface(QOR_PIPELINE) virtual bool HasPlug();
        qor_pp_module_interface(QOR_PIPELINE) virtual const char* Name() const override;

    protected:

        qor_pp_module_interface(QOR_PIPELINE) Plug* ActualPlug();
        qor_pp_module_interface(QOR_PIPELINE) void ReportPlugFailure(Element* plug);

        Element* m_plug;

    };

    template<class PlugType >
    class iosink : public iosink_base
    {
    public:

        iosink() : iosink_base(), m_Connector(nullptr){ }

        virtual ~iosink() = default;

        virtual void SetPlug(Element* pPlug)
        {
            iosink_base::SetPlug(pPlug);
            m_Connector = dynamic_cast<PlugType*>(m_plug);
            if(m_plug == nullptr)
            {
                //Wrong type of plug
            }
        }

        virtual Element* GetPlug() const
        {
            return m_Connector;
        }

    protected:

        PlugType* m_Connector;
    };

}}//qor::pipeline

#endif//QOR_PP_H_FRAMEWORK_PIPELINE_IOSINK
