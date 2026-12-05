// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/eventlistener.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTLISTENER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTLISTENER

#include "src/configuration/configuration.h"

#include "src/framework/event/signals/slotbase.h"

#include "src/components/data/formats/html/events/event.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) EventListener : public qor::SlotBase
    {
    public:
        virtual ~EventListener() = default;

        virtual void handleEvent(Event& event) = 0;

        bool capture() const { return d_capture; }

        void onSlot(Event& event);

    protected:
        friend class EventTarget;

        bool d_capture = false;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTLISTENER
