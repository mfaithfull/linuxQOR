# Possible OTEL support

Status: speculative design note, not a plan tree (cf. `PossibleProtocols.md` precedent). Trigger: `docs/assessment_jan_2027.md` §2 — "no structured logging, no metrics/tracing at all".

Route: three flyer-shaped signals (logs, traces, metrics) feeding one export service (`otel_service`) that batches and POSTs OTLP/HTTP. OTLP has a standard JSON encoding, so no protobuf dependency; the HTTP/1.1 client and TLS path already exist (assessment §2; `PossibleProtocols.md`).

## 1. Structured logs — first, cheapest

- Derive `LogHandler` (`src/components/qor/loghandler/loghandler.h`) and override `MessageText` (loghandler.h:36) to emit JSON instead of prose (base impl, loghandler.cpp:50-54).
- `forward(std::string)` (loghandler.h:41) already carries one string; if that string is JSON, `otel_service` consumes it with no additional per-call data.
- Caveats:
  - Timestamp: `when` is `high_resolution_clock` (steady, non-epoch; when.h:24). OTLP `TimeUnixNano` needs Unix epoch — capture a steady→system offset at startup, or capture `system_clock` in `When`.
  - Structure: `where` arrives pre-flattened by `WhereText` (loghandler.cpp:106). For discrete `code.filepath` / `code.function` / `code.line` / `thread.name` attributes, override `WhereText` (loghandler.h:33) or `Handle` too.
  - Severity: static map from `Level` (level.h:12-19) to OTel `SeverityNumber` (Debug→DEBUG, Informative→INFO, Important→WARN, Impactful→ERROR, Imperative→FATAL).
  - Resource attributes (`service.name`, `service.version`) are handler-level config members, not per-record state.

## 2. Tracing — built on FunctionContext

- Each `FunctionContext` (stack object at function entry via `qor_pp_fcontext` / `qor_pp_ofcontext`, functioncontext.h:20-23) gets a SpanId on construction and registers it with a Trace Flyer. Parent-child follows the existing context chain (`RegisterFunctionContext` / `UnregisterFunctionContext`, functioncontext.cpp:64-82 and 119-133).
- Trace Flyer carries TraceFlags (sampling) and span data; a TraceHandler Flyer formats and forwards to `otel_service`, mirroring `IssueHandler<log::Log>` dispatch (log.cpp:48-55).
- Log correlation: `log::Log` already captures the current FunctionContext at construction (log.cpp:15-19), so stamping TraceId/SpanId onto the log record is a natural addition — this is what makes logs correlate with traces.
- Open issues:
  - Granularity/volume: every instrumented function is a span candidate. Gate on TraceFlags sampling or the existing `Trace()` toggle (functioncontext.h:50-57), or spans explode.
  - Async boundaries: FunctionContext is thread-local (`CurrentThread`); spans will not cross cppcoro task hops without explicit context capture — related to the assessment's async gaps (no cancellation, no timer service).

## 3. Metrics — different shape

- Metrics Flyer with registered instruments (counter / gauge / histogram); explicit update calls at measurement sites; the flyer formats and exports, possibly on a timed basis.
- No timer service exists (assessment §2). `otel_service` can run an export loop thread like `LogAggregatorService`'s `m_thread` (logaggregator.h:50).
- Thread safety: instruments are updated from many threads. The wiki's logaggregator defects (unlocked file-write / shared bool, per FEATURES.md vs wiki audit) are the anti-pattern to avoid — use atomics or a lock.

## 4. otel_service — export backend

- Model on `LogAggregatorService`: `app::IFeature` with `Setup`/`Shutdown` and an owning thread (logaggregator.h:29-53), plus the GUID/instancer/factory registration pattern (logaggregator.h:56-59).
- Batches log JSON (from `forward`), trace records, and metric snapshots; POSTs to an OTLP/HTTP endpoint; TLS via the existing TlsConfig path.
- Do not reuse the logaggregator unlocked-write path.

## Verdict

Plausible as a staged route:

1. Logs via `MessageText`/`WhereText` overrides plus `otel_service` — no new core state beyond the clock offset.
2. Tracing on FunctionContext — hardest part is span granularity and async propagation.
3. Metrics — register/update/export loop; the flyer pattern absorbs all three signals without touching the Issue/What/Where/When core, except for the SpanId addition and the epoch fix.