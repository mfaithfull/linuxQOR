// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/windows/i_m/messagebox.md

#include "src/configuration/configuration.h"

#include "messagebox.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

#undef MessageBox

namespace qor{ namespace platform { namespace win{
    
    MessageBox::MessageBox(ref_of<Window>::type window, const tstring& text, const tstring& caption, unsigned int type, unsigned long milliseconds)
    {                
        if(milliseconds == 0)
        {
            m_result = User32::MessageBoxT( (HWND)(window.IsNotNull() ? window->GetHandle().Use() : nullptr), text.c_str(), caption.c_str(), type);
        }
        else
        {
            unsigned short languageId = MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL);
            m_result = User32::MessageBoxTimeoutT((HWND)(window.IsNotNull() ? window->GetHandle().Use() : nullptr), text.c_str(), caption.c_str(), type, languageId, milliseconds);
        }
    }

    MessageBox::MessageBox(MsgBoxParams& params)
    {
        m_result = User32::MessageBoxIndirectT(reinterpret_cast<const LPMSGBOXPARAMS>(&params));
    }

    int MessageBox::Result()
    {
        return m_result;
    }

}}}//qor::platform::win
