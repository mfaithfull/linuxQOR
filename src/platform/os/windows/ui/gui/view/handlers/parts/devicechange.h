// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/ui/gui/view/handlers/parts/devicechange.md

#ifndef QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_DEVICECHANGE
#define QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_DEVICECHANGE

#include "part.h"

namespace qor{ namespace platform { namespace win{ namespace gui{ namespace view{

		class qor_pp_module_interface(QOR_WINGUI) DeviceChangeHandler : public BaseWindowPartHandler
		{
		public:

			DeviceChangeHandler() = default;
			virtual ~DeviceChangeHandler() noexcept = default;
			virtual bool ProcessMessage(Window& Window, long long& lResult, unsigned int msg, unsigned long long wParam, long long lParam);
			virtual long long OnDeviceChange(Window& Window, unsigned long long wParam, long long lParam);
		};

}}}}}//qor::platform::win::gui::view

#endif//QOR_PP_H_WINDOWS_GUI_VIEW_HANDLER_BASEPARTS_DEVICECHANGE
