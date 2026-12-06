// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/eventtarget.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTTARGET
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTTARGET

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "src/framework/event/signals/signal.h"

#include "src/components/data/formats/html/events/event.h"
#include "src/components/data/formats/html/events/eventlistener.h"
#include "src/components/data/formats/html/events/eventsignal.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) EventTarget : public qor::SignalBase
    {
    public:
        virtual ~EventTarget() = default;

        void addEventListener(const std::u32string& type, EventListener* listener, bool capture = false);
        void removeEventListener(const std::u32string& type, EventListener* listener, bool capture = false);
        virtual bool dispatchEvent(Event& event);

    protected:
        EventSignal* signalFor(const std::u32string& type);
        EventSignal* findSignal(const std::u32string& type) const;

    private:
        class RegistrationSlot : public qor::SlotBase
        {
        public:
            RegistrationSlot(EventListener* listener, bool capture)
                : d_listener(listener), d_capture(capture) {}

            void onSlot(Event& event);

        private:
            EventListener* d_listener;
            bool d_capture;
        };

        struct Registration
        {
            EventListener* listener;
            std::u32string type;
            bool capture;
            std::unique_ptr<RegistrationSlot> slot;
        };

        std::unordered_map<std::u32string, std::unique_ptr<EventSignal>> d_signals;
        std::vector<Registration> d_registrations;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENTTARGET
