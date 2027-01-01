
Survey complete. Evidence base: CMake hierarchy (91 qor_* targets, root CMakeLists.txt:129-131), 524 src dirs vs 187 purpose.md files, 1,985 // doc: links over 4,171 source files, docs/src tree, docs/wiki (103 module pages + 56 decisions + governance schema), and targeted probes into undocumented areas.

1. Documentation gaps
docs/src — structurally lopsided. The contract tree is deep where code was recently edited (YAML parser states ~200 pages, codepage tables 448 files, shaping 89, qurses 46) but nearly empty in the core:

src/macros: 0 of 22 files documented — yet the project brief calls macros "central".
src/framework: 144/549 linked. Missing entirely: app/ (application, role, host, workflow, argparse), event/ (signals, delegate, observer), parallel/ (thread, task, sync), data/pipeline, io/async. The framework's structural identity has no contract docs.
src/qor: 886/1156, but the missing ones are the load-bearing core: flyers/error|log|issue|interception (only locale documented), function (tef), memory/reference|allocators|injection, module, reflection, tdd/*, property (1 file).
src/components: 589/1389. Missing: data/parser, pipeline filters/sinks/sources, io/network/clients, ui/ widgets/layout/console.
The README's rule ("link added when a file is edited", docs/src/README.md:24) guarantees legacy untouched areas stay undocumented forever. A backfill sweep of the areas above is the highest-value doc work.
docs/structure.md is stale: it describes src/qor/assert|factory|instance|mock|profiling|reference|sync as top-level folders that no longer exist (now qor/tdd/*, qor/memory/reference, framework/parallel/sync).
docs/wiki — audit-grade but not developer-grade. The 103 module pages are excellent (falsifiable claims, judges — see docs/wiki/modules/qor_renderer.md) but they are defect censuses: they tell you what's broken, never how to use the module. There is no "how to build an Application from Roles/Features", no flyer-pattern page (docs/flyer.md is an orphan essay outside the wiki system), no pipeline/role/workflow/host-lifecycle concept pages — concepts/ holds only 5 libguarded/RCU community pages. Platform targets (winqor_*, linqor_*, ~40 libs in FEATURES.md) have zero wiki pages.

purpose.md files. 187 exist for 524 dirs; LAYOUT.md:28 says "every folder should contain a purpose.md". Quality varies from stubs ("contains the QOR source code", src/purpose.md:1) to good self-describing ones (src/framework/purpose.md, src/qor/purpose.md).

Top-level docs are stale or contradictory.

README.md: typos ("becuse", "terminonolgy"), broken CHANGES link (github/com), no quickstart, no link to tutorial/wiki/examples.
STATUS.md last entry 29/07/2026 — five months behind the wiki's Nov/Dec 2026 decisions.
FEATURES.md (27/07/2026) contradicts the wiki audit: qor_randomsource "Stable" vs wiki's "constant byte stream that never ends"; qor_logaggregator "Stable" vs wiki's unlocked-file-write/shared-bool defects; qor_json "No writing" vs qor_jsondata's 11 generator states.
CHANGES.md is 5 lines; BUILDING.md says CMake 3.10 while CMakeLists.txt:1 requires 3.20, and never states required ANGLE/OpenSSL versions (3rdparty/ blobs are unpinned).
No Doxygen/API reference anywhere; no user tutorial beyond the aspirational docs/tutorial.md.
2. Functional gaps vs industry frameworks
Strengths to protect (genuinely differentiated): the YAML 1.2 parser+generator (13.3k lines), SGML/XML/HTML5+CSS+selector stack, the Unicode/UCD/bidi/UAX-29/OpenType-shaping stack (ICU/harfbuzz territory), the pipeline model, the flyer pattern, and the module/host registry. Don't rebuild these; deepen them.

Gaps, roughly by leverage:

Async/runtime: qor_asyncioservice has no cancellation (FEATURES.md:163 admits it); tasks are cppcoro adaptations with no structured-concurrency guarantees, no timer service, no signal handling. Boost.Asio/oneTBB/std::execution all provide these. qor_sync is self-described as "a zoo" (FEATURES.md:88).
Observability: logging has recorded thread-safety defects; no structured logging, no metrics/tracing at all — despite KEY_CONCEPTS.md naming metrics a goal. spdlog/fmt/OpenTelemetry set the bar.
Testing infrastructure: yaffut/hippomocks forks with no ctest integration (D8), no parameterized tests, no sanitizers in cmake/flags.cmake, no coverage gate in CI, Ubuntu-only CI. GoogleTest/Catch2 + ASan/UBSan + ctest is table stakes for a "testable across compilers" project.
Packaging: no install()/export() anywhere — consumers can't find_package(QOR); sdk/ aggregation headers are the only surface. No vcpkg/conan manifest, no release process for the announced 0.5.
UI: the acknowledged weakest area — desktop Run() returns EXIT_FAILURE, canvas null-derefs, widget layer unreachable, TUI/GUI integration "largely missing" (FEATURES.md:42-43). Qt/Ratatui/Dear ImGui define expectations; the scene-template idea has no design doc.
Networking/serialization: HTTP/1.1 only (no WebSocket, no HTTP/2, no httpclient pooling/retry); JSON-RPC only (no gRPC/protobuf/MessagePack/FlatBuffers); qor_serialize has recorded off-by-one defects.
Missing fundamentals: no date/time library at all (chrono probes found only incidental uses), no app settings/preferences API, no i18n message catalogs (only a thread-locale wrapper), no file watching/atomic writes/memory-mapped files.
Error channel: flyer/exception model vs the industry's std::expected/outcome trend — worth an interop layer, not a replacement.
3. Black-boxed third-party libraries
CREDITS.md lists origins but never assesses what each provides or what the adaptation changed. The wiki covers six (ThorVG, cppcoro, FTXUI, cs_signal, magic_func, stb_image) as defect audits; the rest are unassessed:

ThorVG (qor_renderer, 27.7k lines): wiki proves the image-loader factory is compiled out (config.h never included) — the vendored library's headline capability is dead code with no decision record.
cppcoro (qor_task/taskengine): no page records which cppcoro features (sync_wait, channel, task_group) were kept or dropped.
pfr (reflection), OpenSSL (surface = SecureSocket only?), ANGLE/glad (unpinned binary blobs in 3rdparty/, no version doc), BS::thread_pool, FancyArgumentParser, Yaffut/HippoMocks: no capability assessments at all.
cs_libguarded is the one exception done well (docs/wiki/concepts/ has contract-level pages).
Recommended priorities: (a) backfill // doc: contracts for macros/framework-core/qor-core; (b) add wiki concept pages for the five signature patterns (flyer, pipeline, role/feature, workflow, module/host); (c) write one dependency-assessment doc replacing CREDITS' list-with-no-analysis; (d) refresh README/STATUS/FEATURES against the wiki audit — the wiki now knows more than the public docs; (e) pick two functional gaps (cancellation + sanitizers/ctest is the cheapest high-value pair) for the 0.5 push.