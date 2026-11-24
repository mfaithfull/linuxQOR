# This folder, docs/src, is the root of the low level code documentation tree

## Structure
Scoped folders of markdown files that parallel the stucture of the code under the workspace src folder
Documentation for src/platform/os/windows is found under docs/src/platform/os/windows
Documentation for a specific TU should be in a file matching it's name. To find docs specific to src/qor/flyers/error/errorbase.* look at docs/src/qor/flyers/error/errorbase.md

## Content
These documents are to express intent, design, usage and operational notes for class and function level constructs. Also to express ideas, guidance and understanding for specific, non module, scopes within the source tree such as Linux specific documentation within docs/src/platform/os/linux and items that apply to the entire src/framework subtree within docs/src/framework.

## Contracts
A document named for a TU records the contract of that TU: the invariants it maintains, what it guarantees to its callers, what it assumes of them, and the decisions behind both. A contract statement must survive a rewrite of the documented file. If reimplementing the file could make a statement here false, that statement describes the implementation rather than the contract and does not belong in this tree.

## Linking
The source file points here, not the reverse: a `// doc: docs/src/<path>/<name>.md` line sits after its license header. The link is added when a file is edited, so its absence means no contract has been recorded yet, not that the file has none. See `memory-bank/codingConventions.md` (## Comments).

## Restrictions
These documents must not contain code metrics. Line numbers, line counts and function counts are strictly forbidden. If the addition of a function to the documented file can invalidate a statement then that statement does not belong in these documents. No measurements, only explanation.