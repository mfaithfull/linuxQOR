# YAML Generator

The writing half of the YAML format, mirroring `parser/`. Generator states
(`qor::protocols::generator::yaml`) are `qor::components::generator::GeneratorState`
(`qor::workflow::State`) descendants that consume populated `model::yaml::*`
data and emit octets into the generator `Context` (`PutOctet()`) through a
`qor::components::generator::Generator` (`qor::workflow::Workflow`), compiled
into `qor_yaml` (which links `qor_generator`).

Fidelity is model-driven: the recorded `ScalarStyle`, `m_flow`, `m_explicitKey`,
`m_tag`/`m_anchor` and the document `%YAML` version + `---`/`...` markers are
re-emitted as parsed; block style is the default wherever the model does not
say flow. Indentation-sensitive output means states carry indent context down
the state stack.

Composite states push `ASCIIChar` sub-states onto the workflow stack to emit
the characters of a YAML production; the output is later pumped through a
pipeline `GeneratorSource` to a sink (e.g. `FileConnector`).

Production sketch (generation-oriented subset of the YAML grammar):

    stream    = document+
    document  = directives? markers? node
    node      = properties? (scalar / sequence / mapping / alias)
    scalar    = plain / single-quoted / double-quoted / literal / folded
    sequence  = flow ([ entry,* ]) / block (- entry lines)
    mapping   = flow ({ pair,* }) / block (key: value lines, or ? / : explicit)
