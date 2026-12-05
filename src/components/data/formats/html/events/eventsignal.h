// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/eventsignal.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTSIGNAL
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTSIGNAL

#include "src/configuration/configuration.h"

#include "src/framework/event/signals/signal.h"

#include "src/components/data/formats/html/events/event.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) EventSignal : public qor::SignalBase
    {
    public:
        qor_pp_signal_func fire(Event& event)
        {
            qor_pp_signal(fire, event);
        }
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTSIGNAL
