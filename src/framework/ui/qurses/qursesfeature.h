// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/ui/qurses/qursesfeature.md

#ifndef QOR_PP_H_FRAMEWORK_UI_QURSES_QURSESFEATURE
#define QOR_PP_H_FRAMEWORK_UI_QURSES_QURSESFEATURE

#include "src/configuration/configuration.h"

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/factory/factory.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/factory/externalfactory.h"
#include "src/framework/app/role/ifeature.h"

namespace qor {

    bool qor_pp_module_interface(QOR_QURSES) ImplementsQurses();

    namespace ui {

        class qor_pp_module_interface(QOR_QURSES) Qurses : public app::IFeature
        {
        public:

            Qurses();
            ~Qurses() noexcept;
            Qurses(Qurses&& other) = delete;
            Qurses(const Qurses& other) = delete;
            Qurses& operator=(Qurses&& other) = delete;
            Qurses& operator=(const Qurses& other) = delete;

            virtual void Setup();
            virtual void Shutdown();

            virtual bool HasResize();
            virtual bool HasColor();
            virtual bool HasClipboard();
            virtual bool HasWide();
        };

    }//qor::ui

    qor_pp_declare_factory_of(ui::Qurses, ExternalFactory)
    constexpr GUID QursesGUID = {0xC78AD47A, 0xA77B, 0x420D, {0xB7, 0x68, 0xAB, 0x95, 0x2C, 0x86, 0x2B, 0x02}};
    qor_pp_declare_guid_of(ui::Qurses, QursesGUID);

}//qor

#endif//QOR_PP_H_FRAMEWORK_UI_QURSES_QURSESFEATURE