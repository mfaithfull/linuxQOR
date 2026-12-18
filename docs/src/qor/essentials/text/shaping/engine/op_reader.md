# engine/op_reader contract

The op-list reader, extracted verbatim from qor_textshaping.h (plan
Step C). It pulls the next shaping operation off the scratchpad's op list and
is the cursor the cluster shaper and the main shaping loop advance through each
config's op sequence. Every symbol is file-internal, not part of the exported
interface (plan Step F).

- `kbts__ReadOp`: reads the next op from `Scratchpad->Config->OpList` into
  `Scratchpad->OpKind`, advancing `Scratchpad->Ip`, and returns whether the op
  is not the `End` sentinel. It folds the
  `KBTS__OP_KIND_GSUB_FEATURES_WITH_USER` stage op into
  `KBTS__OP_KIND_GSUB_FEATURES` and counts feature-stage reads
  (`Scratchpad->FeatureStagesRead`), so callers see one canonical GSUB-features
  kind. Returns false when the op list is exhausted or the config is absent.

The block depends on content above the extraction point: the op kinds, op lists
and feature-stage layout from engine/pipeline.h, the shape scratchpad and shape
config types from core/types.h, and the instrumentation macros
(`KBTS_INSTRUMENT_FUNCTION_BEGIN`/`_END`) from core/macros.h. It is included at
its extraction point in qor_textshaping.h and must keep compiling.