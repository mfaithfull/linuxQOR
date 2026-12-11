// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/platform/os/windows/app/exebootstrap/winqorexeboot.h"
#include "src/platform/os/windows/ui/widgets/factories/windowfactory.h"
#include "src/platform/os/windows/ui/gui/view/handlers/messagehandler.h"
#include "src/platform/os/windows/ui/gui/view/handlers/toplevel.h"

using namespace qor;
using namespace qor::win;
using namespace qor::platform::win;
using namespace qor::platform::win::gui::view;
using namespace std;

int main()
{
    WindowFactory factory(GetInstance());
    MessageHandler messageHandler;

    auto windowClass =  factory.AddWindowClass(L"Minimal");
                        factory.RegisterClass(windowClass, new_ref<HandlerFactory<TopLevelWindowHandler>>());
    auto controller =   factory.Create(windowClass, L"Minimal Desktop Windows App");

                        controller->Show();
    return              messageHandler.MessageLoop();
}
