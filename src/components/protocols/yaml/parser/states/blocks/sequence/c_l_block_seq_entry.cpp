// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/sequence/c_l_block_seq_entry.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_l_block_seq_entry.h"

namespace qor { namespace protocols { namespace yaml {

c_l_block_seq_entry::c_l_block_seq_entry(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), BlockNodeChainBase(env, n, EContext::BLOCK_IN, 1, "block sequence entry")
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_l_block_seq_entry::~c_l_block_seq_entry() noexcept = default;

void c_l_block_seq_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-sequence-entry: the parent frame consumed the line's s-indent,
        //so the view front is the '-'; the env's dash probe enforces its
        //white/EOL/EOS lookahead (never an ns-char).
        const int dash = DashShapeAt(e, 0);
        if(dash < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(dash != 1)
        {
            throw Serious("yaml grammar: c-l-block-seq-entry expected a sequence entry '-'");
        }
        e.Commit(1);
        m_phase = 1;
        //The same-line probe consumes nothing: fall through (D3).
    }
    if(RunNodeChain(GetParser(), Workflow()))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The item node completed (attached through the frame's reused SeqItem
    //slot, D4); this entry owns no slot and never pops one.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
