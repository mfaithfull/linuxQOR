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

class EditBoxRenderingHandler : public RenderingHandler
{
public:

    virtual void OnSize(Window& window, unsigned long long wParam, long long lParam)
    {
        Rect rc;
        window.GetController()->GetClientRect(rc);
        auto layout = window.GetLayout();
        Size position { rc.m_left, rc.m_top };
        Size extent {rc.Width(), rc.Height()};
        layout->Place(position, extent);
    }
};

class EditBoxHandlerFactory : public HandlerFactory<TopLevelWindowHandler>
{
    virtual ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type Create()
    {
        auto handler = new_ref<TopLevelWindowHandler>();
        auto rendering = new_ref<EditBoxRenderingHandler>();
        handler->m_rendering = rendering;
/*
        handler->SetCommandCallback(edit1, Edit::NChange, [](Window& window, WindowController* ctrl)->bool
        {
            EditController* edit = dynamic_cast<EditController*>(ctrl);
            if(edit)
            {
                auto text = edit->GetText();
            }
            return true;
        });*/

        return handler;
    }
};

int main()
{
    WindowFactory factory(GetInstance());
    MessageHandler messageHandler;

    auto windowClass =  factory.AddWindowClass(L"Main");
                        factory.RegisterClass(windowClass, new_ref<EditBoxHandlerFactory>());
    auto window =       factory.Create(windowClass, L"Edit Box App");
    
    auto edit1 =        factory.CreateEdit(window->GetWindow(), Edit::SMultiline, 0, 1, 1, 100, 30);
    auto edit2 =        factory.CreateEdit(window->GetWindow(), Edit::SMultiline, 0, 1, 1, 100, 30);
    auto combo =        factory.CreateComboBox(window->GetWindow(), 0, 0, 1, 1, 100, 30);
                        
                        window->GetWindow()->GetHandler().AsRef<TopLevelWindowHandler>()->SetCommandCallback(edit1, Edit::NChange, [](Window& window, WindowController* ctrl)->bool
                                {
                                    EditController* edit = dynamic_cast<EditController*>(ctrl);
                                    if(edit)
                                    {
                                        auto text = edit->GetText();
                                    }
                                    return true;
                                });
                        window->Show();
    return              messageHandler.MessageLoop();
}
