// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/resources/types/yaml/yamlresource.md

#ifndef QOR_PP_H_FRAMEWORK_RESOURCES_YAMLRESOURCE
#define QOR_PP_H_FRAMEWORK_RESOURCES_YAMLRESOURCE

#include <string>

#include "../fileresource.h"
#include "src/components/protocols/yaml/parser/states/value.h"

namespace qor{ namespace framework{ namespace res {

    class qor_pp_module_interface(QOR_RESOURCES) YAML : public Resource
    {
    public:

        static const char* StaticType();

        YAML(ResourceManager* manager, const io::filesystem::Index& index, Resource* batchKey = nullptr) : Resource(manager, batchKey), m_index(index)
        {
            Name();
        }

        virtual ~YAML() = default;

        virtual const char* Type();
        virtual void Name();
        virtual void Locate();
        virtual void Claim();

        ref_of<protocols::yaml::value>::type GetYAMLObject();

    protected:

        const io::filesystem::Index m_index;
        ref_of<protocols::yaml::value>::type m_object;

    private:
        static const char* s_yamlResourceType;

    };

}}}//qor::framework::res

#endif//QOR_PP_H_FRAMEWORK_RESOURCES_YAMLRESOURCE