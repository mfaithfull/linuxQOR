// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/interactive.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_INTERACTIVE

#include "rendered.h"
#include "interactive/focus.h"
#include "interactive/ncpointer.h"
#include "interactive/pointer.h"
#include "interactive/keyboardinput.h"
#include "interactive/draganddrop.h"
#include "interactive/ime.h"
#include "interactive/help.h"
#include "interactive/scroll.h"
#include "interactive/clipboard.h"
#include "interactive/parent.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

    class qor_pp_module_interface(QOR_WINGUI) InteractiveWindowHandler : public RenderedWindowHandler
    {
    public:

        InteractiveWindowHandler() = default;
        virtual ~InteractiveWindowHandler() noexcept = default;

        virtual bool ProcessMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
        bool HandleMessage(Window& window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);

        ref_of< FocusHandler >::type m_focus;
        ref_of< NCPointerHandler >::type m_ncPointer;
        ref_of< PointerHandler >::type m_pointer;
        ref_of< KeyboardHandler >::type m_keyboardInput;
        ref_of< DragAndDropHandler >::type m_dragAndDrop;
        ref_of< IMEHandler >::type m_IME;
        ref_of< HelpHandler >::type m_help;
        ref_of< ScrollHandler >::type m_scroll;
        ref_of< ClipboardHandler >::type m_clipboardOwner;
        ref_of< ParentHandler >::type m_parent;
    };

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_TOPLEVEL