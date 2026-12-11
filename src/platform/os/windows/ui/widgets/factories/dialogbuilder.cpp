// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/widgets/factories/dialogbuilder.md

#include "src/configuration/configuration.h"

#include "dialogbuilder.h"
#include "src/platform/os/windows/common/stringconv.h"
#include "src/platform/os/windows/ui/gui/perthread.h"

#include "src/platform/os/windows/api_layer/user/user32.h"

using namespace qor::win::api;

namespace qor{ namespace platform { namespace win{

    DialogItemViewModel::DialogItemViewModel(short x, short y, short width, short height, unsigned long style, unsigned long exStyle, unsigned short id) :
        m_xPos(x), m_yPos(y), m_width(width), m_height(height), m_style(style), m_ExStyle(exStyle), m_id(id)
    {
    }

    StaticDialogItemViewModel::StaticDialogItemViewModel(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle, unsigned short id, unsigned short creationData) : DialogItemViewModel(x, y, width, height, style, exStyle, id),
        m_message(message), m_creationData(creationData)
    {        
    }

    ButtonDialogItemViewModel::ButtonDialogItemViewModel(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle, unsigned short id, unsigned short creationData) : DialogItemViewModel(x, y, width, height, style, exStyle, id),
        m_message(message), m_creationData(creationData)
    {
    }

    unsigned int DialogBuilder::AddStatic(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle, unsigned short id, unsigned short creationData)
    {
        if(id == 0)
        {
            auto perThread = new_ref<PerThread>();
            id = perThread->NextResourceId();
        }

        m_items.push_back(new_ref<StaticDialogItemViewModel>(message, x, y, width, height, style, exStyle, id, creationData));
        return id;
    }

    unsigned int DialogBuilder::AddButton(const std::wstring& message, short x, short y, short width, short height, unsigned long style, unsigned long exStyle, unsigned short id, unsigned short creationData)
    {
        if(id == 0)
        {
            auto perThread = new_ref<PerThread>();
            id = perThread->NextResourceId();
        }
        m_items.push_back(new_ref<ButtonDialogItemViewModel>(message, x, y, width, height, style, exStyle, id, creationData));
        return id;
    }

}}}//qor::platform::win

