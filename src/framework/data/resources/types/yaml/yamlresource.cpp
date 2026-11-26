// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/data/resources/types/yaml/yamlresource.md

#include "src/configuration/configuration.h"
#include "src/framework/io/filesystem/fileindex.h"
#include "src/framework/io/filesystem/folder.h"
#include "yamlresource.h"
#include "reader.h"
#include "src/components/io/pipeline/connectors/fileconnector/fileconnector.h"

namespace qor{ namespace framework{ namespace res {

    const char* YAML::s_yamlResourceType = "YAML resource type";

    const char* YAML::StaticType(){ return s_yamlResourceType;}

    const char* YAML::Type()
    {
        return s_yamlResourceType;
    }

    void YAML::Name()
    {
        std::string name = m_index.ToString();
        m_URI = "yaml://<ip-address>/" + name;
        Resource::Name();
    }

    void YAML::Locate()
    {
        //Read contents of file and parse
        YAMLReader reader;

        m_object = reader(
            qor::io::components::FileConnector(
                m_index,
                reader.Buffer(),
                qor::io::OpenFor::ReadOnly,
                qor::io::WithFlags::None
            )
        );
        if(m_object.IsNotNull())
        {
            Resource::Locate();
        }
        return;
    }

    void YAML::Claim()
    {
        //Claim the YAML object resulting from the parse
        Resource::Claim();
    }

    qor::ref_of<protocols::yaml::value>::type YAML::GetYAMLObject()
    {
        return m_object;
    }

}}}//qor::framework::res