# pushfront contract

The lazy form `push_front<Input, C>` (default `listify`) prepends `Input` to a
pack and applies `C` to the result.

The eager form `eager::push_front<Elem, List>` prepends `Elem` to an
`mpl::list`. Unlike the back-pushing form, a non-list input is not silently
degraded: it has no fallback and fails to compile. This asymmetry is
intentional — pushing to the front is the conventional, cheap direction for
building lists, so an invalid input is an error rather than a silent loss.