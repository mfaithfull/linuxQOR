// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/eventtarget.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTTARGET
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTTARGET

#include "src/configuration/configuration.h"

#include "src/framework/event/signals/signal.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) EventTarget : public qor::SignalBase
    {
    public:
        virtual ~EventTarget() = default;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTTARGET
