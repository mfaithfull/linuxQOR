// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/sequence/seq_space.md

#include "src/configuration/configuration.h"

#include "seq_space.h"
#include "../../wire.h"
#include "ns_l_compact_sequence.h"

namespace qor { namespace protocols { namespace yaml {

seq_space::seq_space(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &seq_space::Run);
}

seq_space::~seq_space() noexcept = default;

void seq_space::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Verifier over the frame: the caller's dispatch promised a block
        //sequence whose first entry sits at a column at or above n
        //(BLOCK-OUT) or n+1 (BLOCK-IN); the frame then pins to that column.
        size_t spaces = 0;
        const int scan = ScanIndent(e, spaces);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        const size_t col = e.PeekColumn(spaces);
        const size_t min = (m_ctx == EContext::BLOCK_OUT) ? m_n : m_n + 1;
        const int dash = scan == 0 ? -1 : DashShapeAt(e, spaces);
        if(scan == 0 || dash < 0)
        {
            if(scan == 0)
            {
                throw Serious("yaml grammar: seq-space ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(col < min || dash != 1)
        {
            throw Serious("yaml grammar: seq-space found no block sequence at the expected column");
        }
        e.Commit(spaces);
        m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, col);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
