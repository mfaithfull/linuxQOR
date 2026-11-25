// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/folded/l_folded_content.md

#include "src/configuration/configuration.h"

#include "l_folded_content.h"
#include "../../../wire.h"
#include "../lines/l_nb_diff_lines.h"
#include "../../../../charclass.h"
#include "../chomped/b_chomped_last.h"
#include "../chomped/l_chomped_empty.h"

namespace qor { namespace protocols { namespace yaml {

l_folded_content::l_folded_content(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    WireRun(*this, &l_folded_content::Run);
}

l_folded_content::~l_folded_content() noexcept = default;

void l_folded_content::Run()
{
    YamlEnv& e = *m_env;
    const EChomp mode = ChompMode(e);
    if(m_phase == 0)
    {
        //The optional text group is present only when a first
        //l-nb-same-lines group is provable past the leading blank lines
        //and the auto-detected content indent.
        const int start = ScanContentStart(e, m_n, 0);
        if(start == -1)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(start >= 0)
        {
            const size_t o = static_cast<size_t>(start);
            const int nb = ColumnShapeAt(e, m_n, o, &charclass::nb_char);
            if(nb < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(nb > 0)
            {
                m_child = new_ref<l_nb_diff_lines>(GetParser(), m_env, m_n, &m_text);
                m_phase = 1;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 2;    //the whole group is absent
    }
    if(m_phase == 1)
    {
        m_child = new_ref<b_chomped_last>(GetParser(), m_env, mode, &m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_child = new_ref<l_chomped_empty>(GetParser(), m_env, m_n, mode, &m_text);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the open container; the container is not popped (D4).
    FinalizeStringNode(e, m_text, model::yaml::ScalarStyle::folded);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
