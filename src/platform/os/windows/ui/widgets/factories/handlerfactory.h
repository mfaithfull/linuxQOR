// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/handlerfactory.md

#ifndef QOR_PP_H_WINDOWS_GUI_HANDLERFACTORY
#define QOR_PP_H_WINDOWS_GUI_HANDLERFACTORY

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/reference/newref.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "windowclassregistration.h"
#include "src/platform/os/windows/ui/gui/window.h"
#include "src/platform/os/windows/ui/gui/view/handlers/abstractwindowhandler.h"

namespace qor{ namespace platform { namespace win{ 
    
    class AbstractHandlerFactory
    {
    public:

        AbstractHandlerFactory() = default;
        virtual ~AbstractHandlerFactory() = default;

        virtual ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type Create() = 0;

    };

    template< class T >
    class HandlerFactory : public AbstractHandlerFactory
    {
    public:

        HandlerFactory() = default;
        virtual ~HandlerFactory() = default;

        virtual ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type Create()
        {
            return new_ref< T >();
        }

    };

}}}//qor::platform::win

#endif//QOR_PP_H_WINDOWS_GUI_WINDOWFACTORY