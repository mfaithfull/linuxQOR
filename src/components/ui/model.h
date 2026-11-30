// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/ui/model.md


#ifndef QOR_PP_H_COMPONENTS_FRAMEWORK_UI_MODEL
#define QOR_PP_H_COMPONENTS_FRAMEWORK_UI_MODEL

#include "src/qor/property/property.h"
#include "src/framework/event/observer/observer.h"

//Semantic UI components representing observable state

namespace qor{ namespace components{

    class qor_pp_module_interface(QOR_UI) Model : public Property
    {
    public:

        Model(const PropertyName& name) : Property(name), m_observable(*this)
        {
        }

		Model(const PropertyName & name, const PropertyValue & value) : Property(name, value), m_observable(*this)
        {
        }

/*The thing a Widget is observing
Nothing - an empty space widget that has style but no substance
Percentage
Number
Currency
Other SI and derived unit values
Label
Sentence
Paragraph
Document
Tree
FileSystem
Devices
Dates & Times
Icon
Image
Scene
The various kinds of choices, made up of the kind of thing being chosen and the number of options
We'll need a Specific Model for the Application itself for the top level window/widget
*/
        Observable<Model> m_observable;
    };

}}//qor::components

#endif//QOR_PP_H_COMPONENTS_FRAMEWORK_UI_MODEL
