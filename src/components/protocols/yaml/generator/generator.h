// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/generator.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_GENERATOR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_GENERATOR

namespace qor{ namespace protocols{ namespace generator{ namespace yaml{

    // The states that make up the YAML writing cluster. Each state is added as
    // it is implemented;
    class _null;
    class _true;
    class _false;
    class _string;
    class _number;
    class _blockscalar;
    class _value;
    class _sequence;
    class _mapping;
    class _properties;
    class _document;
    class _stream;

}}}}// namespace qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_GENERATOR
