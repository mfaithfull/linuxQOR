// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_FRAMEWORK_PIPELINE_IOSOURCE
#define QOR_PP_H_FRAMEWORK_PIPELINE_IOSOURCE

#include "src/framework/data/pipeline/source.h"
#include "src/framework/data/pipeline/plug.h"

namespace qor{ namespace pipeline{

    class qor_pp_module_interface_gcc(QOR_PIPELINE) iosource_base : public Source
    {
    public:

        qor_pp_module_interface(QOR_PIPELINE) iosource_base();
        qor_pp_module_interface(QOR_PIPELINE) virtual ~iosource_base();

        qor_pp_module_interface(QOR_PIPELINE) virtual void SetPlug(Element* pPlug) override;
        qor_pp_module_interface(QOR_PIPELINE) virtual Element* GetPlug() const override;
        qor_pp_module_interface(QOR_PIPELINE) virtual bool HasPlug();
        qor_pp_module_interface(QOR_PIPELINE) virtual const char* Name() const override;

    protected:

        qor_pp_module_interface(QOR_PIPELINE) virtual size_t ReadBytes(byte* space, size_t bytesToRead) override;
        qor_pp_module_interface(QOR_PIPELINE) Plug* ActualPlug();
        qor_pp_module_interface(QOR_PIPELINE) void ReportPlugFailure(Element* plug);

        Element* m_plug;

    };

    template<class PlugType >
    class iosource : public iosource_base
    {
    public:

        iosource() : iosource_base(), m_Connector(nullptr){ }

        inline virtual ~iosource() = default;

        virtual void SetPlug(Element* plug)
        {
            iosource_base::SetPlug(plug);
            m_Connector = dynamic_cast<PlugType*>(m_plug);
            if(m_plug == nullptr)
            {
                ReportPlugFailure(plug);
            }
        }

    protected:

        PlugType* m_Connector;
    };

}}//qor::pipeline

#endif//QOR_PP_H_FRAMEWORK_PIPELINE_IOSOURCE
