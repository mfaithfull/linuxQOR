// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/wire.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_WIRE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_WIRE

namespace qor { namespace protocols { namespace yaml {

    //Wires a state's Enter and Resume hooks to one member handler so the
    //ctor boilerplate collapses to WireRun(*this, &X::Run) (review 2.7).

    template<typename state_t, typename handler_t>
    void WireRun(state_t& state, void (handler_t::*handler)())
    {
        state_t* self = &state;
        state.Enter = [self, handler]() { (self->*handler)(); };
        state.Resume = [self, handler]() { (self->*handler)(); };
    }

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_WIRE
