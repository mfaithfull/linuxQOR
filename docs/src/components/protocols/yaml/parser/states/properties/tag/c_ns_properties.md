# c_ns_properties

One `c-ns-properties(n,c)` production: a tag and/or anchor property pair in
front of a node, in either order, separated by `s-separate(n,c)`. The pair
lands in `YamlEnv::m_props` for the following node state to claim.

## Contract

- Exactly one of the two orders is accepted: `&anchor` then optional tag, or
  `!tag` then optional anchor. A missing second property is fine; a token
  that is neither after a matched separator is a hard error (D7).
- The separator is probed, not consumed, by `ProbeSeparateToProperty`: it
  matches `s-separate(n,c)` only far enough to find the second property
  start (`!` or `&`). The inline branch needs a non-empty in-line white run;
  the cross-line branch walks comment/blank lines and then requires
  `s-flow-line-prefix(n)` - at least `n` leading spaces on the content line,
  measured before that line's white is consumed.
- The probe is read-only: it returns the view offset of the property start
  (0 = no match, SIZE_MAX = more data) and commits nothing; only the whole
  successful production commits.

## Decisions

- The separator probe lives TU-local (review 3.2 fix): the cross-line
  indent is measured with the `s_space` run at the line start before the
  line's `s_white` is consumed, so `s-flow-line-prefix(n)` works for every
  `n`, not just `n == 0`.
