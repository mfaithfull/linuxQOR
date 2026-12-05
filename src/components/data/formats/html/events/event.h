// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/events/event.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENT

#include "src/configuration/configuration.h"

#include <string>

namespace qor { namespace data { namespace html {

    class EventTarget;

    enum class EventPhase
    {
        None,
        Capturing,
        AtTarget,
        Bubbling
    };

    class qor_pp_module_interface(QOR_HTML) Event
    {
    public:
        Event(const std::u32string& type, bool bubbles = false, bool cancelable = false)
            : d_type(type),
              d_target(nullptr),
              d_currentTarget(nullptr),
              d_phase(EventPhase::None),
              d_bubbles(bubbles),
              d_cancelable(cancelable),
              d_prevented(false),
              d_stopped(false),
              d_stoppedImmediate(false)
        {
        }

        const std::u32string& type() const { return d_type; }
        EventTarget* target() const { return d_target; }
        EventTarget* currentTarget() const { return d_currentTarget; }
        EventPhase eventPhase() const { return d_phase; }
        bool bubbles() const { return d_bubbles; }
        bool cancelable() const { return d_cancelable; }
        bool defaultPrevented() const { return d_prevented; }
        bool propagationStopped() const { return d_stopped; }
        bool immediatePropagationStopped() const { return d_stoppedImmediate; }

        void preventDefault()
        {
            if(d_cancelable) d_prevented = true;
        }

        void stopPropagation()
        {
            d_stopped = true;
        }

        void stopImmediatePropagation()
        {
            d_stopped = true;
            d_stoppedImmediate = true;
        }

    private:
        friend class EventTarget;
        friend class Node;

        void setTarget(EventTarget* target) { d_target = target; }
        void setCurrentTarget(EventTarget* currentTarget) { d_currentTarget = currentTarget; }
        void setPhase(EventPhase phase) { d_phase = phase; }

        std::u32string d_type;
        EventTarget* d_target;
        EventTarget* d_currentTarget;
        EventPhase d_phase;
        bool d_bubbles;
        bool d_cancelable;
        bool d_prevented;
        bool d_stopped;
        bool d_stoppedImmediate;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_EVENTS_EVENT
