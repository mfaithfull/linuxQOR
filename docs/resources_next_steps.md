# qor_resources — current state and next steps

Scope: `src/framework/data/resources`. Goal of this note: record what the
prototype actually does today, and lay out the path to the first real
deliverable — **JSON and YAML objects, derived from files, handed to
applications** through the hub. No code changes are made here; this is design
analysis. Every `// doc:` link added to the sources points at a contract file
that does not yet exist; the per-file behaviour summarised below is the raw
material those contract docs should be written from.

---

## 1. What is implemented today

### The spine: ResourceManager / Resource / ResourceHub

- **`ResourceManager`** (`manager.{h,cpp}`) is an asynchronous base. It is a
  `SlotBase` with a single worker loop (`Run()`) driven by a `std::deque` of
  `PendingSlot` plus a `condition_variable`. `queueSlot()` enqueues a queued
  signal invocation and notifies; `Start()` posts `Run()` onto the application's
  `ThreadPool`. `ReceiveResourceUpdate(res, status)` fans a status out to the
  five virtuals `OnNamed/OnLocated/OnClaimed/OnAvailable/OnRemoved`. The
  `AddPath/AddFile/AddJSON/AddFont` virtuals are **empty in the base** — they
  exist so `Resource` subclasses can call back into a manager without naming
  `ResourceHub`; the real implementations live in `ResourceHub`.

- **`Resource`** (`resource.{h,cpp}`) is a `SignalBase`. It carries
  `m_status`, `m_URI`, `m_manager`, `m_batchKey`. The lifecycle methods
  `Name()`, `Locate()`, `Claim()` each set the status and emit the
  `StatusEvent` signal, which the constructor connects to
  `ResourceManager::ReceiveResourceUpdate` with `QueuedConnection`. Subclasses
  override `Name/Locate/Claim`, do their work, then call the base to advance the
  status.

- **`ResourceHub`** (`resourcehub.{h,cpp}`) is the concrete
  `app::IFeature + ResourceManager`. `Add*` simply `new`s the typed resource.
  It keeps four per-type maps keyed by URI (`m_paths`, `m_files`, `m_json`,
  `m_fonts`) and a parallel set of subscription vectors (by-path and by-type,
  one per status). `OnNamed` calls `AdoptResource` (a hardcoded if/else chain on
  the four known `StaticType()`s) to file the resource into the right map, then
  notifies the matching subscribers. `OnRemoved` notifies and `DisposeResource`
  deletes.

- **`Claimer<ResourceType>`** (`claimer.h`) is the synchronous front door. It
  subscribes all-by-path, then in its callback (running on a pool thread) drives
  the lifecycle itself — `Locate()` on `Named`, `Claim()` on `Located` — and on
  `Claimed` captures the typed pointer and signals a `condition_variable` that
  `WaitForResource()` blocks on.

### The resource types

- **`res::Path`** (`types/pathresource.*`): `Name()` builds
  `path://<ip_address>/<path>` (host is a literal placeholder). `Locate()`
  checks existence. `Claim()` posts a folder-enumeration task to the pool that
  calls `manager->AddPath`/`AddFile` per entry, wrapped in `BeginBatch`/
  `EndBatch`. File-system monitoring is an empty stub.

- **`res::File`** (`types/fileresource.*`): `Name()` builds
  `file://<ip-address>/<name>`. `Locate()` checks existence. `Claim()` calls
  `GetContentGuess()` — a **file-extension heuristic** (`.txt`/`.ttf`/`.json`) —
  and dispatches to `AddJSON`/`AddFont`. The `bitmap` branch is empty. This is
  the classification seam.

- **`res::JSON`** (`types/json/jsonresource.*`, `types/json/reader.h`):
  `Name()` builds `json://<ip-address>/<name>`. `Locate()` **reads and parses
  the file** through `JSONReader` (a `Pipeline` of `FileConnector` →
  `ParserSink<data::parser::json::object>`, then `FinalParse()` + `PopNode()`)
  and stores `m_object`; if non-null it calls `Resource::Locate()`. `Claim()`
  does nothing beyond the base. `GetObject()` returns the parsed
  `ref_of<data::model::json::Object>`.

- **`res::Font`** (`types/font/*`): the most complete "model" example.
  `Locate()` reads the designator magic (`TTFReader::ReadDesignator`) to
  classify `FontType`; `Claim()` fully parses via `TTFReader` into a
  `TTFObject`; `GetObject()` returns it. (The full TTF parse is itself
  incomplete — `TTFReader::operator()` currently returns an empty ref.)

- **`image/`** is a **separate `qor_image` sub-library** (an `Image` pixel
  buffer + an `ImageSink` pipeline sink). It is **not** a resource type: there is
  no `res::Image`, no `AddImage`, and it is not wired into the lifecycle.

### Supporting pieces that exist but are not wired

- **`container.h`** (`AnyResourceContainer`, `Container<T>`, `ByTypeContainer`)
  is a generic by-type registry. `ResourceHub` declares a `ByTypeContainer
  m_containers` member but **never uses it** — `AdoptResource`/`DisposeResource`
  use the hardcoded if/else instead. It is aspirational, not live.

---

## 2. Gaps that block "JSON/YAML objects to applications"

1. **The lifecycle never reaches `Available`.** `Resource` has no method that
   sets `Available` and emits it. JSON publishes its model at **`Locate`** and
   then emits `Claimed`; Font publishes at `Claim`. The documented
   `Named→Located→Claimed→Available` ladder is not actually driven to its top
   rung by any type, and `Claimer` waits on `Claimed`, not `Available`.

2. **Classification is by extension, not content.** `GetContentGuess()` only
   knows `.txt/.ttf/.json`. `qor_mime` (`src/framework/data/mime`) already
   recognises JSON and YAML (and PNG/JPEG/GIF/PDF/ZIP) **from the leading
   octets** and is not used anywhere in the resources tree. There is **no YAML
   resource type and no `AddYAML`** at all.

3. **URI identity is per-type and the host is a placeholder.** The same file
   discovered under a `Path` becomes a `res::File` with a `file://` URI; its
   `Claim()` then spawns a *separate* `res::JSON` with a `json://` URI. Two
   resources, two URIs, no link between them. `<ip-address>`/`<ip_address>` are
   literal strings. A subscriber cannot reliably say "the JSON at this path."

4. **No polymorphic model seam.** The product is reached by downcasting
   `Resource*` to `res::JSON`/`res::Font` and calling a type-specific
   `GetObject()` that returns a different model type each time. An application
   that asked for "the config at path X" must already know the concrete type and
   its model type.

5. **Lifetime is raw-pointer.** Resources are `new`ed into raw-pointer maps;
   `Claimer` hands back a raw `ResourceType*` that dangles if the resource is
   later `Removed`. The model refs (`ref_of`) are ref-counted, but the path to
   them is not.

6. **The type registry is not pluggable.** Adding YAML means editing
   `AdoptResource`, `DisposeResource`, the maps, and `OnNamed` — the opposite of
   the "plug more types into the hub" intent written into `resourcehub.h`.

7. **No failure path.** `Locate()` on a missing file logs `continuable` but does
   **not** advance status or notify; the resource sits in `Named` forever and
   `Claimer::WaitForResource` blocks forever. A parse failure is
   indistinguishable from a missing file because JSON parses inside `Locate()`.

---

## 3. Next steps (ordered)

The spine must be fixed before more types are bolted on, otherwise every new
type re-implements the same broken ladder.

### Step 0 — Fix the lifecycle contract (the spine)
- Add a `Resource` transition that sets and emits **`Available`**, and decide
  which rung each type produces its model at. Recommended mapping, consistent
  with the comments in `resourcehub.h`:
  - `Located` = exists + cheap classification (magic/mime only),
  - `Claimed` = acquired/locked,
  - `Available` = model parsed and published.
- **Move JSON parsing out of `Locate()` and into `Claim()`** so JSON matches
  Font and the documented model, and so a parse failure is separable from a
  missing file.
- Add a **`Failed`/`Invalid`** status (or a terminal `Removed` with an error
  reason) so a missing or unparsable file notifies instead of hanging.
- Make **`Claimer` wait on `Available`**, not `Claimed`.

### Step 1 — Make the model a first-class, polymorphic product
- Give `Resource` a common accessor (e.g. a type-erased `GetModel()` returning a
  `ref_of<...>`, or a `ModelResource` intermediate with a typed `GetObject()`) so
  a subscriber that asked for "JSON at path X" receives a
  `ref_of<data::model::json::Object>` **without** downcasting to `res::JSON`.
- Hand out **ref-counted handles** (`ref_of`) for both the resource and its
  model so the product outlives the `Resource` and cannot dangle on `Removed`.

### Step 2 — Replace extension guessing with `qor_mime`
- In `res::File::Claim()` (or a shared classifier), run the file's leading bytes
  through `MIMERecognizerFilter` and map `MIMEType` → the right `Add*`:
  `JSON→AddJSON`, `YAML→AddYAML`, `PNG/JPEG/GIF→AddImage`, font magics→`AddFont`.
  Keep the extension only as a tie-breaker.
- This composes naturally: the recognizer is a **non-consuming pipeline filter**,
  so the same pipeline that parses can classify —
  `FileConnector → MIMERecognizerFilter → ParserSink<…>`. Read the type back with
  `GetDetectedType()`/`GetTypeName()` after the window is full. This is exactly
  the seam the MIME module was built to serve.

### Step 3 — Add the YAML resource type (mirror JSON)
- `types/yaml/yamlresource.{h,cpp}` + `types/yaml/reader.h`. The YAML parser's
  root state is `protocols::yaml::value` (`parser/states/value.h`); it drives a
  full `l-yaml-stream` and emits a `DocumentNode` (a `NodeAdapter` over
  `model::yaml::Document`) onto the parser's node stack — the **same**
  `ParserSink<TopState>` + `FinalParse()` + `PopNode()` pattern `JSONReader`
  uses. So `YAMLReader = ParserSink<protocols::yaml::value>` and
  `GetObject()` returns `ref_of<model::yaml::Document>`.
- Note YAML is **multi-document**: one file can yield several `Document`s, unlike
  JSON's single top-level object. Decide whether a YAML resource exposes the
  first document, a list of documents, or the whole `Stream`.
- Add `ResourceHub::AddYAML`, a `m_yaml` map, `StaticType()`, and registration in
  the adopt/dispose path.
- CMake: add `types/yaml/yamlresource.cpp` to `qor_resources` and link
  **`qor_yaml`** (currently not linked).

### Step 4 — Make the type registry pluggable (retire the if/else)
- Wire the already-present `ByTypeContainer` into `AdoptResource`/
  `DisposeResource`: each type registers a `Container<T>` plus a factory keyed by
  its `StaticType()` at module init (the `TypeRegEntry` pattern in
  `qor_resources.cpp`). After this, adding YAML/image is **registration**, not
  editing the hub. This is what the `resourcehub.h` comments actually ask for.

### Step 5 — Fix URI identity
- Choose one canonical URI per underlying file, **independent of the type it is
  classified as**, with a real host/process/thread component (the comments in
  `resourcehub.h` already anticipate this). A `res::File` and the `res::JSON`/
  `res::YAML` it spawns should share or derive from one identity so subscribers
  can address by path and receive the typed model. Replace the literal
  `<ip-address>` with the platform host id.

### Step 6 — Resolve the concurrency model
- Today there are two concurrency sources: the manager's single `Run()` loop and
  ad-hoc `PostTask` calls (`Path::Claim`, and `Claimer` calling `Locate/Claim`
  from inside a slot callback that itself runs on the worker thread). Pick one
  story: either the `Run()` loop is the only place transitions execute (others
  post *intents*), or document that `Locate/Claim` run on pool threads and make
  ordering explicit. Define **batch completion**: `EndBatch` should fire a
  "batch done" once every resource it spawned reaches a terminal status.

### Step 7 — Prove it end to end
- The `resourced` example already has commented-out JSON-claimer code
  (`examples/experimental/resourced/main.cpp`). Extend it to claim a **JSON** and
  a **YAML** from `test/data/` and print the model.
- Add a `QORTest`: drop a `.json` and a `.yaml`, run the hub, assert each reaches
  `Available` with a non-null model, and assert a missing/corrupt file yields
  `Failed` rather than a hang.

---

## 4. Out of scope for this deliverable

The `image/` sub-library is a separate module and not yet a resource type.
Folding it in (`AddImage` + MIME `PNG/JPEG/GIF`) is the natural **third** type
once the JSON/YAML path is proven, but it is not needed for "JSON and YAML
objects." Likewise the cross-process / Vanquo-style resource sharing sketched in
`resourcehub.h` is a much later concern and should not shape the JSON/YAML work.
