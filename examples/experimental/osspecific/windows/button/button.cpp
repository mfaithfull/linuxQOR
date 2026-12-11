// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/platform/os/windows/app/exebootstrap/winqorexeboot.h"
#include "src/platform/os/windows/ui/widgets/factories/windowfactory.h"
#include "src/platform/os/windows/ui/gui/view/handlers/messagehandler.h"
#include "src/platform/os/windows/ui/gui/view/handlers/toplevel.h"
#include "src/platform/os/windows/ui/widgets/windows/i_m/messagebox.h"

using namespace qor;
using namespace qor::win;
using namespace qor::platform::win;
using namespace qor::platform::win::gui::view;
using namespace std;

int main()
{
    WindowFactory factory(GetInstance());
    MessageHandler messageHandler;

    auto windowClass =  factory.AddWindowClass(L"Main");
    auto handlerFac  =  new_ref<HandlerFactory<TopLevelWindowHandler>>();
                        factory.RegisterClass(windowClass, handlerFac);
    auto window =       factory.Create(windowClass, L"Button App");                        
    auto button =       factory.CreateButton(window->GetWindow(), L"OK!", BSDEFPUSHBUTTON, 0, 1, 1, 50, 60);
                        window->GetWindow()->GetHandler().AsRef<TopLevelWindowHandler>()
                        ->SetCommandCallback(button, Button::NClicked, [](Window& window, WindowController* ctrl)->bool
                        {
                            MessageBox(nullptr, L"Button clicked", L"Alert!", MBICONINFORMATION, 6500);
                            return true;
                        });
                        window->Show();

    return              messageHandler.MessageLoop();
}
