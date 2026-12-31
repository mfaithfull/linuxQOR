---
Type: Tool
Scripts:
  - File: tools/qurses-conformance/conform.ps1
    Usage: "-Dest <path> [-ModuleTok <tok>] [-GuardPrefix <prefix>] [-DocPrefix <prefix>] [-OpenNew <ns>] [-CloseNew <ns>] [-UsingReplace <dirs[]>] [-SkipFiles <files[]>]"
    Output: "in-place edits to the source files under -Dest; prints 'processed N files'"
---

# qurses-conformance

## What it does

Applies the QOR conformance pass to a directory of ported qurses source files (.cpp and .h). The
pass prepends the QOR license header and `// doc:` link comment, renames include guards to the
`QOR_PP_H_` form, inserts `configuration.h` as the first include in .cpp files, replaces
`QURSES_API` with the module token, re-homes the `qurses` namespace to a target namespace, removes
`PDC_LOG` call sites and `#ifdef XCURSES` regions, and replaces `using namespace qurses;` directives
with a caller-supplied list. The script is parameterised so the same pass serves the core module
(`qor_qurses`), the Windows backend (`winqor_qurses`), and the X11 backend (`linqor_qurses`).

## Contract

Required:

- `-Dest` — the directory containing the source files to conform (recursively scanned for *.cpp and
  *.h).

Optional (defaults shown):

- `-ModuleTok` — the token replacing `QURSES_API`. Default: `qor_pp_module_interface(QOR_QURSES)`.
- `-GuardPrefix` — the prefix for new include guards. Default: `QOR_PP_H_FRAMEWORK_UI_QURSES`.
- `-DocPrefix` — the path prefix for `// doc:` link comments. Default: `docs/src/framework/ui/qurses/`.
- `-OpenNew` — the namespace opening that replaces `namespace qurses {`. Default:
  `namespace qor { namespace ui { namespace qurses {`.
- `-CloseNew` — the namespace closing that replaces the matching `}`. Default: `}}}//qor::ui::qurses`.
- `-UsingReplace` — an array of directives replacing each `using namespace qurses;` line. Default:
  empty (the line is removed). For the backends, pass both the core namespace and the backend's own
  namespace (e.g. `@("using namespace qor::ui::qurses;", "using namespace qor::ui::lin::x::qurses;")`).
- `-SkipFiles` — an array of file names (relative to `-Dest`) to skip. Used for C files that cannot
  include the C++ `configuration.h` header (e.g. `scrlbox.c`).

The script edits files in place and prints `processed N files`. It does not write a report file;
verification is done by a separate census tool (`tools/port-census/port-census.ps1`).

## Provenance

The script was promoted from `tmp/` after the qor_qurses conformance pass. The wincon and X11 legs
parameterised the same script rather than cloning it. Known gaps:

- The old-guard derivation assumes `QURSES_<FILENAME>_H` but some headers carried an extra folder
  prefix (e.g. `QURSES_X11_PDCX11_H`); those guards were fixed manually.
- The namespace re-home tracks brace depth but does not handle nested namespaces or namespaces
  opened inside conditional compilation blocks; the backend files were simple enough that this did
  not arise.