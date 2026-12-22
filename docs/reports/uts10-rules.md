# UTS #10 — Unicode Collation Algorithm: Exhaustive Rule Set

**Source:** Unicode Technical Standard #10, *Unicode Collation Algorithm*, Version 18.0.0, Revision 55 (2026-08-31). Editors: Ken Whistler, Markus Scherer. Consolidated from `tr10-55.txt` / `tr10-55.html` (read in full, lines 1–16650).

**Purpose:** A single, self-contained consolidation of every rule in UTS #10, organized by spec section, so implementers stop guessing at collation rules (contractions, completely ignorable elements, variable weighting, Tibetan, etc.). Rule identifiers (`UTS10-C*`, `UTS10-D*`, `WF*`, `S*`, `DS*`) and section numbers are preserved. Conditionals such as "Since UCA 18.0" and "if the implementation supports…" are kept.

**Notation reminders:** Collation elements are shown as `[.w1.w2.w3]` (hex). A leading `*` on the primary weight marks a *variable* collation element. `ccc(X)` = Canonical_Combining_Class of X. Weights shown in examples are illustrative and may not match the current DUCET.

---

## 1. Introduction

Collation determines the sorting order of strings. It varies by language, culture, and application (Table 1: Swedish `z < ö` vs German `ö < z`; German dictionary `of < öf` vs phonebook `öf < of`; upper-first `A < a` vs lower-first `a < A`). Linguistically correct **searching** must use the same mechanisms as sorting.

### 1.1 Multi-Level Comparison

A **multilevel** comparison algorithm is used. Base letters dominate; accents are typically ignored if base letters differ; case is typically ignored if base letters or accents differ; punctuation treatment varies; a final tie-breaking **identical** level uses normalized code point order.

**Table 2 — Comparison Levels:**
- **L1** Base characters (`role < roles < rule`)
- **L2** Accents (`role < rôle < roles`)
- **L3** Case/Variants (`role < Rôle < rôle`)
- **L4** Punctuation (`role < "role" < Rôle`)
- **Ln** Identical (`role < ro□le < "role"`)

For levels L2..Ln, differences on that level are swamped by stronger-level differences. L1 is for basic sorting; L2..Ln adjust weights for other linguistic elements. Fewer levels may be needed depending on user preference.

### 1.1.1 Collation Order and Code Chart Order

**Basic principle:** *The position of characters in the Unicode code charts does not specify their sort order.* Code chart order cannot produce desired collation order for any language via simple binary comparison; separate data tables are required.

### 1.2 Canonical Equivalence

**Rule:** *Sequences that are canonically equivalent must sort the same.* (See UAX15.) Table 3 examples: U+212B ANGSTROM SIGN ≡ U+00C5 ≡ `A`+U+030A; reordering of certain combining marks (x+horn+dot ≡ x+dot+horn); U+1EF1 decomposes four canonically equivalent ways.

### 1.3 Contextual Sensitivity

Some languages are context sensitive (Table 4):
- **Contractions:** two+ characters sort as a single base letter (Slovak `CH` sorts after `C`; `H < Z` but `CH > CZ`).
- **Expansions:** one character sorts as a sequence of two+ (French `œ` sorts as `O`+`E`; `OE < œ < OF`).
- **Both:** Japanese length mark has only a tertiary difference from the previous syllable's vowel (`ガ` after `カ`, `ギ` after `キ`; `ガ < カ`, but `ギ > キ`).

**Backward accent ordering** (Table 5): some French dictionary traditions order by the *last* accent difference, not the first (`cote < côte < coté < côté` differs from normal `cote < coté < côte < côté`).

### 1.4 Customization

User-controllable features: **Language** (most important), **Strength** (number of levels considered; usually three), **Case Ordering** (upper-first vs lower-first; sometimes mandated, e.g. Denmark), **Punctuation** (base vs level-4), **User-Defined Rules** (e.g. `?` sorts as "question mark"), **Merged Tailorings** (merge rule sets; one designated "master"), **Script Order** (which scripts come first; an extra level before L1 gives wrong results for mixed-script strings), **Numbers** (numeric order; ambiguous recognition; preprocess to a sortable numeric format). Phonetic sorting of Han requires a lookup dictionary or maintained phonetic spelling.

### 1.5 Other Applications of Collation

Searching must behave consistently with sorting. **Selection** uses comparisons between range endpoints (database `SELECT`); the returned range must match user expectations (the German `Ö`-cities-excluded-by-Swedish-collation example). A sequence treated as a unit (Slovak `ch`) is a **collation grapheme cluster** (see UTS18, UAX29).

### 1.6 Merging Sort Keys

Sorting two fields by comparing all of field 1 then all of field 2 lets minute differences in field 1 swamp high-level differences in field 2. The correct method is to **merge** the fields: consider all levels uniformly (accents ignored if any base difference in any field; case ignored if any accent/base difference in any field). **Since UCA 18.0**, merging can be achieved by concatenating the strings separated by **U+FFFE** (see §10.1.5 Reserved Weights).

### 1.7 Performance

Strings are often preprocessed into **sort keys**. For a given collation C and strings A, B: `A ≤ B according to C iff sortkey(C,A) ≤ sortkey(C,B)`. Simple string comparison is ~5–10× faster for a single comparison; sort keys win when there will be more than ~10 comparisons per string (if storage is affordable).

### 1.8 What Collation is Not

- Not aligned with character sets/repertoires (Swedish and German share characters but sort differently).
- Not code point (binary) order.
- Not a property of strings (must be applied with the correct language/tag).
- **Order is not preserved under concatenation or substring** in general: `x < y` does **not** imply `xz < yz`, nor `zx < zy`; `xz < yz` does **not** imply `x < y`; `zx < zy` does **not** imply `x < y` (contractions may form across boundaries).
- Order is not preserved when comparing sort keys from *different* collation sequences (`sortkey(F,A)` vs `sortkey(G,B)` says nothing).
- **Collation order is not a stable sort.** Stability is a property of the sort *algorithm*, not the comparison mechanism (bubble sort stable, Quicksort not). A **deterministic comparison** (strings not canonical equivalents are never equal) is a property of the *comparison*; if required, the specified mechanism is to append the NFD form of the original string after the sort key (§7.3). "Stable/semi-stable comparison" terms are discouraged (confused with stable sort).
- **Collation order is not fixed.** It varies over time (new info, new standards, new characters interleaving); collations must be carefully versioned.

### 1.9 The Unicode Collation Algorithm

UCA compares two Unicode strings conformant to the Unicode Standard. Includes the **DUCET** (default collation order for all characters) and the CLDR root collation table based on DUCET. Takes an input string + Collation Element Table, produces a **sort key** (array of unsigned 16-bit integers); sort keys are binary-compared. Assumes multiple-level key weighting (IBM technology, Canadian standard, ISO/IEC 14651). By default three fully-customizable levels (Latin: alphabetic, diacritic, case); a final tie-break level may be used. Implementations may support a customizable 4th+ level. Collation Element Table may be tailored.

#### 1.9.1 Goals

- Complete, unambiguous, specified ordering for all Unicode characters.
- Complete resolution of canonical and compatibility equivalences for default ordering.
- Complete specification of meaning/assignment of collation levels, including whether a character is ignorable by default.
- Complete specification of rules for using level weights to determine default order of arbitrary-length strings.
- Allowance for override mechanisms (**tailoring**) to create language-specific orderings.
- An algorithm efficiently implementable (performance and memory).

Given the standard ordering + tailoring for a language, any two proprietary implementations produce exactly the same ordering; with appropriate tailoring it can pass the Canadian and ISO 14651 benchmarks.

> **Note:** The DUCET does not explicitly list weights for all assigned characters, but the algorithm is well defined over **all** Unicode code points (see §10.1.2).

#### 1.9.2 Non-Goals (DUCET explicitly does NOT provide)

- **Reversibility:** from a Collation Element one cannot recover the original character.
- **Numeric formatting:** digit strings do not necessarily sort numerically.
- **API:** no particular API is specified or required.
- **Title sorting:** removing articles (`a`, `the`) is not provided.
- **Stability of binary sort key values between versions:** DUCET weights may change between versions.
- **Linguistic applicability:** a linguistic tailoring is needed to meet most user expectations. DUCET cannot provide linguistically correct sorting for every language (conflicting requirements for languages sharing a script); its goal is a *reasonable default* for untailored scripts. Characters of the primary language of interest are expected to be tailored.

---

## 2. Conformance

The UCA does not restrict implementation approaches, but any Unicode-conformant implementation purporting to implement the UCA must do so as described. A conformance test is available (§12.2). The UCA is a **logical** specification: implementations may change any part of the algorithm and the data format, as long as any two strings are ordered the same as by the specified algorithm (sort keys may differ in format). See §9.

### 2.1 Basic Conformance Requirements

- **UTS10-C1.** For a given Unicode Collation Element Table, a conformant implementation shall replicate the same comparisons of strings as those produced by §7, Main Algorithm. In particular, it must be able to compare any two canonical-equivalent strings as equal, for all Unicode characters supported.
- **UTS10-C2.** A conformant implementation shall support at least three levels of collation. (Four or more allowed if desired.)
- **UTS10-C3.** A conformant implementation that supports backward levels, variable weighting, and semi-stability (S3.10) shall do so in accordance with this specification. (These features are not required; if supported, they must be interpreted properly. To support the Canadian standard, it should implement a backwards secondary level.)
- **UTS10-C4.** An implementation claiming conformance to the UCA must specify the UCA version it conforms to. (Version is synchronized with the Unicode Standard version specifying the repertoire.)
- **UTS10-C5.** An implementation claiming conformance to Matching and Searching per UTS #10 shall meet the requirements of §11, Searching and Matching.

### 2.2 Additional Conformance Requirements

- If a conformant implementation compares strings in a legacy character set, it must provide the same results as if those strings had been transcoded to Unicode; it should specify the conversion table and transcoding mechanism.
- A claim of conformance to **C6** (UCA parametric tailoring) from earlier UCA versions is interpreted as a claim of conformance to **LDML parametric tailoring** (see UTS35Collation, "Setting Options").
- An implementation supporting a parametric reordering not based on CLDR should specify the reordering groups.

---

## 3. Definitions and Notation

The UCA maps characters to sequences of collation weights called **sort keys**, which are compared directly. This section gives precise definitions and notation.

### 3.1 Collation Weights, Elements, and Levels

- **UTS10-D1 — Collation Weight:** a non-negative integer used in the UCA to establish systematic comparison of constructed sort keys.
- **UTS10-D2 — Collation Element:** an ordered list of collation weights. Abbreviated **CE**.
- **UTS10-D3 — Collation Level:** the position of a collation weight in a collation element (first position, second, …); also used collectively for all weights at the same relative position in a sequence of CEs.
- Unless otherwise noted, example weights are displayed in hexadecimal; CEs are shown in square brackets with weights separated by dots, e.g. `[.06D9.0020.0002]`.
- **UTS10-D4 — Primary Weight:** the first collation weight in a CE. Also "Level 1" weight / **L1**.
- **UTS10-D5 — Secondary Weight:** the second weight. Also "Level 2" / **L2**.
- **UTS10-D6 — Tertiary Weight:** the third weight. Also "Level 3" / **L3**.
- **UTS10-D7 — Quaternary Weight:** the fourth weight. Also "Level 4" / **L4**.

Levels can extend past L4 (e.g. Japanese collation may need more), but the spec does not require defining more. For a CE `X`, `X₁` = primary, `X₂` = secondary, `X₃` = tertiary, `X₄` = quaternary.

### 3.2 Ignorables

- **UTS10-D8 — Ignorable Weight:** a collation weight whose value is zero (`0000`). Ignorable weights are passed over by the sort-key construction rules, so they do not impact comparison.
- **UTS10-D9 — Primary Collation Element:** a CE whose Level 1 weight is **not** ignorable.
- **UTS10-D10 — Secondary Collation Element:** a CE whose L1 is ignorable but L2 is **not**.
- **UTS10-D11 — Tertiary Collation Element:** a CE whose L1 and L2 are ignorable but L3 is **not**.
- **UTS10-D12 — Quaternary Collation Element:** a CE whose L1, L2, L3 are ignorable but L4 is **not**.
- **UTS10-D13 — Completely Ignorable Collation Element:** a CE with ignorable weights at **all** levels (`[.0000.0000.0000.0000]`).
- **UTS10-D14 — Ignorable Collation Element:** a CE that is **not** a primary collation element (i.e. zero primary weight). Cover term for secondary, tertiary, quaternary, and completely ignorable CEs. A primary CE is a **non-ignorable** CE.
- **UTS10-D15 — Level N Ignorable:** a CE with an ignorable weight at level N but not at level N+1. (E.g. "Level 1 ignorable" = secondary CE; this terminology is generally avoided to prevent confusion.)
- **UTS10-D16 — Variable Collation Element:** a primary CE with a low (but non-zero) primary weight. Low primary weights are generally reserved for punctuation and symbols. Variable CEs are subject to special rules when constructing sort keys (§4). In allkeys.txt the primary weights of all variable CEs are prefixed with `*` instead of `.`. **Since UCA 18.0**, the lowest primary weight `0200` is **reserved** for the primary weight of the U+FFFE CE; this weight is never variable.

**Schematic table (4 levels):** `[.nnnn.nnnn.nnnn.nnnn]`=Primary (Non-ignorable, Level 0 Ignorable); `[*nnnn.nnnn.nnnn.nnnn]`=Variable (not shifted); `[.0000.nnnn.nnnn.nnnn]`=Secondary (Ignorable, Level 1 Ignorable); `[.0000.0000.nnnn.nnnn]`=Tertiary (Level 2 Ignorable); `[.0000.0000.0000.nnnn]`=Quaternary (Level 3 Ignorable) **and** Variable (shifted); `[.0000.0000.0000.0000]`=Completely Ignorable (Level 4 Ignorable). For 3-level tables the same pattern adjusts (quaternary row dropped).

### 3.3 Mappings

- **UTS10-D17 — Collation Element Mapping:** a mapping from one (or more) Unicode characters to one (or more) collation elements. A collation element table is a mathematical function: inputs = **domain** (all code points + some short sequences), outputs = **codomain** (defined CE sequences), the table = the **graph**.
  > **Note:** For formal completeness the domain includes **all** code points (noncharacters, unassigned, reserved). The UCA specifies mappings for unassigned code points and some assigned ranges via **implicit weights** (§10). But because DUCET lists only assigned characters with **explicit** weights, definitions here refer to input as "Unicode characters".
- Subtypes are divided by whether the **input** is a single character or a sequence, and whether the **output** is a single CE or a sequence:
  - **UTS10-D18 — Simple Mapping:** one character → one CE.
  - **UTS10-D19 — Expansion:** one character → a sequence of more than one CE.
  - **UTS10-D20 — Many-to-One Mapping:** more than one character → one CE.
  - **UTS10-D21 — Many-to-Many Mapping:** more than one character → a sequence of more than one CE.
  - **UTS10-D22 — Contraction:** either a many-to-one or a many-to-many mapping. Both are called **contractions** (even when many-to-many does not shorten anything). The main implementation issue: for both, the weighting algorithm must first identify a sequence of characters in the input and "contract" them as a unit for weight lookup; the unit may map to any number of CEs. **Contractions pose particular implementation issues** because all eligible contraction targets must be identified **first**, before applying simple mappings, so simple-mapping processing does not bleed away the context needed to identify contractions.

#### 3.3.1 Simple Mappings
Most mappings are simple. Examples used later: `0300`→`[.0000.0021.0002]` (combining grave); `0061`→`[.1C47.0020.0002]` (a); `0062`→`[.1C60.0020.0002]` (b); `0063`→`[.1C7A.0020.0002]` (c); `0043`→`[.1C7A.0020.0008]` (C); `0064`→`[.1C8F.0020.0002]` (d); `0065`→`[.1CAA.0020.0002]` (e).

#### 3.3.2 Expansions
Example: `00E6` (æ) → `[.1C47.0020.0004][.0000.0110.0004][.1CAA.0020.0004]`. The two underlined primary weights equal those of simple "a" and "e", establishing primary equivalence between æ and "ae".

#### 3.3.3 Contractions
Example (Slovak digraph): `0063 0068` ("ch") → `[.1D19.0020.0002]`. The primary weight is one greater than `h` alone, so "ch" collates after `h` and before `i`. This is the result of tailoring mappings to weight letter sequences as a single unit.

#### 3.3.4 Many-to-Many Mappings
A sequence of 2+ characters maps to a sequence of 2+ CEs. Used in DUCET for rearranged Thai/Lao left-side-vowel + consonant sequences (§6.1.1). Certain characters may both expand and contract (§1.3).

### 3.4 Collation Element Tables

- **UTS10-D23 — Collation Element Table:** a table of collation element mappings (contains the weight info needed to construct sort keys).
- **UTS10-D24 — Explicit Weight Mapping:** a mapping explicitly listed in the table.
- **UTS10-D25 — Implicit Weight Mapping:** a mapping **not** explicitly listed but derived by rule. The UCA convention: any character not listed explicitly is determined by implicit weight derivation rules; this extends to all unassigned code points so all Unicode strings can have determinant sort keys (§10).
- Implementations may represent weights in larger/smaller integer units and store different levels in different-sized units (§9). Specific weight values in examples are illustrative only.
- **UTS10-D26 — Minimum Weight at a Level:** the least weight in any CE at a specified level. Notation: **MINₙ**.
- **UTS10-D27 — Maximum Weight at a Level:** the greatest weight in any CE at a specified level. Notation: **MAXₙ**.

### 3.5 Input Matching

- **UTS10-D28 — Input Match:** an association between a sequence of one or more Unicode characters in the input string and a CE mapping in the table, where the input sequence **exactly matches** the characters specified for that mapping. Exact processing rules are in §7.2.
- **UTS10-D29 — Single Character Match:** an input match for a single character.
- **UTS10-D30 — Contraction Match:** an input match for a sequence of characters.
- **UTS10-D31 — Contiguous Match:** a contraction match for a contiguous sequence.
- **UTS10-D32 — Discontiguous Match:** a contraction match for a discontiguous sequence. Necessary because the UCA requires identical outcomes for canonically equivalent input. The string is first normalized to NFD; normalization can separate a combining mark from a base character for which a contraction was defined. Example: `<a, dot below, ring above> ≡ <a, ring above, dot below>`; if a contraction is defined for `<a, ring above>` (Danish "å" after "z"), it must still be found **even when the match has become discontiguous** due to normalization (§7.2).
- **UTS10-D33 — Non-Starter:** an assigned character with **Canonical_Combining_Class ≠ 0**. Based on the Unicode definition of *starter* (D107). A non-starter must be a combining mark, but not all combining marks are non-starters (many have ccc=0). A non-starter cannot be an unassigned code point (unassigned code points are starters; ccc defaults to 0).
- **UTS10-D34 — Blocking Context:** the presence of a character B between two characters C₁ and C₂, where **ccc(B) = 0 OR ccc(B) ≥ ccc(C₂)**. (`ccc(B)` = Canonical_Combining_Class of B.)
- **UTS10-D35 — Unblocked Non-Starter:** a non-starter C₂ that is **not** in a blocking context with respect to a preceding character C₁. In `<C₁ … B … C₂>`, if there is no intervening B meeting the blocking criterion and C₂ is a non-starter, then C₂ is an unblocked non-starter. Pertinent to discontiguous matching: the longest-match search can skip over subsequent unblocked non-starters, terminating at the first non-starter in a blocked context or at the first starter encountered (§7.2).

> A sequence that would otherwise form a contraction can be made to sort as separate characters by inserting, somewhere within it, a **starter that maps to a completely ignorable CE**. By definition this creates a blocking context, even though the completely ignorable CE would not otherwise affect the weights. **U+00AD SOFT HYPHEN** and **U+034F COMBINING GRAPHEME JOINER (CGJ)** are particularly useful for this (e.g. separating Slovak "ch" or Danish "aa"; see §8.3).

### 3.6 Sort Keys

- **UTS10-D36 — Sort Key:** an array of non-negative integers associated with an input string, systematically constructed by extraction of collation weights from a CE array, suitable for binary comparison. Sort keys map complicated strings to simple integer arrays comparable with `memcmp()`. Examples use 16-bit hex notation, but there is no requirement that sort-key integers have the same integral width as table weights; the only practical requirement is that all integers in a given sort key (and any key compared with it) be stored with the **same** integral width.
- **UTS10-D37 — Level Separator:** a low integer weight used to separate collation weights extracted from different levels. The UCA uses **zero (0000)**, guaranteeing it is lower than any actual weight. Implementations may use a non-zero value as long as it is lower than the **minimum weight at that level**.

### 3.7 Comparison

#### 3.7.1 Equality
- **UTS10-D38 — primary equal:** iff the primary weight of each CE is equal.
- **UTS10-D39 — secondary equal:** iff the secondary weights are equal **and** the CEs are primary equal.
- **UTS10-D40 — tertiary equal:** iff the tertiary weights are equal **and** the CEs are secondary equal.
- **UTS10-D41 — quaternary equal:** iff the quaternary weights are equal **and** the CEs are tertiary equal.

#### 3.7.2 Inequality
- **UTS10-D42 — primary less than:** iff X's primary weight < Y's primary weight.
- **UTS10-D43 — secondary less than:** iff (X primary less than Y) **or** (X primary equal to Y **and** X's secondary < Y's secondary).
- **UTS10-D44 — tertiary less than:** iff (X secondary less than Y) **or** (X secondary equal to Y **and** X's tertiary < Y's tertiary).
- **UTS10-D45 — quaternary less than:** iff (X tertiary less than Y) **or** (X tertiary equal to Y **and** X's quaternary < Y's quaternary).

Other relations by corollary: X primary greater than Y iff Y primary less than X; X ≤ₙ Y iff (X <ₙ Y) or (X =ₙ Y); etc.

#### 3.7.3 Notation for Collation Element Comparison
**Table 7 — Equals Notation:** `X =₁ Y` ≡ `X₁ = Y₁`; `X =₂ Y` ≡ `X₂ = Y₂ and X =₁ Y`; `X =₃ Y` ≡ `X₃ = Y₃ and X =₂ Y`; `X =₄ Y` ≡ `X₄ = Y₄ and X =₃ Y`.
**Table 8 — Less Than Notation:** `X <₁ Y` ≡ `X₁ < Y₁`; `X <₂ Y` ≡ `X <₁ Y or (X =₁ Y and X₂ < Y₂)`; `X <₃ Y` ≡ `X <₂ Y or (X =₂ Y and X₃ < Y₃)`; `X <₄ Y` ≡ `X <₃ Y or (X =₃ Y and X₄ < Y₄)`. Also `X ≤ₙ Y`, `X >ₙ Y`, `X ≥ₙ Y` by customary definitions.

#### 3.7.4 Notation for String Comparison
**Table 9:** `A <₂ B` = A less than B with a primary or secondary difference; `A <₂ B and A =₁ B` = only a secondary difference; `A ≡ B` = equivalent (equal at all levels) per a given CE table; `A = B` = bit-for-bit identical.
**Table 10 — Fallback (ASCII-only) Notation:** `X <ₙ Y`→`X <[n] Y`; `Xₙ`→`X[n]`; `X ≤ₙ Y`→`X <=[n] Y`; `A ≡ B`→`A =[a] B`.

### 3.8 Parametric Settings

An implementation may be tailored with parametric settings; two important ones concern variable collation elements (§4) and "backward accents".

#### 3.8.1 Backward Accents
In some French dictionary traditions, accents are sorted from the back of the string forward. Not marked in DUCET, but may be specified parametrically; the accent CEs would be **backward at Level 2**.

- **UTS10-D46 — Backward at a Level:** a setting specifying that once a CE array has been created, the collation weights at that level be scanned in **reversed** order when constructing the sort key. **Since UCA 18.0**, text **segments** separated by the lowest primary weight `0200` (the primary weight of the U+FFFE CE) are processed in **forward segment order**, and **within** each segment the secondary weights are compared **backwards** (§10.1.5).

The spec is consistent with backward at any level (or multiple), but the only practical use is backward at the **second** level. This setting defaults to **forward** (not backward) at all levels.

---

## 4. Variable Weighting

Variable collation elements (typically punctuation, possibly some symbols) require special handling. Based on the variable-weighting setting, they can be treated as quaternary CEs or not. When treated as quaternary, any sequence of ignorable CEs immediately following the variable CE is also affected.

**Four options for variable weighted characters:**
- **Non-ignorable:** variable CEs are **not** reset to quaternary; all mappings defined in the table are unchanged.
- **Blanked:** variable CEs and any subsequent ignorable CEs are reset so all weights (except the identical level) are zero. Equivalent to the **Shifted** option used with `strength=tertiary`.
- **Shifted:** variable CEs are reset to zero at levels 1–3. A new fourth-level weight is appended whose value depends on the type (Table 11). Any subsequent ignorable CEs following a variable CE are reset so weights at levels 1–4 are zero. (Example: a combining grave after a space → `[.0000.0000.0000.0000]`; a combining grave after a Capital A → unchanged.)
  > **Note:** The L4 weight used for non-variable CEs under Shifted can be any value greater than the primary weight of any variable CE; in this document it is set to `FFFF` (the maximum possible primary weight in DUCET).
- **Shift-Trimmed** *(UCA 17.0 and earlier only — removed in 18.0):* same as Shifted, except all trailing `FFFF`s are trimmed from the sort key. Used to emulate POSIX behavior; otherwise not recommended.
- **IgnoreSP** *(UCA 6.1 and 6.2 only):* a variant of Shifted that reduced the set of variable CEs to only spaces and punctuation, as in CLDR.

**Table 11 — L4 Weights for Shifted Variables:**
- `L1,L2,L3 = 0` → L4 `0000` (e.g. null → `[.0000.0000.0000.0000]`)
- `L1=0, L3≠0`, following a Variable → L4 `0000` (e.g. combining grave → `[.0000.0000.0000.0000]`)
- `L1≠0`, Variable → L4 = old L1 (e.g. space → `[.0000.0000.0000.0209]`)
- `L1=0, L3≠0`, **not** following a Variable → L4 `FFFF` (e.g. combining grave → `[.0000.0035.0002.FFFF]`)
- `L1≠0`, **not** Variable → L4 `FFFF` (e.g. Capital A → `[.06D9.0020.0008.FFFF]`)

The **Shifted** option provides improved ordering when variable CEs are ignorable, while still requiring only three fields in memory per CE; it results in somewhat longer sort keys, but they can be compressed (§9.1, §9.3).

### 4.1 Examples of Variable Weighting
Table 12 compares orderings under the options for strings differing by the third character (letter, space, hyphen-minus `002D`, or hyphen `2010`) followed by an upper/lowercase distinction:
- **Non-ignorable:** hyphen-minus/hyphen grouped together but before all letters in position 3 (not ignorable, primary values differ from letters); symbols ☠/♡ have primary differences.
- **Blanked:** hyphen-minus/hyphen separated by "deluge" (letter "l" comes between them in code order); symbols ☠/♡ ignored on levels 1–3.
- **Shifted (DUCET):** hyphen-minus/hyphen grouped, differences less significant than casing differences in "l" (ignorable, but fourth-level differences follow original primary order); symbols ☠/♡ ignored on levels 1–3.
- **Shifted (CLDR):** same as Shifted (DUCET) except symbols ☠/♡ have primary differences (CLDR base tailoring lowers the boundary between variable and other primary CEs, excluding symbols from variable weighting).

### 4.2 Interleaving
Primary weights for variable CEs are **not interleaved** with other primary weights (allows more compact storage). Rather than one bit per CE to mark variability, the implementation stores only the **maximum primary value** for all variable CEs. All CEs with primary weights from `0201` to that maximum are variables; all others are not.
> **Note:** Since UCA 18.0, the lowest primary weight `0200` is **reserved** for the U+FFFE CE; this weight is never variable.

---

## 5. Well-Formedness of Collation Element Tables

To be well-formed, a CE table must: consist of collation weights (non-negative integers); have each CE with the same number of levels; have no ambiguous entries mapping different CEs to the same character. In addition, a well-formed CE table for the UCA meets these less obvious conditions:

- **WF1.** Except in special cases detailed in §9.2 (Large Weight Values), **no CE can have a zero weight at Level N and a non-zero weight at Level N−1.** (E.g. the secondary weight can only be ignorable if the primary weight is ignorable.) See §7.5 for what happens if not met.
- **WF2.** Secondary weights of secondary CEs must be **strictly greater** than secondary weights of all primary CEs. Tertiary weights of tertiary CEs must be **strictly greater** than tertiary weights of all primary and secondary CEs. Given CEs `[A,B,C]`, `[0,D,E]`, `[0,0,F]` (letters non-zero): `D > B`, `F > C`, `F > E`. See §7.5.
- **WF3.** No variable CE has an ignorable primary weight.
- **WF4.** For all variable CEs U, V, if there is a CE W such that `U₁ ≤ W₁` and `W₁ ≤ V₁`, then W is also variable. (Prevents interleaving.)
- **WF5.** If a table contains a contraction consisting of a sequence of **N** code points, with **N > 2** and the **last code point being a non-starter**, then the table must also contain a contraction consisting of the sequence of the **first N−1** code points. (E.g. if "ae+umlaut" is a contraction, then "ae" must be a contraction as well.)

---

## 6. Default Unicode Collation Element Table (DUCET)

Provided in allkeys.txt. Maps characters to CEs for all explicitly weighted characters; the mapping lists characters in the order they are weighted. Any code point not explicitly mentioned gets a **derived** collation element (§10). DUCET does not aim to provide precisely correct ordering for each language/script; **tailoring is required for correct language handling in almost all cases**. The goal is for *other* (untailored) characters to show up in a reasonable order. This is particularly true for contractions: contractions can result in larger tables and significant performance degradation, so their use is kept to a minimum in DUCET to enhance performance (though required in tailorings).

### 6.1 Contractions in DUCET
Contractions are necessary in DUCET where a canonical-decomposable character requires a distinct primary weight, so canonical-equivalent character sequences get the same weights. Examples: Indic two-part vowels have primary weights as units (their canonical-equivalent sequence of vowel parts must get the same primary weight via a contraction entry); a number of precomposed Cyrillic characters with diacritic marks; a small number of Arabic letters with madda or hamza marks.

#### 6.1.1 Rearrangement and Contractions
Certain characters (Thai vowels ᩧ–ᩫ and related vowels in Lao, New Tai Lue, Tai Viet) are not represented in strings in phonetic order. The exact list is given by the **Logical_Order_Exception** property (UAX44). For collation they are conceptually rearranged by swapping with the following character before further processing (placing them in a syllabic position to compare with other vowels following a consonant). Currently done in UCA by providing these sequences as **many-to-many mappings (contractions)** in DUCET. Contractions are entered for Thai, Lao, New Tai Lue, and Tai Viet vowels with Logical_Order_Exception. Each of these scripts has four or five vowels represented in visual order, so they cannot simply be weighted by representation order. (Version 4.0 and earlier preprocessed/reordered; starting with Version 4.1, contractions for vowel+consonant combinations are entered in DUCET instead.) These contractions simplify the UCA statement and certain implementation aspects, but may not be optimal for **search/string matching**; one approach for Thai-like languages is to create a tailoring that **undoes** the contraction entries (narrowing match boundaries, avoiding contraction lookup, improving search performance).

#### 6.1.2 Omission of Generic Contractions
Generic contractions needed for digraphs (e.g. "ch" in Spanish or Czech) should be dealt with in **tailorings**, because they often vary in ordering from language to language, and every contraction entered into the default table has significant implementation cost for all applications, even those not concerned with the affected script. See CLDR for extensive tailorings.

### 6.2 Weighting Considerations in DUCET
DUCET is constructed to be consistent with the Unicode Normalization algorithm and to respect Unicode character properties. It is **not** merely algorithmically derivable from canonical equivalence + character properties, because level assignment also takes into account characteristics of particular scripts. Example: combining marks generally have **secondary** CEs, but **Indic combining vowels are given non-zero Level 1 weights** (as significant as consonants). Any character may have variant forms or applied accents affecting collation: for FULL STOP there are three compatibility variants (fullwidth, compatibility, small) getting different tertiary weights (§10.2).

### 6.3 Overall Order of DUCET
Table 13 summarizes the overall ordering. CEs are ordered by primary, secondary, tertiary weights, with variable primary/secondary/tertiary blanked ("0000"). Entries containing a sequence of CEs have multi-level ordering applied (compare primary first, then secondary, etc.). Weightings are grouped by major categories (whitespace before punctuation, symbols before numbers), allowing programmatic reordering without table modification (e.g. numbers after letters).

**The trailing and reserved primary weights must be the highest primaries**, or they would not function as intended; therefore they **must not be subject to parametric reordering**. Unassigned-implicit primaries sort just before trailing weights (to facilitate CLDR Collation Reordering where `Zzzz` and `other` include the unassigned-implicit range); this range is reorderable.

**Table 13 — DUCET Ordering (by weight pattern):**
- `X₁,X₂,X₃ = 0` → completely ignorable and quaternary CEs (control codes, format characters, Hebrew points, Arabic tatweel, …)
- `X₁,X₂ = 0; X₃ ≠ 0` → tertiary CEs (none in DUCET; could be in tailorings)
- `X₁ = 0; X₂,X₃ ≠ 0` → secondary CEs (most nonspacing marks; some letters/combining marks)
- `X₁,X₂,X₃ ≠ 0` → primary CEs:
  - lowest primary weight `0200` → **special** collation element: **U+FFFE**
  - **variable** → whitespace, punctuation, general symbols but **not** currency signs
  - **regular** → some general symbols, currency signs, numbers, letters of Latin/Greek/other scripts…
  - **implicit (ideographs)** → CJK Unified and similar ideographs given implicit weights
  - **implicit (unassigned)** → unassigned and others given implicit weights
  - **trailing** → none in DUCET; could be in tailorings
  - **reserved** → special CEs: **U+FFFD**, **U+FFFF**

> **Note:** The position of the boundary between variable and regular CEs can be tailored.

### 6.4 Exceptional Grouping in DUCET
Exceptions where characters are grouped in different categories:
- If the NFKD decomposition starts with certain punctuation, grouped with punctuation (e.g. U+2474 PARENTHESIZED DIGIT ONE).
- If the NFKD decomposition starts with a character with General_Category=Number, grouped with numbers (e.g. U+3358 IDEOGRAPHIC TELEGRAPH SYMBOL FOR HOUR ZERO).
- Many non-decimal numbers grouped with general symbols (e.g. U+2180 ROMAN NUMERAL ONE THOUSAND C D).
- Some numbers grouped with letters for particular scripts (e.g. U+3280 CIRCLED IDEOGRAPH ONE).
- Some letter modifiers grouped with general symbols, others with their script (e.g. U+3005 IDEOGRAPHIC ITERATION MARK).
- A few other exceptions, e.g. currency signs grouped with letters because of decompositions (e.g. U+20A8 RUPEE SIGN).

### 6.5 Tailoring of DUCET
The CLDR root collation tailors the DUCET (see UTS35Collation, "Root Collation"). For most languages, some degree of tailoring is required to match user expectations (§8).

### 6.6 Default Values in DUCET
In DUCET and typical tailorings, most unaccented letters differ in primary weights but have secondary weights (such as `a₂`) equal to **MIN₂**. Secondary CEs will have secondary weights greater than MIN₂. Characters that are compatibility or case variants have equal primary and secondary weights (`a₁ = A₁`, `a₂ = A₂`) but different tertiary weights (`a₃ < A₃`). Unmarked characters have `a₃` equal to **MIN₃**. This does **not** guarantee that the meaning of a secondary or tertiary weight is uniform across tables (e.g. in a tailoring a capital A and katakana ta could both have tertiary weight 3).

### 6.7 Tibetan and Well-Formedness of DUCET
**Versions of the DUCET prior to UCA 18.0 were not entirely well-formed.** They did not include two Tibetan contraction mappings required for **well-formedness condition 5 (WF5)**:

```
0FB2 0F71 ; CE(0FB2) CE(0F71)
0FB3 0F71 ; CE(0FB3) CE(0F71)
```

Here `CE(XXXX)` specifies the CE in DUCET assigned to code point "XXXX"; `CE(XXXX XXXX)` specifies the CE assigned to the code point sequence.

Adding just these two contractions would disturb the default sort order for Tibetan. To **also preserve the sort order**, the following **eight** contractions were also added:

```
0FB2 0F71 0F72 ; CE(0FB2) CE(0F71 0F72)
0FB2 0F73      ; CE(0FB2) CE(0F71 0F72)
0FB2 0F71 0F74 ; CE(0FB2) CE(0F71 0F74)
0FB2 0F75      ; CE(0FB2) CE(0F71 0F74)

0FB3 0F71 0F72 ; CE(0FB3) CE(0F71 0F72)
0FB3 0F73      ; CE(0FB3) CE(0F71 0F72)
0FB3 0F71 0F74 ; CE(0FB3) CE(0F71 0F74)
0FB3 0F75      ; CE(0FB3) CE(0F71 0F74)
```

The requirement for these contractions to maintain well-formedness is the result of complications imposed by the decompositions of the two **deprecated** Tibetan characters **U+0F77 TIBETAN VOWEL SIGN VOCALIC RR** and **U+0F79 TIBETAN VOWEL SIGN VOCALIC LL**. Most Tibetan text does not contain either deprecated character.

> **Why WF5 applies (cross-checked against UCD):** `0F80` (TIBETAN VOWEL SIGN REVERSED I) has ccc=130 → it is a **non-starter**. The contractions `0FB2 0F71 0F80` / `0FB3 0F71 0F80` have N=3 with a non-starter last code point, so WF5 demands the prefix contractions `0FB2 0F71` / `0FB3 0F71`. The eight extra contractions preserve sort order because `0F73` canonically decomposes to `0F71 0F72` and `0F75` canonically decomposes to `0F71 0F74`.

### 6.8 Stability of DUCET
DUCET contents remain unchanged within a particular UCA version, but may change between successive versions (new characters added, more info about existing characters). Implementers should be aware that using different UCA/Unicode versions could yield different collation results. Ways collation data could vary across versions:
- Code points unassigned in a previous version are now assigned (e.g. U+103D0..U+103DF undefined in Unicode 3.1, assigned in 3.2 → sorting semantics/weights changed).
- Certain semantics of the Unicode standard could change between versions.
- More info gathered about a script → a code point's weight may need adjustment for a more linguistically accurate sort.

Therefore implementers must specify the version of the UCA and the version of the Unicode Standard under which their data is sorted. The UTC's policies for weight assignments to newly assigned characters are in "UCA Default Table Criteria for New Characters"; policies constraining timing/type of DUCET changes between versions are in "Change Management for the Unicode Collation Algorithm".

---

## 7. Main Algorithm

Four steps:
1. Normalize each input string.
2. Produce an array of collation elements for each string.
3. Produce a sort key for each string from the arrays of CEs.
4. Compare the two sort keys with a binary comparison.

The result of the binary comparison is the ordering for the two original strings.

### 7.1 Normalize Each String
**Step 1.** Produce a normalized form of each input string, applying **S1.1**.
- **S1.1.** Convert the string into **Normalization Form D (NFD)** (see UAX15).

> Conformant implementations may skip this step in certain circumstances, as long as they get the same results (see §9.5 Avoiding Normalization).

### 7.2 Produce Collation Element Arrays
**Step 2.** Construct a CE array for each input string by sequencing through the (NFD) normalized string. (Figure 1 example: `cátb` → `[.0706.0020.0002], [.06D9.0020.0002], [.0000.0021.0002], [.06EE.0020.0002]`.)

Construction: initialize an empty CE array, start at the beginning of the normalized string, apply the steps/substeps below, iterate until the end. Each loop **first seeks the longest contiguous match, then any discontiguous match**, and appends CEs based on that match.

- **S2.1.** Find the **longest initial substring S** at each point that has a match in the CE table.
  - **S2.1.1.** If there are any **non-starters** following S, process each non-starter C.
  - **S2.1.2.** If C is an **unblocked non-starter** with respect to S, find if **S + C** has a match in the CE table.
    > **Note:** This condition is specific to non-starters, and is not precisely the same as the concept of blocking in normalization, since it deals with **lookahead for a discontiguous match** rather than normalization forms. Hangul jamo and other starters are only supported with **contiguous matches**.
  - **S2.1.3.** If there is a match, replace S by **S + C**, and remove C.
- **S2.2.** Fetch the corresponding CE(s) from the table if there is a match. If there is no match, **synthesize** a CE as described in §10.1 (Derived Collation Elements).
- **S2.3.** Process CEs according to the **variable-weight setting** (§4).
- **S2.4.** Append the CE(s) to the CE array.
- **S2.5.** Proceed to the next point in the string (past S).

Steps S2.1–S2.5 are iterated until the end of the string is reached.

> **Note (why the extra non-starter C is considered in S2.1.1):** otherwise irrelevant characters could interfere with matches. Example: suppose contraction `<a, combining ring>` (= å) is ordered after `z`. For `<a, combining ring, combining cedilla>`, the NFD form is `<a, combining cedilla, combining ring>`, separating `a` from `combining ring`. Without considering the extra non-starter, this would compare incorrectly as after `a` and not after `z`. If the desired ordering treats `<a, combining cedilla>` as a contraction taking precedence over `<a, combining ring>`, an additional mapping for `<a, combining ring, combining cedilla>` can be introduced. For conformance to Unicode canonical equivalence, **only unblocked non-starters** are matched in S2.1.2 (e.g. `<a, combining macron, combining ring>` compares as after a-macron, not after z). Additional mappings can customize behavior.

> **Note (two distinct contraction matching methods):**
> - **Step 2.1** "Find the longest initial substring S" is a **contiguous, longest-match** method. It must support matching a contraction ABC even if there is **not** also a contraction AB. An implementation that incrementally matches a lengthening initial substring must handle partial matches like AB.
> - **Steps 2.1.1/2.1.2** ("process each non-starter C", "find if S + C has a match"), where one or more intermediate non-starters may be skipped (making it **discontiguous**), extend a contraction match **one code point at a time** to find the next match. In particular, if C is a non-starter and the table had a mapping for ABC but **not** AB, then a discontiguous-contraction match on text ABMC (M a skippable non-starter) would **never** be found. **Well-formedness condition 5 (WF5)** requires the presence of the prefix contraction AB.
> - In either case, the prefix contraction AB **cannot be added to the table automatically**, because it would yield the wrong order for text ABD if there is a contraction BD.

### 7.3 Form Sort Keys
**Step 3.** Construct a sort key for each CE array by **successively appending all non-zero weights** from the CE array. (Figure 2 example: the `cátb` array → `0706 06D9 06EE 0000 0020 0020 0021 0020 0000 0002 0002 0002 0002`.)

Weights are appended from each level in turn, starting from level 1 up to level 3 (or the last level if more than 3 are supported). If an ordering is specified to be **backward at a level**, then for that level the weights are appended in reverse order. **Since UCA 18.0**, backwards processing must be done on the weights of **segments** of CEs separated by the U+FFFE CE.

An implementation may allow the maximum level to be set smaller than the available levels. E.g. if max level = 2, level 3+ weights are not appended, so differences at levels 3+ are ignored.

Detailed algorithm:
- **S3.1.** For each weight level L in the CE array from 1 to the maximum level:
  - **S3.2.** If L is not 1, append a **level separator**.
    > **Note:** The level separator is zero (0000), guaranteed lower than any weight in the resulting sort key. This guarantees that when two strings of unequal length are compared and the shorter is a prefix of the longer, the longer string is always sorted after the shorter — in the absence of special features like contractions. E.g. "abc" < "abcX" for any X.
  - **S3.3.** If the CE table is **forwards** at level L:
    - **S3.4.** For each CE in the array:
      - **S3.5.** Append `CE_L` to the sort key if `CE_L` is non-zero.
  - **S3.6.** Else the CE table is **backwards** at level L, so:
    - **S3.7.** Form a list of all the non-zero `CE_L` values.
    - **S3.8.** Reverse that list.
    - **S3.9.** Append the `CE_L` values from that list to the sort key.
    > **Since UCA 18.0**, backwards processing must be done by first **splitting the CE array into segments separated by the U+FFFE CE** (U+FFFE has the lowest primary weight `0200`). Process the segments in **forward order**. **Within each segment**, the level L weights (`CE_L` values) are reversed (per S3.7–S3.9). **Between segments**, append the `CE_L` value of the U+FFFE CE. (See §10.1.5.)
- **S3.10.** If a **semi-stable sort** is required, then after all the level weights have been added, **append a copy of the NFD version of the original string**. **Since UCA 18.0**, a minimal, unique weight must be emitted for U+FFFE (§10.1.5).

This strength level is called the **identical level**, and this feature is called **semi-stability** (see Appendix A).

### 7.4 Compare Sort Keys
**Step 4.** Compare the sort keys using a **binary comparison**. This means:
- Level 3 differences are ignored if there are any Level 1 or 2 differences.
- Level 2 differences are ignored if there are any Level 1 differences.
- Level 1 differences are **never** ignored.

(Figure 3 example: "cab" <₃ "Cab" <₂ "cáb" <₁ "dab"; the ordering differences are the first differing weight at each level.)

### 7.5 Rationale for Well-Formed Collation Element Tables
While forming sort keys, **zero weights are omitted**. If CEs were not well-formed according to **conditions 1 and 2 (WF1, WF2)**, the ordering could be incorrectly reflected in the sort key.

- **If WF1 were broken** (secondary weights of Latin characters zero/ignorable, and case-variant primaries equal, `a₁ = A₁`): "áe" and "Aé" would generate incorrect keys where the secondary weights for a, A, e are lost, so the relative order of the acute is also lost, yielding incorrect ordering based solely on case of A vs a. With well-formed weights, the correct ordering is obtained.
- **Circumstance where higher-level weights can be zeroed without consequence** (typically in expansions → ill-formed CEs): see §9.2 Large Weight Values. Implementations are free to do this as long as they produce the same result as with well-formed tables.
- **If WF2 were broken** (tailoring 'b' as a secondary difference from 'a', with 'b' ill-formed): `0300 ; [.0000.0035.0002]`, `0061 ; [.15EF.0020.0002]`, `0062 ; [.15EF.0040.0002]` (tailored b). Then incorrect ordering "aa" < "àa" < "ab" — the secondary difference on the **second** character (b) trumps the accent on the **first** character (à). A correct tailoring gives 'b' a secondary weight **lower** than that of any secondary CE, e.g. `0062 ; [.15EF.0021.0002]`, yielding correct ordering "aa" < "ab" < "àa".

---

## 8. Tailoring

**Tailoring** consists of any well-defined change in the Collation Element Table and/or any well-defined change in the behavior of the algorithm. Typically expressed via a formal syntax allowing detailed manipulation of table values, with or without parametric settings modifying algorithm behavior. A tailoring can provide linguistically-accurate collation. Tailorings usually specify one or more of:
- **Reordering** any character (or contraction) w.r.t. others in the default ordering (a Level 1, 2, 3 difference, or identity in levels 1–3; includes sequences, so arbitrary multiple mappings can be specified).
- **Removing contractions** (e.g. Cyrillic contractions not necessary for Russian; Thai/Lao reordering contractions not necessary for string search).
- Setting the secondary level to be **backwards** (some French dictionary traditions) or **forwards** (normal).
- Setting **variable weighting** options.
- Customizing the exact list of **variable collation elements**.
- Allowing **normalization to be turned off** where input is already normalized.

For best interoperability, it is recommended that tailorings for particular locales/languages use the tables in the latest **CLDR**. CLDR collation tailorings support vetted orderings for many natural languages, plus a meaningful ordering for emoji characters (developed by the Unicode Emoji Subcommittee of the UTC).

### 8.1 Parametric Tailoring
If supported, parametric tailoring is specified using a set of **attribute-value pairs** specifying a particular behavior relative to the UCA. The standard parameter names (attributes) and their possible values are listed in the table **Collation Settings** in UTS35Collation.

The UCA's default values for collation parameters may **differ from the LDML defaults**; the LDML table indicates both. Example: UCA default for `alternate` handling is **shifted**, while the general LDML default is **non-ignorable**. Defaults in CLDR data may vary by locale (e.g. `normalization` is turned off in most CLDR locales that don't normally use multiple accents). UCA default for `strength` is **tertiary**; it can be changed per locale in CLDR.

When a locale/language identifier is specified for tailoring, it uses the syntax from UTS35 §3 (Unicode Language and Locale Identifiers). Unless otherwise specified, tailoring by locale uses the tables from CLDR.

### 8.2 Tailoring Example
CLDR provides a powerful tailoring syntax (UTS35Collation) and tailoring data for many locales. CLDR tailorings are based on the **CLDR root collation**, itself a tailored version of DUCET (UTS35Collation, "Root Collation"). The CLDR collation tailoring syntax is a **subset of the ICU syntax**. A simpler version is also used in Java (though Java does not implement the UCA at time of writing).

**Table 14 — ICU Tailoring Syntax:**
- `& y < x` → Make x primary-greater than y
- `& y << x` → Make x secondary-greater than y
- `& y <<< x` → Make x tertiary-greater than y
- `& y = x` → Make x equal to y

Either `x` or `y` can represent more than one character (to handle contractions and expansions).

Entries can be abbreviated:
- They do not need to be separated by newlines.
- Characters can be specified directly instead of by hexadecimal Unicode values.
- In rules of the form "x < y & y < z", "& y" can be omitted, leaving "x < y < z".

These abbreviations can be applied successively, so Table 15 examples are equivalent in ordering:
- ICU: `a <<< A << à <<< À < b <<< B`
- DUCET: `0061 ; [.0001.0001.0001]` (a), `0040 ; [.0001.0001.0002]` (A), `00E0 ; [.0001.0002.0001]` (à), `00C0 ; [.0001.0002.0002]` (À), `0042 ; [.0002.0001.0001]` (b), `0062 ; [.0002.0001.0002]` (B)

The syntax has many other capabilities (see UTS35Collation, ICUCollator).

### 8.3 Use of Combining Grapheme Joiner
The UCA involves normalization before collation weighting. **U+034F COMBINING GRAPHEME JOINER (CGJ)** is ordinarily ignored in collation key weighting, but can be used to **block the reordering of combining marks** in a string. In that case its effect can be to **invert the order of secondary key weights** associated with those combining marks, so the two strings have distinct keys — making it possible to treat them distinctly in searching and sorting without further tailoring the CGJ or the combining marks.

The CGJ can also be used to **prevent the formation of contractions**. E.g. while "ch" is sorted as a single unit in a tailored Slovak collation, the sequence `<c, CGJ, h>` will sort as a `c` followed by an `h`. This can also be used in German to force ü to be sorted as `u + umlaut` (thus `u <₂ ü`), even where a dictionary sort is used (which would sort `ue <₃ ü`), without further tailoring the CGJ or the sequence.

> **Note:** As in a few other cases, the name of the CGJ can be misleading — the usage above is in some sense the **inverse** of "joining".

Sequences including the CGJ or other completely ignorable characters may also be given **tailored weights** (e.g. `<c, CGJ, h>` weighted completely differently from either the contraction "ch" or the sequence "c"+"h" without the contraction). However, this application is **not recommended**, because it would produce effects much different than the normal usage (simply interrupting contractions).

### 8.4 Preprocessing
In addition to tailoring, some implementations may choose to **preprocess** the text for special purposes; once done, the standard algorithm can be applied. Examples: mapping "McBeth"→"MacBeth"; mapping "St."→"Street" or "Saint" depending on context; dropping articles such as "a" or "the"; using extra information such as pronunciation data for Han characters. **Such preprocessing is outside the scope of this document.**

---

## 9. Implementation Notes

Implementations may vary from this logical algorithm as long as they produce the same result. Techniques for reducing sort key length, reducing table sizes, customizing for additional environments, searching, and other topics follow.

### 9.1 Reducing Sort Key Lengths
If applied to **all** sort keys produced by an implementation, these methods can yield significantly shorter, more efficient sort keys while retaining the same ordering.

#### 9.1.1 Eliminating Level Separators
Level separators are not needed between two levels in the sort key **if the weights are properly chosen**. E.g. if all L3 weights are less than all L2 weights, no separator is needed between them. If there is a fourth level, the separator before it needs to be retained. (Example: `càb` with technique 1 → `0706 06D9 06EE 0020 0020 0021 0020 0002 0002 0002 0002`.) While relatively easy to implement, this can interfere with other compression methods.

#### 9.1.2 L2/L3 in 8 Bits
L2 and L3 weights commonly are small values. Where that holds for all possible values, they can be represented as single **8-bit** quantities. (Example combining techniques 1+2 with byte grouping: `07 06 06 D9 06 EE 00 00 20 20 21 20 02 02 02 02`.) The separator has to remain after the primary weight when combining these techniques. If any separators are retained (such as before the fourth level), they need to have the **same width as the previous level**.

#### 9.1.3 Machine Words
The sort key can be represented as an array of different quantities depending on machine architecture. E.g. comparisons as arrays of unsigned **32-bit** quantities may be much faster on some machines. When using arrays of unsigned 32-bit quantities, the original sort key is to be **padded with trailing (not leading) zeros** as necessary. (Example technique 1,2,3: `070606D9 06EE0000 20202120 02020202`.)

#### 9.1.4 Run-Length Compression
Sort keys generally do not differ much in secondary or tertiary weights (lots of repetition); this also occurs with quaternary weights from the shifted parameter; by the structure of CE tables, many weights are never assigned at a given level. These regularities can be exploited to compact length while retaining the same sort sequence:

1. For each level **n**, find the most common value **COMMON** produced at that level for typical strings. For DUCET: `0020` for secondaries (unaccented), `0002` for tertiaries (lowercase/unmarked), `FFFF` for quaternaries (non-ignorables with shifted).
2. Reassign the weights in the CE table at level n to create a **gap of size GAP above COMMON**. (Typically done after values are reduced to a byte range.) Mapping that moves weights up/down to create a gap in a byte range: `w → w + 01 - MIN` for `MIN ≤ w < COMMON`; `w → w + FF - MAX` for `COMMON < w ≤ MAX`. Now weights go from 1 to **MINTOP**, and from **MAXBOTTOM** to MAX. These new unassigned values are used to run-length encode sequences of COMMON weights.
3. When generating a sort key, look for maximal sequences of **m** COMMON values in a row. Let **W** be the weight right after the sequence.
   - If W < COMMON (or there is no W), replace the sequence by a synthetic **low** weight equal to `(MINTOP + m)`.
   - If W > COMMON, replace the sequence by a synthetic **high** weight equal to `(MAXBOTTOM - m)`.
4. The last step is too simple, because synthetic weights must not collide with other values having long strings of COMMON weights. This is done by using a **sequence of synthetic weights**, absorbing as much length into each one as possible. A value **BOUND** is defined between MINTOP and MAXBOTTOM (chosen based on expected frequency of synthetic low vs high weights).
   - If a synthetic low weight would not be less than BOUND, use a sequence of low weights of the form `(BOUND-1)..(BOUND-1)(MINTOP + remainder)`.
   - Similarly, if a synthetic high weight would be less than BOUND, use a sequence of high weights of the form `(BOUND)..(BOUND)(MAXBOTTOM - remainder)`.

This process results in keys that are **never longer than the original**, are generally much shorter, and result in the same comparisons. (Figure 4 example: low weights 01, 02; high weights FE, FF; common weight 77.)

### 9.2 Large Weight Values
If an implementation uses **short integers** (bytes or 16-bit words) to store weights, some weights require **sequences** of those short integers. Sequence lengths can vary: short sequences for common characters, longer for rare characters.

Example: suppose 50,000 supplementary private-use characters are used in an implementation using 16-bit words for primary weights, to be sorted after a character whose primary weight is **X**. Assign all of these characters **dual collation elements** of the form:

```
[.(X+1).zzzz.wwww], [.yyyy.0000.0000]
```

The second CE (the "continuation") does **not** have to be well formed. If there is an element with primary weight `(X+1)`, it also needs to be converted into a dual CE. The private-use characters then sort properly with respect to each other and the rest. The second CE of this dual pair is one of the instances where **ill-formed collation elements are allowed**. The first CE of each pair is well-formed, and the first element only occurs in combination with them. (**It is not permissible for any weight's sequence of units to be an initial sub-sequence of another weight's sequence of units.**) In this way, ordering is preserved w.r.t. other, non-paired CEs.

The continuation technique appears in DUCET for **all implicit primary weights**: `2F00 ; [.FB40.0020.0004][.CE00.0000.0000]` (KANGXI RADICAL ONE).

Level-2 example: suppose 2,000 L2 weights stored using byte values, most requiring at least two bytes. Use 8 lead byte values, storing pairs of CEs of the form `[.yyyy.zz.ww][.0000.nn.00]`. This leaves 248 byte values (minus byte value zero, and some for level separators and run-length compression) available as single-byte L2 weights for as many high-frequency characters, storing single CEs of the form `[.yyyy.zz.ww]`.

> **Note:** Appending and comparing weights in a **backwards level** needs to handle the **most significant bits of a weight first**, even if the bits of that weight are spread out over multiple CEs in the data structure.

### 9.3 Reducing Table Sizes
Data tables for collation of the entire Unicode repertoire can be sizable. Ways to significantly reduce table size in memory (very important implications for implementations):

#### 9.3.1 Contiguous Weight Ranges
Whenever CEs have different primary weights, the ordering of their secondary weights is **immaterial**. Thus all secondaries sharing a single primary can be **renumbered to a contiguous range** without affecting the resulting order. Same technique applies to tertiary weights.

#### 9.3.2 Leveraging Unicode Tables
Because all canonically decomposable characters are decomposed in Step 1.1 (S1.1), **no collation elements need to be supplied for them**. DUCET has over 2,000 of these, but they can all be dropped with no change to ordering (it does omit the 11,172 Hangul syllables). Collation elements for **Han characters** (unless tailored) are algorithmically derived; no CEs need to be stored for them. So only a small fraction of Unicode characters need an explicit CE, cutting memory storage considerably.

Most characters with **compatibility decompositions** can have CEs computed at runtime to save space, duplicating the work done to compute DUCET. Process:
1. Derive the compatibility decomposition (e.g. `2475 PARENTHESIZED DIGIT TWO => 0028, 0032, 0029`).
2. Look up the collation, discarding completely ignorables (e.g. `0028 [*023D.0020.0002]`, `0032 [.06C8.0020.0002]`, `0029 [*023E.0020.0002]`).
3. Set the L3 values according to the table in §10.2 (e.g. L3 → `0004` for each).
4. Concatenate the result (e.g. `2475 [*023D.0020.0004] [.06C8.0020.0004] [*023E.0020.0004]`).

Some characters **cannot** be computed this way and must be filtered out of the default table and given specific values. Example: the long s has a **secondary** difference, not tertiary: `0073 [.17D9.0020.0002]` (s), `017F [.17D9.0020.0004][.0000.013A.0004]` (long s).

#### 9.3.3 Reducing the Repertoire
If characters are not fully supported by an implementation, their code points can be treated **as if they were unassigned**, allowing them to be algorithmically constructed from code point values instead of included in a table (§10.1). This can significantly reduce table size.

#### 9.3.4 Memory Table Size
Applying the above techniques, an implementation can safely pack all data for a CE into a **single 32-bit quantity: 16 for primary, 8 for secondary, 8 for tertiary**. Then applying techniques such as the Two-Stage table approach ("Multistage Tables", Unicode §5.1 Transcoding to Other Standards), the mapping table from characters to CEs can be both fast and small.

### 9.4 Avoiding Zero Bytes
If the resulting sort key is to be a **C-string**, zero bytes must be avoided. This can be done by:
- Using the value `0101₁₆` for the level separator instead of `0000`.
- Preprocessing weight values to avoid zero bytes, e.g. remapping 16-bit weights as `x → 0101₁₆ + (x / 255)*256 + (x % 255)` (and larger weight values analogously).

Where values are limited to 8-bit quantities, zero bytes are even more easily avoided by just using `01` as the level separator (where one is necessary), and mapping weights by `x → 01 + x`.

### 9.5 Avoiding Normalization
Conformant implementations must get the same results as the UCA, but may use different techniques (usually for performance), e.g. avoiding normalizing most/all of an input string in Step 1.

- In a **straightforward** implementation, canonically decomposable characters do not require mappings to CEs because S1.1 decomposes them, so they don't occur in later steps and are irrelevant for CE lookup. E.g. there need not be a mapping for "ü" because it is always decomposed to "u + combining diaeresis".
- In an **optimized** implementation, a canonically decomposable character like "ü" may map directly to the sequence of CEs for the decomposition, **unless there is a contraction defined for that sequence**. Using "CE(c)" for the CE assigned to character "c": `"ü" → CE(u) CE(combining diaeresis)`. For most input strings these mappings can be used directly, without first normalizing.

Issues to handle while such an approach improves performance:
- Typically the easiest way to manage the data is to add mappings for each of the canonically equivalent strings (the "**canonical closure**"). E.g. each of {ᾷ, ᾳ+̀, ῥ+̃, ο+̀+̃, ο+̃+̀} can map to the same CEs.
- These CEs must be in the **same order as if the characters were decomposed using NFD**.
- The easiest approach is to detect sequences in the format known as "**Fast C or D form** (FCD; see UTN5)", and directly look up CEs for characters in such FCD sequences without normalizing them.
- In any difficult cases (sequence not in FCD form, or contractions that cross sequence boundaries), the algorithm can **fall back to doing a full NFD normalization**.

### 9.6 Case Comparisons
In some languages it is common to sort lowercase before uppercase; in others reversed; often dependent on the individual, not standard across a single language. It is **strongly recommended** that implementations provide **parameterization** allowing uppercase to be sorted before lowercase, and provide information as to the standard (if any) for particular countries. See UTS35Collation, "Case Parameters".

### 9.7 Incremental Comparison
For one-off comparison of strings, implementations typically do **not** construct complete sort keys. Instead, an efficient implementation processes collation weights until the **first point at which the outcome is determined** — **incremental comparison**. Example: comparing "azzzzzz" and "byyyyyy", there is generally no need to build sort key values for the six z's and six y's, because the result is apparent after the first character is weighted.

Incremental comparison is **tricky to implement**: care must be taken to handle all potential expansion and contraction mappings correctly. The conformance requirement is simply that the correct comparison be calculated, **as if** the full sort keys had been constructed and compared. CEs can be incrementally generated as needed from two strings and compared with an algorithm producing the same results as comparison of the two sort keys would have; the choice of algorithm depends on the number of comparisons between the same strings.

- Generally **more** efficient than full sort keys if strings are only compared once and are typically dissimilar (differences caught in the first few characters).
- Generally **less** efficient than full sort keys if items are compared multiple times.

> It is **very tricky** to produce an incremental comparison that produces correct results. Some attempted implementations have not even been **transitive**! Be sure to thoroughly test any code for incremental comparison.

### 9.8 Catching Mismatches
Sort keys from **two different tailored collations cannot be compared**, because weights may end up rearranged arbitrarily. To catch this case, implementations can produce a **hash value from the collation data** and **prepend it to the sort key**. Except in extremely rare circumstances, this will distinguish the sort keys; the implementation then has the opportunity to signal an error.

### 9.9 Handling Collation Graphemes
A collation ordering determines a **collation grapheme cluster** (also "collation grapheme" or "collation character"): a sequence of characters treated as a **primary unit** by the ordering. E.g. "ch" is a collation grapheme for a Slovak ordering. These are generally contractions, but may include additional ignorable characters.

Roughly, a collation grapheme cluster is the **longest substring whose corresponding CEs start with a non-zero primary weight, and contain as few other CEs with non-zero primary weights as possible**. In some cases clusters may be **degenerate**: they may have CEs that do not contain a non-zero weight, or may have no non-zero weights at all. Example (collation where "ch" is a contraction and "à" is an expansion containing combining-grave + "a" in unusual order): `<` ab`ch` à>` has clusters: combining-grave (degenerate), "a", "b`", "ch`", "à" (also degenerate, starting with a zero primary weight).

Algorithm to find collation grapheme cluster boundaries:
1. Set `position` = 0, and set a boundary there.
2. If `position` is at the end of the string, set a boundary there, and return.
3. Set `startPosition` = `position`.
4. Fetch the next CE(s) mapped to by the character(s) at `position`, setting `position` to the end of the character(s) mapped.
   - This fetch **must collect CEs, including discontiguous contractions, until no characters are skipped**.
   - It **cannot rewrite the input string** for S2.1.3 (that would invalidate the indexes).
5. If the CE(s) contain a CE with a **non-zero primary weight**, set a boundary at `startPosition`.
6. Loop to step 2.

For information on the use of collation graphemes, see UTS18.

### 9.10 Sorting Plain Text Data Files
When reading data from plain text files for sorting and other processing, characters that serve as **data field separators are stripped before comparing strings**. E.g. line separators (CR and/or LF) are removed from lines of text; commas (and often leading/trailing whitespace) are removed from fields in CSV files. This preprocessing is equivalent to reading records from a spreadsheet or database (where line separators are always removed). As a result, the CE mappings for separator characters are **unused and immaterial** for sorting structured data.

---

## 10. Weight Derivation

Describes the generation of DUCET and the assignment of weights to code points not explicitly mentioned in that table. Uses information derived from the Unicode Character Database (UAX44).

### 10.1 Derived Collation Elements
**Siniform ideographs** — most notably modern CJK (Han) ideographs — and **Hangul syllables** are not explicitly mentioned in the default table. Ideographs are mapped to CEs derived from their Unicode code point value (§10.1.3 Implicit Weights). For derived CEs for Hangul syllables and other Korean collation issues, see §10.1.6.

#### 10.1.1 Handling Ill-Formed Code Unit Sequences
Unicode strings sometimes contain ill-formed code unit sequences. **Such ill-formed sequences must not be interpreted as valid Unicode characters** (see Unicode §3.2 Conformance Requirements). Examples: in UTF-32, a 32-bit value corresponding to a surrogate code point (General_Category Cs) or an out-of-range value (< 0 or > 10FFFF); in UTF-8, misconverted byte values that cannot be interpreted. Implementations may treat such sequences as **error conditions** and respond appropriately (e.g. throwing an exception).

An implementation may also choose **not** to treat ill-formed sequences as errors, but instead give them **explicit weights** (providing determinant comparison results even with ill-formed sequences). However, to avoid security issues, **ill-formed code sequences should not be given an ignorable or variable primary weight**.

Two recommended approaches (based on how character set converters typically handle these):
1. Weight each **maximal ill-formed subsequence** as if it were **U+FFFD REPLACEMENT CHARACTER** (see Unicode §3.9 Unicode Encoding Forms for maximal ill-formed subsequences).
2. Generate an **implicit weight** for any **surrogate code point** as if it were an **unassigned code point**, using the method of §10.1.3.

#### 10.1.2 Unassigned and Other Code Points
Each **unassigned code point** and each other code point not explicitly mentioned in the table is mapped to a **sequence of two collation elements** as described in §10.1.3 (Implicit Weights).

#### 10.1.3 Implicit Weights
Code points without explicit mappings in DUCET are mapped to CEs with **implicit primary weights** that sort **between regular explicit weights and trailing weights**. Within each set represented by a row of the table, code points are sorted in **code point order**.

> **Note:** This method yields implicit weights as **pairs of 16-bit words**, appropriate for UCA+DUCET. Per §9.2, an implementation may use longer or shorter integers (modifying generation of implicit weights appropriately while yielding the same relative order). An implementation might use very different actual weights than DUCET, in which case the "base" weights would have to be adjusted as well.

For each code point **CP** without an explicit CE in DUCET, find the matching row in Table 16 and compute the two 16-bit primary weight units **AAAA** and **BBBB**. **BBBB will always have bit 15 set**, to ensure BBBB is never zero. CP maps to a pair of CEs of this form:

```
[.AAAA.0020.0002][.BBBB.0000.0000]
```

The **allkeys.txt** file specifies the relevant parameters for **siniform ideographic scripts (but not for Han ideographs)** in `@implicitweights` lines (see §12.1). If a fourth or higher weight is used, the same pattern is followed for those weights: set to a **non-zero value in the first CE and zero in the second** (because all distinct code points have a different AAAA/BBBB combination, the exact non-zero value does not matter). **Decomposable characters are excluded** because they are otherwise handled in the UCA.

**Table 16 — Computing Implicit Weights:**

| Type | Subtype | Code Points (CP) | AAAA | BBBB |
|---|---|---|---|---|
| Siniform ideographic scripts | Tangut | Assigned in Block=Tangut OR Block=Tangut_Supplement | `0xFB00` | `(CP - 0x17000) \| 0x8000` |
| | Tangut | Assigned in Block=Tangut_Components OR Block=Tangut_Components_Supplement | `0xFB01` | `(CP - 0x18800) \| 0x8000` |
| | Nushu | Assigned in Block=Nushu | `0xFB02` | `(CP - 0x1B170) \| 0x8000` |
| | Khitan Small Script | Assigned in Block=Khitan_Small_Script | `0xFB03` | `(CP - 0x18B00) \| 0x8000` |
| | Jurchen | Assigned in Block=Jurchen OR Block=Jurchen_Radicals | `0xFB04` | `(CP - 0x18E00) \| 0x8000` |
| | Seal | Assigned in Block=Seal | `0xFB05` | `(CP - 0x3D000) \| 0x8000` |
| Han | Core Han Unified Ideographs | `Unified_Ideograph=True AND ((Block=CJK_Unified_Ideographs) OR (Block=CJK_Compatibility_Ideographs))` | `0xFB40 + (CP >> 15)` (0xFB40..0xFB41) | `(CP & 0x7FFF) \| 0x8000` |
| Han | All other Han Unified Ideographs | `Unified_Ideograph=True AND NOT ((Block=CJK_Unified_Ideographs) OR (Block=CJK_Compatibility_Ideographs))` | `0xFB80 + (CP >> 15)` (0xFB80, 0xFB84..0xFB86) | *(BBBB cell covered by the Han row's `rowspan` → same as Core Han: `(CP & 0x7FFF) \| 0x8000`)* |
| Unassigned | Any other code point | — | `0xFBC0 + (CP >> 15)` (0xFBC0..0xFBE1) | *(same pattern; BBBB bit 15 set)* |

> **Correction note (Rev 55):** In Table 16, the highest possible AAAA value for Han characters was corrected from `0xFB85` to `0xFB86`, for Han characters starting from U+30000. The "All other Han Unified Ideographs" AAAA range is `0xFB80, 0xFB84..0xFB86`. The BBBB cell for the "All other Han" row is spanned by the Han row (rowspan), so BBBB = `(CP & 0x7FFF) | 0x8000` for Han Core, Han Other, and Unassigned.

> **Note (CTT):** The Common Template Table (CTT) in ISO/IEC 14651 uses the weight derivation in Table 16 for implicit weights, but uses **symbolic** values instead of precise 16-bit words. For the CTT, take the hex value in the "AAAA" column prefixed with the letter **"R"**, and the hex value in the "BBBB" column prefixed with **"T"**, to create a pair of weight symbols. Example for U+4E00: UCA computes `[.FB40.0020.0002][.CE00.0000.0000]`; the corresponding CTT tailoring entry is `<U4E00> "<RFB40><TCE00>";<BASE>;<MIN>;<SFFFF>` (CJK UNIFIED IDEOGRAPH-4E00).

#### 10.1.4 Trailing Weights
In DUCET, the primary weights from **FC00 to FFFC** (near the top of the range of primary weights) are **available for use as trailing weights**.

In many writing systems, the convention for collation is to order by **syllables** (or similar units). A good approximation to syllabic ordering can be obtained in UCA by weighting **initial elements** of syllables in the appropriate primary order, followed by **medial elements** (such as vowels), followed by **final elements**, if any. DUCET default weights are assigned according to this principle for many scripts. This handles syllables within a given script fairly well, but **unexpected results can occur when syllables of different lengths are adjacent to characters with higher primary weights**.

Example: `{G}{A}{K}` vs `{G}{A}事` (U+4E8B, a CJK ideograph with high primary weight). In Case 1, `{G}{A}{K}` comes after `{G}{A}`; in Case 2 it comes **before**. The order of these two syllables would be **reversed** when each is followed by a CJK ideograph with a high primary weight. This unexpected behavior can be avoided by using **trailing weights** to tailor the non-initial letters in such syllables. Trailing weights, by design, have **higher values than the primary weights for characters in all scripts, including the implicit weights used for CJK ideographs**. Thus if `{K}` is tailored with a trailing weight, it has a higher weight than any CJK ideograph, and the relative order of `{G}{A}{K}` and `{G}{A}` is not affected by a following CJK ideograph.

#### 10.1.5 Reserved Weights
In DUCET, the primary weights from **FFFD to FFFF** (at the very top of the range of primary weights) and the **lowest primary weight 0200** are **reserved for special collation elements**.

- **U+FFFD REPLACEMENT CHARACTER** maps to a CE with the **fixed primary weight `FFFD`**, thus ensuring it is **not a variable collation element**. This means implementations using U+FFFD as a replacement for ill-formed code unit sequences will **not** have those replacement characters ignored in collation.
- The **noncharacter U+FFFE** maps to a CE with the **fixed lowest primary weight `0200`**. Its primary weight is **not "variable"**: U+FFFE must **not** become ignorable in alternate handling / variable weighting. On the identical level, a **minimal, unique weight must be emitted for U+FFFE** as well. This allows for **Merging Sort Keys** within code point space.
  - Example: when sorting names in a database, a sortable string can be formed with `last_name + '\uFFFE' + first_name`. These strings sort properly, without ever comparing the last part of a last name with the first part of another first name.
  - For **backwards secondary level sorting**, text **segments** separated by U+FFFE are processed in **forward segment order**, and **within** each segment the secondary weights are compared **backwards**. This is so that such combined strings are processed consistently with merging their sort keys (e.g. by concatenating them level by level with a low separator).
  - **Note:** With unique, low weights on all levels it is possible to achieve `sortkey(str1 + "\uFFFE" + str2) == mergeSortkeys(sortkey(str1), sortkey(str2))`. When that is not necessary, the code can be a little simpler (no special handling for U+FFFE except for backwards-secondary), sort keys can be a little shorter (when using compressible common non-primary weights for U+FFFE), and another low weight can be used in tailorings.
- The **noncharacter U+FFFF** maps to a CE with the **fixed highest primary weight `FFFF`**. The assignment of highest primary weight for this noncharacter makes possible the reliable specification of a range of strings, e.g. `"Sch" ≤ X ≤ "Sch\uFFFF"`, to include all strings starting with "Sch" or equivalent.

#### 10.1.6 Hangul Collation
The Hangul script for Korean is in a rather unique position, because of its large number of **precomposed syllable characters**, and because those precomposed characters are the normal (NFC) form of interchanged text. For Hangul syllables to sort correctly, either the DUCET table must be tailored or both the UCA algorithm and the table must be tailored. The essential problem results from the fact that Hangul syllables can also be represented with a sequence of **conjoining jamo** characters, and because syllables represented that way may be of **different lengths**, with or without a trailing consonant jamo. That introduces the **trailing weights problem** (§10.1.4). This section describes several approaches implementations may take for tailoring to deal with the trailing weights problem for Hangul.

> **Note:** The UTC recognizes it would be preferable if a single "best" approach could be standardized and incorporated into the UCA algorithm and DUCET table. However, picking a solution requires working out a common approach with ISO SC2, which takes considerable time. In the meantime, implementations can choose among the various approaches discussed here.

The discussion uses definitions/abbreviations from Unicode §3.12 (Conjoining Jamo Behavior). A special symbol (Ⓗ) is introduced to indicate a **terminator weight**. Conventions: Leading consonant **L** → weight W_L; Vowel **V** → weight W_V; Trailing consonant **T** → weight W_T; Terminator weight **-** → Ⓗ.

**Simple Method:** The UCA requires that Hangul syllables be decomposed. However, if the weight table is tailored so that the primary weights for Hangul jamo are adjusted, then the Hangul syllables can be left as single code points and treated much like CJK ideographs. The adjustment:
- Tailor each **L** to have a primary weight corresponding to the **first Hangul syllable starting with that jamo**.
- Tailor all **Vs and Ts to be ignorable at the primary level**.

The net effect provides a Hangul collation approximately equivalent to one of the more complex methods below. This may be sufficient where individual jamo are not generally expected.

Three more complex and complete methods are spelled out below. Each can correctly represent the ordering of all Hangul syllables, for both modern Korean and Old Korean. However, there are implementation trade-offs (e.g. substantially longer sort keys cause performance degradations and database index bloat). If the repertoire of supported Hangul syllables is limited to those required for modern Korean (LV or LVT form), each method becomes simpler to implement.

**Data Method:**
- Tailor the **Vs and Ts to be Trailing Weights**, with the ordering **T < V**.
- Tailor each sequence of **multiple L's** that occurs in the repertoire as a **contraction**, with an independent primary weight after any prefix's weight.
- Example: if L₁ has primary weight 555 and L₂ has 559, then the sequence L₁L₂ would be treated as a contraction and given a primary weight chosen from the range **556 to 558**.
- Ordering: X_b < L < X_a < T < V (where X_b are scripts sorted before Hangul, X_a after).
- Disadvantages: weights for T and V are separated from those of L (can cause problems for sort key compression); a combination of LL outside the contraction table will not sort properly.

**Terminator Method:**
- Add an **internal terminator primary weight (Ⓗ)**.
- Tailor all jamo so that **Ⓗ < T < V < L**.
- Algorithmically add the terminator primary weight (Ⓗ) to the end of every standard Korean syllable block.
- (Parsing Hangul data into standard Korean syllable blocks: Unicode UAX29 §8, "Hangul Syllable Boundary Determination".)
- Ordering: Ⓗ < X_b < T < V < L < X_a.
- Disadvantages: an extra weight is added to all Hangul syllables, increasing sort key length by roughly **40%**; the terminator weight is **non-contiguous** and can disable sort key compression.

**Interleaving Method:**
- Requires tailoring **both** the DUCET table and the way the algorithm handles Korean text.
- Generate a tailored weight table by assigning an **explicit primary weight to each precomposed Hangul syllable character, with a 1-weight gap between each one** (see §10.2 Large Weight Values / §9.2).
- Separately define a small, internal table of jamo weights (separate from the tailored weight table, used only when processing standard Korean syllable blocks):
  - Give each jamo a **1-byte weight**.
  - Add an internal **terminator 1-byte weight (Ⓗ)**.
  - Assign these values so that: **Ⓗ < T < V < L**.
- When processing a string to assign collation weights, whenever a substring of jamo and/or precomposed Hangul syllables is encountered, break it into standard Korean syllable blocks. For each syllable:
  - If canonically equivalent to one of the precomposed Hangul syllable characters, assign the weight based on the **tailored weight table**.
  - If not canonically equivalent to a precomposed syllable, assign a weight sequence by: (a) find the **greatest precomposed Hangul syllable** that the parsed standard Korean syllable block is greater than (the "base syllable"); (b) take the weight of the base syllable from the tailored weight table and **increment by one** (the gap weight); (c) concatenate a weight sequence consisting of the **gap weight**, followed by a **byte weight for each jamo** in the decomposed representation of the standard Korean syllable block, followed by the byte for the **terminator weight**.
- The interleaving method is somewhat more complex than the others, but produces the **shortest sort keys for all precomposed Hangul syllables**, so for normal text it will have the shortest sort keys. If there were a large percentage of ancient Hangul syllables, the sort keys would be longer than other methods.

### 10.2 Tertiary Weight Table
In DUCET, characters are given tertiary weights according to **Table 17**. The **Decomposition Type** is from the Unicode Character Database (UAX44). The **Case or Kana Subtype** entry refers either to a case distinction or to a specific list of characters. The weights are from **MIN = 2** to **MAX = 1F₁₆**, **excluding 7** (not used for historical reasons). The MAX value `1F` was used for some trailing collation elements (began with UCA version 9 / Unicode 3.1.1, continued until UCA version 6.2; **no longer used in the DUCET**).

The Samples show some minimal values distinguished by the different weights; all values are distinguished. Samples have empty cells when there are no (visible) values showing a distinction.

**Table 17 — Tertiary Weight Assignments** (Decomposition Type / Case or Kana Subtype → Weight):
- `NONE` → `0x0002` (samples: i, ﺏ, ), mw, 1/2)
- `<wide>` → `0x0003` (﹉)
- `<compat>` → `0x0004` (ⅰ, ͥ)
- `<font>` → `0x0005` (ℹ)
- `<circle>` → `0x0006` (Ⓒ)
- `!unused!` → `0x0007` (not used)
- `NONE` / Uppercase → `0x0008` (I, MW)
- `<wide>` / Uppercase → `0x0009` (Ｉ）)
- `<compat>` / Uppercase → `0x000A` (Ⅰ)
- `<font>` / Uppercase → `0x000B` (ℑ)
- `<circle>` / Uppercase → `0x000C` (Ⓒ)
- `<small>` / small hiragana (3041, 3043, …) → `0x000D` (゙)
- `NONE` / normal hiragana (3042, 3044, …) → `0x000E` (゚)
- `<small>` / small katakana (30A1, 30A3, …) → `0x000F` (ｧﾞ)
- `<narrow>` / small narrow katakana (FF67..FF6F) → `0x0010` (ｦ)
- `NONE` / normal katakana (30A2, 30A4, …) → `0x0011` (ｨ)
- `<narrow>` / narrow katakana (FF71..FF9D), narrow hangul (FFA0..FFDF) → `0x0012` (ｱ)
- `<circle>` / circled katakana (32D0..32FE) → `0x0013` (㋐)
- `<super>` → `0x0014` (⁾)
- `<sub>` → `0x0015` (₎)
- `<vertical>` → `0x0016` (︶)
- `<initial>` → `0x0017` (⺑)
- `<medial>` → `0x0018` (⺒)
- `<final>` → `0x0019` (⺐)
- `<isolated>` → `0x001A` (⺏)
- `<noBreak>` → `0x001B`
- `<square>` → `0x001C` (〽)
- `<square>, <super>, <sub>` / Uppercase → `0x001D` (〿)
- `<fraction>` → `0x001E` (½)
- `n/a` (MAX value) → `0x001F`

The `<compat>` weight `0x0004` is given to characters that do not have more specific decomposition types. It includes superscripted and subscripted combining letters, e.g. U+0365 COMBINING LATIN SMALL LETTER I and U+1DCA COMBINING LATIN SMALL LETTER R BELOW. These combining letters occur in abbreviations in Medieval manuscript traditions.

---

## 11. Searching and Matching

Language-sensitive searching and matching are closely related to collation. **Strings that compare as equal at some strength level should be matched** when doing language-sensitive matching. E.g. at primary strength, "ß" would match "ss" per the UCA, and "aa" would match "å" in a Danish tailoring. The main difference from collation comparison is that **ordering is not important**.

The basic operation is **matching**: determining whether string X matches string Y. Other operations built on this:
- **Y contains X** when there is some substring of Y that matches X.
- **A search for X in Y succeeds** if Y contains X.
- **Y starts with X** when some initial substring of Y matches X.
- **Y ends with X** when some final substring of Y matches X.

The collation settings determine the results of the matching operation (§8.1 Parametric Tailoring). Users need to be able to modify parameters such as locale or comparison strength. Setting strength to exclude differences at Level 3 has the effect of ignoring case and compatibility format distinctions when matching; excluding differences at Level 2 also ignores accentual distinctions.

Conceptually, a string matches some target where a substring of the target has the same sort key, but there are complications:
- **Lengths of matching strings may differ** ("aa" and "å" match in Danish).
- Because of **ignorables** (at different levels), there are different possible positions where a string matches, depending on attribute settings. E.g. if hyphens are ignorable, "abc" will match "abc", "ab-c", "abc-", "-abc-", etc.
- If the collator has **contractions** and a contraction spans the boundary of the match, whether it is considered a match may depend on user settings (like a "Whole Words" option). E.g. in a language where "ch" is a contraction with a different primary from "c", "bac" would not match in "bach" (given the proper user setting).
- **Combining character sequences** may need to be taken into account. Users may not want a search for "abc" to match in "…abç…" (cedilla on the c). May depend on language and user customization; a useful technique is discussed in §11.2 Asymmetric Search.
- The above two conditions can be considered part of a general condition: "**Whole Characters Only**" (similar to "Whole Words Only"). (See UAX29, UTS18.)
- If matching does **not** check for "Whole Characters Only," other complications may occur. E.g. P = "x^", Q = "x ¸". Because the cedilla and circumflex can be written in arbitrary order and still be equivalent, one would expect to find a match for P in Q. A **canonically-equivalent matching** process requires **special processing at the boundaries** to check for situations like this. (It does not require such special processing within P or the substring of Q, because collation is defined to observe canonical equivalence.)

Definitions used to provide a clear definition of searching and matching that deal with these complications:

- **DS1.** Define **S[start,end]** to be the substring of S that includes the character **after** the offset `start` up to the character **before** offset `end`. E.g. if S is "abcd", then S[1,3] is "bc". Thus S = S[0,length(S)].
- **DS1a.** A **boundary condition** is a test imposed on an offset within a string. An example includes Whole Word Search, as defined in UAX29.

The tailoring parameter **match-boundaries** specifies constraints on matching (§8.1). **match-boundaries=whole-character** requires that the start and end of a match each be on a **grapheme boundary**. **match-boundaries=whole-word** further requires that the start and end each be on a **word boundary** as well. (See UAX29.) By using grapheme-complete conditions, contractions and combining sequences are not interrupted except in edge cases; this also avoids the need to present visually discontiguous selections to the user (except for BIDI text).

Suppose there is a collation C, a pattern string P, a target string Q, and a boundary condition B. C has some particular set of attributes (strength setting, choice of variable weighting).

- **DS2.** The pattern string **P has a match at Q[s,e]** according to collation C if C generates the **same sort key for P as for Q[s,e]**, and the offsets `s` and `e` meet the boundary condition B. One can also say P has a match in Q according to C.
- **DS3.** The pattern string P has a **canonical match** at Q[s,e] according to collation C if there is some **Q' that is canonically equivalent to Q[s,e]**, and P has a match in Q'.
  - Example: P = "Å", Q = "...Aⷠ̀ⷠǀ...". There would **not** be a match for P in Q, but there **would** be a canonical match, because P does have a match in "Aⷠǀⷠ̀", which is canonically equivalent to "Aⷠ̀ⷠǀ". However, it is not commonly necessary to use canonical matches, so this definition is only supplied for completeness.

Each of the following is a qualification of DS2 or DS3:
- **DS3a.** The match is **grapheme-complete** if B requires that the offset be at a grapheme cluster boundary. (Whole Word Search per UAX29 is grapheme complete.)
- **DS4.** The match is **minimal** if there is **no match at Q[s+i, e-j]** for any i and j such that i ≥ 0, j ≥ 0, and i + j > 0. (P has a minimal match at Q[s,e].)
- **DS4a.** A **medial** match is determined by: (1) Determine the minimal match for P at Q[s,e]; (2) Determine the "minimal" pattern P[m,n] by finding the largest m such that P[m,len(P)] matches P, then the smallest n such that P[m,n] matches P; (3) Find the smallest s' ≤ s such that Q[s',s] is canonically equivalent to P[m',m] for some m'; (4) Find the largest e' ≥ e such that Q[e',e'] is canonically equivalent to P[n',n'] for some n'. The medial match is Q[s', e'].
- **DS4b.** The match is **maximal** if there is **no match at Q[s-i, e+j]** for any i and j such that i ≥ 0, j ≥ 0, and i + j > 0. (P has a maximal match at Q[s,e].)

**Figure 5 — Minimal, Medial, and Maximal Matches** (strength set to ignore punctuation and case; format indicates the match):
- Pattern: `*!abc!*` (the `*!` and `!*` are ignored in matching).
- Target Text: `def$!Abc%$ghi`.
- **Minimal Match:** `def$!`**`Abc`**`%$ghi` — the tightest one, because `$!` and `%$` are ignored in the target.
- **Medial Match:** `def$`**`!Abc`**`%$ghi` — includes those characters that are binary equal.
- **Maximal Match:** `def`**`$!Abc%$`**`ghi` — the loosest one, including the surrounding ignored characters.

By using minimal, maximal, or medial matches, the issue with ignorables is avoided. **Medial matches tend to match user expectations the best.** When an additional condition is set on the match, the types (minimal, maximal, medial) are based on the matches that meet that condition.

**Figure 6 — Alternate End Points for Matches:** Pattern `abc`, Strength `primary` (thus ignoring combining marks, punctuation), Text `abc◌̧-◌̊d` (two combining marks, cedilla and ring), Matches `|abc|◌̧|-|◌̊|d` (four possible end points, indicated by `|`). If the condition is **Whole Grapheme**, the matches are restricted to "abc◌̧|-◌̊|d", thus discarding match positions not on a grapheme cluster boundary; in this case the minimal match would be "abc◌̧|-◌̊d".

- **DS6.** The **first forward match** for P in Q starting at `b` is the **least offset s ≥ b** such that for some e, P matches within Q[s,e].
- **DS7.** The **first backward match** for P in Q starting at `b` is the **greatest offset s ≤ b** such that for some e, P matches within Q[s,e].

In DS6 and DS7, matches can be minimal, medial, or maximal; the only requirement is that the combination in use be specified. A possible match can also be rejected on the basis of other conditions (grapheme-complete, Whole Word Search per UAX29). The choice of medial or minimal matches for "starts with"/"ends with" only affects the positioning information for the end of the match or start of the match, respectively.

**Special Cases.** Ideally, the UCA at a secondary level would be compatible with the standard Unicode case folding and removal of compatibility differences, especially for matching. For the vast majority of characters it is compatible, but there are exceptions:
- The UCA maintains compatibility with the **DIN standard** for sorting German by having the German sharp-s (**U+00DF ß** LATIN SMALL LETTER SHARP S) sort as a **secondary difference** with "SS", instead of having ß and SS match at the secondary level.
- **Compatibility normalization (NFKC)** folds stand-alone accents to a combination of space + combining accent. This was not the best approach, but for backwards compatibility cannot be changed in NFKC. UCA takes a better approach to weighting stand-alone accents, but as a result does not weight them exactly the same as their compatibility decompositions.
- **Case folding** maps **iota-subscript (U+0345 combining Greek ypogegrammeni)** to an iota, due to the special behavior of iota-subscript, while the UCA treats iota-subscript as a regular combining mark (secondary collation element).
- When compared to their case and compatibility folded values, UCA compares the following as **different at a secondary level**, whereas other compatibility differences are at a tertiary level: **U+017F** (ſ LATIN SMALL LETTER LONG S, and precomposed characters containing it), **U+1D4C** (ᵌ MODIFIER LETTER SMALL TURNED OPEN E), **U+2D6F** (ⵯ TIFINAGH MODIFIER LETTER LABIALIZATION MARK).

In practice, most of these differences are not important for modern text, with one exception: the German ß. **Implementations should consider tailoring ß to have a tertiary difference from SS, at least when collation tables are used for matching.** Where full compatibility with case and compatibility folding are required, either the text can be preprocessed, or the UCA tables can be tailored to handle the outlying cases.

### 11.1 Collation Folding
Matching can be done using the collation elements directly. However, because matching does not use any ordering information, the same result can be achieved by a **folding**: two strings would fold to the same string **iff** they would match according to the (tailored) collation. E.g. a folding for a Danish collation would map both "Gård" and "gaard" to the same value; a primary-strength folding would map "Resume" and "résumé" to the same value (typically a lowercase string, e.g. "resume").

A comparison between folded strings cannot be used for ordering, but can be applied to searching and matching effectively. The folding data can be smaller (no ordering info); folded strings are typically much shorter than a sort key and human-readable; processing to produce the folding can be faster than creating the sort key.

Example of mappings for a folding using the CLDR tailoring of UCA — Parameters `{locale=da_DK, strength=secondary, alternate=shifted}`:
- `ª → a`, `ａ → a`, `A → a`, `Ａ → a` (map compatibility/tertiary equivalents, such as full-width and superscript characters, to representative character(s))
- `å → aa`, `Å → aa` (map contractions (a + ring above) to equivalent values)

Once the table of such mappings is generated, the folding process is a simple **longest-first match-and-replace**: a string to be folded is first converted to **NFD**, then at each point in the string, the **longest match** from the table is replaced by the corresponding result.

However, **ignorable characters need special handling**. Characters fully ignorable at a given strength level normally map to the empty string. E.g. at `strength=quaternary`, most controls and format characters map to the empty string; at `strength=primary`, most combining marks also map to the empty string. In some contexts, fully ignorable characters may have an effect on comparison, or characters not ignorable at the given strength level may be treated as ignorable:
- **Any discontiguous contractions need to be detected** in the process of folding and handled according to **Rule S2.1** (see §3.3.3 Contractions).
- **An ignorable character may interrupt what would otherwise be a contraction.** E.g. suppose "ch" is a contraction sorting after "h", as in Slovak. In the absence of special tailoring, a CGJ or SHY between the "c" and the "h" prevents the contraction from being formed, and causes "c<CGJ>h" to not compare as equal to "ch". If the CGJ is simply folded away, they would incorrectly compare as equal. (See §8.3.)
- With `alternate=shifted` or `alternate=blanked`, **any (partially) ignorable characters after variable collation elements have their weights reset to zero at levels 1 to 3**, and may thus become fully ignorable. In that context, they would also be mapped to the empty string. (See §4.)

### 11.2 Asymmetric Search
Users often find **asymmetric searching** useful. When doing an asymmetric search, a character (or grapheme cluster) in the query that is **unmarked** at the secondary and/or tertiary levels will match a character in the target that is either marked or unmarked at the same levels, but a character in the query that is **marked** at the secondary and/or tertiary levels will only match a character in the target that is **marked in the same way**.

At a given level, a character is **unmarked** if it has the **lowest collation weight for that level**. For the tertiary level, a plain lowercase 'r' would normally be treated as unmarked, while the uppercase, fullwidth, and circled characters 'R', 'ｒ', 'ⓡ' would be treated as marked. There is an exception for **kana** characters, where the "normal" form is unmarked: `0x000E` for **hiragana** and `0x0011` for **katakana**.

For the secondary level, an unaccented 'e' would be treated as unmarked, while the accented letters 'é', 'è' would (in English) be treated as marked. Thus a lowercase query character matches that character or the uppercase version even if strength is set to tertiary, and an unaccented query character matches that character or any accented version even if strength is set to secondary.

**Asymmetric search with strength = tertiary:**
- Query `resume` → Target Matches: resume, Resume, RESUME, résumé, rèsumè, Résumé, RÉSUMÉ, …
- Query `Resume` → Resume, RESUME, Résumé, RÉSUMÉ, …
- Query `résumé` → résumé, Résumé, RÉSUMÉ, …
- Query `Résumé` → Résumé, RÉSUMÉ, …
- Query `〈‘gone〉` → 〈‘gone〉, 〈’gone〉, 〈‘ごね〉, 〈’ごね〉, …
- Query `〈’gone〉` → 〈’gone〉, 〈’ごね〉, …

**Asymmetric search with strength = secondary:**
- Query `resume` → resume, Resume, RESUME, résumé, rèsumè, Résumé, RÉSUMÉ, …
- Query `Resume` → resume, Resume, RESUME, résumé, rèsumè, Résumé, RÉSUMÉ, …
- Query `résumé` → résumé, Résumé, RÉSUMÉ, …
- Query `Résumé` → résumé, Resume, RESUME, résumé, rèsumè, Résumé, RÉSUMÉ, …
- Query `〈‘gone〉` → 〈‘gone〉, 〈ガねご〉, 〈’gone〉, 〈‘ごね〉, 〈ガねご〉, 〈キねご〉, 〈’ごね〉, 〈キねご〉, …
- Query `〈’gone〉` → 〈’gone〉, 〈キねご〉, …

#### 11.2.1 Returning Results
When doing an asymmetric search, there are many ways results might be returned:
- Return the **next single match** in the text.
- Return an **unranked set of all the matches** in the text (could be used for highlighting all matches on a page).
- Return a set of matches in which each match is **ranked or ordered based on the closeness** of the match. Closeness might be determined as:
  - The **closest** matches are those in which there is **no secondary difference** between query and target; closeness is based on the **number of tertiary differences**.
  - These are followed by matches in which there **is a secondary difference** between query and target, ranked first by **number of secondary differences**, then by **number of tertiary differences**.

---

## 12. Data Files

The data files for each version of UCA are located in versioned subdirectories in the UCA data area. The main data file with the DUCET data for each version is **allkeys.txt**.

- Starting with **Version 3.1.1** of UCA, the data directory also contains **CollationTest.zip**, a zipped file containing conformance test files (§12.2).
- Starting with **Version 6.2.0** of UCA, the data directory also contains **decomps.txt**. This file lists the decompositions used when generating the DUCET. These decompositions are loosely based on the normative decomposition mappings defined in the Unicode Character Database, often mirroring the NFKD form. However, those decomposition mappings are adjusted as part of the input to the generation of DUCET, in order to produce default weights more appropriate for collation. (See the header of decomps.txt for details and file format.)

### 12.1 Allkeys File Format
The **allkeys.txt** file consists of a **version line** followed by a series of **entries**, all separated by newlines. A `#` or `%` and any following characters on a line are **comments**. Whitespace between literals is ignored. Extended BNF description (where "x+" = one or more x's, "x*" = zero or more x's, "x?" = zero or one x, `<char>` is a hexadecimal Unicode code point value, `<weight>` is a hexadecimal collation weight value):

```
<collationElementTable> := <version>
                           <implicitweights>*
                           <entry>+

<version> := '@version' <major>.<minor>.<variant> <eol>
```

The `<version>` line is optionally followed by one or more lines specifying the parameters for computing **implicit primary weights** for some ranges of code points (§10.1.3). An `<implicitweights>` line specifies a range of code points (from which unassigned code points are to be excluded) and the **16-bit primary-weight lead unit** (AAAA in §10.1.3) for the implicit weights. (**New in version 9.0.0.**) Example:

```
@implicitweights 17000..18AFF; FB00 # Tangut and Tangut Components
```

Each `<entry>` is a mapping from character(s) to collation element(s):

```
<entry>       := <charList> ';' <collElement>+ <eol>
<charList>    := <char>+
<collElement> := "[" <alt> <weight> "." <weight> "." <weight> ("." <weight>)? "]"
<alt>         := "*" | "."
```

**Collation elements marked with a `*` are variable.** Every collation element in the table should have the **same number of fields**.

Selected entries from a particular version of the data file (may not match actual values in the current data file):

```
0020 ; [*0209.0020.0002] # SPACE
02DA ; [*0209.002B.0002] # RING ABOVE
0041 ; [.06D9.0020.0008] # LATIN CAPITAL LETTER A
3373 ; [.06D9.0020.0017] [.08C0.0020.0017] # SQUARE AU
00C5 ; [.06D9.002B.0008] # LATIN CAPITAL LETTER A WITH RING ABOVE
212B ; [.06D9.002B.0008] # ANGSTROM SIGN
0042 ; [.06EE.0020.0008] # LATIN CAPITAL LETTER B
0043 ; [.0706.0020.0008] # LATIN CAPITAL LETTER C
0106 ; [.0706.0022.0008] # LATIN CAPITAL LETTER C WITH ACUTE
0044 ; [.0712.0020.0008] # LATIN CAPITAL LETTER D
```

Implementations can also add more customizable levels (§2 Conformance). E.g. an implementation might want to handle the standard Unicode Collation, but also be capable of emulating an EBCDIC multi-level ordering (having a fourth-level EBCDIC binary order).

### 12.2 Conformance Tests
The following files provide conformance tests for the UCA:
- **CollationTest_SHIFTED.txt**
- **CollationTest_NON_IGNORABLE.txt**
- **CollationTest_SHIFTED_SHORT.txt**
- **CollationTest_NON_IGNORABLE_SHORT.txt**

These files are large, and thus packaged in zip format to save download time. The zip file is available in the UCA conformance test data area.

> **Note:** These files test the sort order of an **untailored DUCET table**. If you are using an implementation of the **CLDR Collation Algorithm** with its tailored root collation data (e.g. ICU or a library that uses ICU for collation), then you need to test with files that reflect that sort order. The CLDR collation conformance test files have the same names (except for an added `_CLDR` infix) and structures as the ones here for the DUCET. You can find them in the CLDR GitHub repo in the folder "common/uca", or in the CLDR data file download area, in the "cldr-common-*.zip" file, again in the folder "common/uca". Select the files for the version of CLDR used in the implementation.

**Format.** There are four different files:
- The **shifted vs non-ignorable** files correspond to the two alternate **Variable Weighting** values.
- The **SHORT** versions omit the comments, for more compact storage.

The format is illustrated by the following example:

```
0385 0021;  # (΅ 015D)  GREEK DIALYTIKA TONOS  [0316 015D | 0020 0032 0020 | 0002 0002 0002 |]
```

The part before the semicolon is the hex representation of a sequence of Unicode code points. After the hash mark is a comment (purely informational, may change in the future; currently consists of the characters of the sequence in parentheses, the name of the first code point, and a representation of the sort key for the sequence). The sort key representation is in square brackets; it uses a **vertical bar** for the ZERO separator. Between the bars are the **primary, secondary, tertiary, and quaternary weights** (if any), in hex.

> **Note:** The sort key is purely informational. **UCA does not require the production of any particular sort key**, as long as the results of comparisons match.

**Testing.** The files are designed so each line in the file will order as being **greater than or equal to** the previous one, when using the UCA and the Default Unicode Collation Element Table. A test program can read in each line, compare it to the last line, and signal an error if order is not correct. The exact comparison to use:
1. Read the next line.
2. Parse each sequence up to the semicolon, and convert it into a Unicode string.
3. Compare that string with the string on the previous line, according to the UCA implementation, with **strength = identical level (using S3.10)**.
4. If the last string is **greater than** the current string, then **stop with an error**.
5. Continue to the next line (step 1).

If there are any errors, then the UCA implementation is **not compliant**. These files contain test cases that include **ill-formed strings, with surrogate code points**. Implementations that do not weight surrogate code points the same way as reserved code points may **filter out such lines** in the test cases, before testing for conformance.

---

## Appendix A: Deterministic Sorting

There is often confusion about the terms "stable" or "deterministic" when applied to sorting or comparison. This confusion often leads people to make mistakes in software architecture, or to make choices of language-sensitive comparison options that have significant impact on performance and memory use, yet do not give the results users expect.

### A.1 Stable Sort
A **stable sort** is an algorithm where two records with equal key fields will have the same relative order that they were in before sorting, although their positions relative to other records may change. Importantly, this is a property of the **sort algorithm**, *not* the comparison mechanism.

Examples: **Quicksort is not stable**; **Merge sort is stable** (as is Bubble sort, as typically implemented). (See SortAlg for background; Unstable for a definition of stable sorting.)

Example records: (1, Davis, John), (2, Davis, Mark), (3, Curtner, Fred).
- **Merge sort** on Last_Name only → 3 (Curtner, Fred), 1 (Davis, John), 2 (Davis, Mark). [Stable: records 1 and 2 retain order.]
- **Quicksort** on Last_Name only → 3 (Curtner, Fred), 2 (Davis, Mark), 1 (Davis, John). [Not stable: records 1 and 2 are not in the same order as before.]

A stable sort is often desirable — it allows records to be successively sorted according to different fields and retain the correct lexicographic order. E.g. with a stable sort, an application could sort all records by First_Name, then sort them again by Last_Name, giving the desired results: all records ordered by Last_Name, and where Last_Name values are the same, further subordered by First_Name.

#### A.1.1 Forcing a Stable Sort
A **non-stable** sort algorithm can be forced to produce stable results by comparing the **current record number** (or some other monotonically increasing value) for otherwise equal strings. If such a modified comparison is used, it forces Quicksort to get the same results as a Merge sort. In that case, ignored characters such as Zero Width Joiner (ZWJ) do not affect the outcome. The correct results occur (sorted first by last name, then by first name). If anything, this is what users want when they say they want a **deterministic** comparison. (See §1.6 Merging Sort Keys.)

### A.2 Deterministic Sort
A **deterministic sort** is a sort algorithm that **returns the same results each time**. On the face of it, it would seem odd for any sort algorithm to not be deterministic, but there are examples of real-world sort algorithms that are not.

The key concept: these sort algorithms **are** deterministic when two records have **unequal** fields, but they may return **different results at different times** when two records have **equal** fields.

Examples:
- A classic Quicksort takes the first element as the pivot element; it performs badly with input data that is already (or mostly) sorted. A **randomized Quicksort** (random pivot) can on average be faster. Because of the random selection, different outputs can result from exactly the same input: the algorithm is **not deterministic**.
- **Multiprocessor sort algorithms** can be non-deterministic: work of sorting different blocks is farmed out to different processors and merged back together; the ordering of records with equal fields might differ according to when different processors finish different tasks.

> **Note:** A deterministic sort is **weaker than a stable sort**. A stable sort is always deterministic, but not vice versa. Typically, when people say they want a deterministic sort, they really mean they want a **stable** sort.

### A.3 Deterministic Comparison
A **deterministic comparison** is different than either a stable sort or a deterministic sort; it is a property of a **comparison function**, not a sort algorithm. This is a comparison where strings that do **not** have identical binary contents (optionally, after some process of normalization) will compare as **unequal**. A deterministic comparison is sometimes called a **stable** (or **semi-stable**) comparison.

There are many people who confuse a deterministic comparison with a deterministic (or stable) sort, but this ignores the fundamental difference between a comparison and a sort. A comparison is used by a sort algorithm to determine the relative ordering of two fields. **Using a deterministic comparison cannot cause a sort to be deterministic, nor to be stable.** Whether a sort is deterministic or stable is a property of the sort algorithm, not the comparison function.

#### A.3.1 Avoid Deterministic Comparisons
A deterministic comparison is generally **not good practice**:
1. It has a certain **performance cost** in comparison, and a quite substantial impact on **sort key size**. (E.g. ICU language-sensitive sort keys are generally about the size of the original string, so appending a copy of the original string to force a deterministic comparison generally **doubles** the size of the sort key.) A database using these sort keys will use more memory and disk space and thus may have reduced performance.
2. A deterministic comparison function **does not affect the order of equal fields**. Even if used, the order of equal fields is not guaranteed in the Quicksort example, because the two records have identical Last_Name fields. It does not make a non-deterministic sort into a deterministic one, nor a non-stable sort into a stable one.
3. A deterministic comparison is often **not what is wanted**, when people look closely at the implications. This is especially the case when the key fields are not guaranteed to be unique according to the comparison function, as is the case for collation where some variations are ignored.

Illustration: suppose record 2's last name contains a format control character such as a Zero Width Joiner (ZWJ, used to request ligatures on display). There is no visible distinction in the forms (the font has no ligatures for these sequences of Latin letters). The default UCA collation weighting causes the ZWJ to be — correctly — ignored in comparison, since it should only affect rendering. However, if that comparison is changed to be deterministic (by appending the binary values for the original string), then **unexpected results** will occur (the Da(ZWJ)vis record sorts differently). Typically, when people ask for a deterministic comparison, they actually want a **stable sort** instead.

#### A.3.2 Forcing Deterministic Comparisons
One can produce a deterministic comparison function from a non-deterministic one (pseudo-code):

```
int new_compare (String a, String b) {
  int result = old_compare(a, b);
  if (result == 0) {
    result = binary_compare(a, b);
  }
  return result;
}
```

Programs typically also provide the facility to generate a **sort key**, a sequence of bytes generated from a string in alignment with a comparison function. Two sort keys will binary-compare in the same order as their original strings. The simplest means to create a deterministic sort key aligned with the above `new_compare` is to **append a copy of the original string to the sort key**:

```
byteSequence new_sort_key (String a) {
  return old_sort_key(a) + SEPARATOR + toByteSequence(a);
}
```

Because sort keys and comparisons must be aligned, a sort key generator is deterministic **if and only if** a comparison is. Some collation implementations offer the inclusion of the **identical level** in comparisons and in sort key generation, **appending the NFD form of the input strings**. Such a comparison is deterministic **except that it ignores differences among canonically equivalent strings**.

### A.4 Stable and Portable Comparison
A few other terms worth mentioning (also subject to considerable confusion):

- A **stable comparison** is one that does **not change over successive software versions**. That is, as an application uses successive versions of an API, with the same "settings" (such as locale), it gets the same results.
- A **stable sort key generator** is one that generates the **same binary sequence over successive software versions**.

> **Warning:** If the sort key generator is stable, then the associated comparison will necessarily be. However, the **reverse is not guaranteed**. Trivial example: suppose the new version of the software always adds the byte `0xFF` at the start of every sort key. The results of any comparison of any two new keys would be identical to the results of the comparison of any two corresponding old keys. However, the bytes have changed, and the comparison of old and new keys would give different results. Thus there can be a **stable comparison, yet an associated non-stable sort key generator**.

- A **portable comparison** is where corresponding APIs for comparison produce the same results **across different platforms**. That is, if an application uses the same "settings" (such as locale), it gets the same results.
- A **portable sort key generator** is where corresponding sort key APIs produce **exactly the same sequence of bytes across different platforms**.

> **Warning:** As above, a comparison may be portable without the associated sort key generator being portable.

Ideally, all products would have the same string comparison and sort key generation for, say Swedish, and thus be portable. For historical reasons, this is not the case. Even if the main letters sort the same, there will be differences in the handling of other letters, or of symbols, punctuation, and other characters. Some libraries offer portable comparison (such as ICUCollator), but in general the results of comparison or sort key generation may vary significantly between different platforms.

In a closed system, or in simple scenarios, portability may not matter. In other circumstances, differences can lead to **data corruption**. E.g. suppose two implementations do a database query for records between a pair of strings; if the collation is different in the least way, they can get different data results. Financial data might be different, e.g. if a city is included in one query on one platform and excluded from the same query on another platform.

---

## Appendix B: Synchronization with ISO/IEC 14651

The UCA is maintained in **synchronization** with the International Standard, **ISO/IEC 14651**. Although the presentation and text of the two standards are rather distinct, the approach toward the architecture of multi-level collation weighting and string comparison is closely aligned. In particular, the synchronization between the two standards is built around the **data tables** which define the default (or tailorable) weights. The UCA adds many additional specifications, implementation guidelines, and test cases, over and above the synchronized weight tables. This relationship is similar to that maintained between the Unicode Standard and ISO/IEC 10646.

For each version of the UCA, the **DUCET** is constructed based on the repertoire of the corresponding version of the Unicode Standard. The synchronized version of ISO/IEC 14651 has a **Common Template Table (CTT)** built for the same repertoire and ordering. The two tables are constructed with a **common tool**, to guarantee identical default (or tailorable) weight assignments. The CTT for ISO/IEC 14651 is constructed using **only symbols**, rather than explicit integral weights, and with the **Shifted option** for variable weighting. The detailed description of the syntax of the CTT, as well as the specification of how the symbols are interpreted and then used to weight strings for collation ordering, can be found in ISO/IEC 14651.

The detailed synchronization points between versions of UCA and published editions (or amendments) of ISO/IEC 14651 are shown in **Table 18**. The column labeled "CTT Name" is the normative name of the CTT. Through the 6th edition of ISO/IEC 14651, that name was published in each new edition of ISO/IEC 14651 or its published amendments. The text of that CTT, and a parallel version of each table translated into French, is available from the ISO Standards Maintenance Portal. For **Version 16.0** of the UCA, a corresponding version of the CTT is posted at the Unicode website at `https://www.unicode.org/Public/CTT/16.0.0/`. Starting with **Version 17.0**, the CTT can always be found at `https://www.unicode.org/Public/latest/uca/`. Rather than having a normative table name published in a new edition of ISO/IEC 14651, the CTT is labeled and can be referred to by the corresponding UCA version number.

**Table 18 — UCA and ISO/IEC 14651** (UCA Version / UTS #10 Date / DUCET File Date / ISO/IEC 14651 Reference / CTT Name / CTT Permalink):

| UCA Version | UTS #10 Date | DUCET File Date | ISO/IEC 14651 Reference | CTT Name |
|---|---|---|---|---|
| 18.0.0 | 2026-08-31 | 2026-08-25 | 14651:2025 (7th ed.) | CTT_V18_0 |
| 17.0.0 | 2025-08-13 | 2025-07-23 | 14651:2025 (7th ed.) | CTT_V17_0 |
| 16.0.0 | 2024-08-22 | 2024-04-25 | --- | CTT_V16_0 |
| 15.1.0 | 2023-08-14 | 2023-05-09 | --- | --- |
| 15.0.0 | 2022-08-26 | 2022-08-09 | --- | --- |
| 14.0.0 | 2021-08-27 | 2021-07-10 | --- | --- |
| 13.0.0 | 2020-02-07 | 2020-01-28 | 14651:2020 (6th ed.) | ISO 14651_2020_TABLE1 |
| 12.1.0 | 2019-04-26 | 2019-04-01 | --- | --- |
| 12.0.0 | 2019-03-04 | 2019-01-25 | --- | --- |
| 11.0.0 | 2018-05-10 | 2018-02-10 | --- | --- |
| 10.0.0 | 2017-05-26 | 2017-04-26 | 14651:2018 (5th ed.) | ISO 14651_2017_TABLE1 |
| 9.0.0 | 2016-05-18 | 2016-05-16 | 14651:2016 Amd 1 | ISO 14651_2016_TABLE1 |
| 8.0.0 | 2015-06-01 | 2015-02-18 | 14651:2016 (4th ed.) | ISO 14651_2015_TABLE1 |
| 7.0.0 | 2014-05-23 | 2014-04-07 | 14651:2011 Amd 2 | ISO 14651_2014_TABLE1 |
| 6.3.0 | 2013-08-13 | 2013-05-22 | --- | --- |
| 6.2.0 | 2012-08-30 | 2012-08-14 | --- | --- |
| 6.1.0 | 2012-02-01 | 2011-12-06 | 14561:2011 Amd 1 | ISO 14651_2012_TABLE1 |
| 6.0.0 | 2010-10-08 | 2010-08-26 | 14561:2011 (3rd ed.) | ISO 14651_2010_TABLE1 |
| 5.2.0 | 2009-10-08 | 2009-09-22 | --- | --- |
| 5.1.0 | 2008-03-28 | 2008-03-04 | 14561:2007 Amd 1 | ISO 14651_2008_TABLE1 |
| 5.0.0 | 2006-07-10 | 2006-07-14 | 14561:2007 (2nd ed.) | ISO 14651_2006_TABLE1 |
| 4.1.0 | 2005-05-05 | 2005-05-02 | 14561:2001 Amd 3 | ISO 14651_2005_TABLE1 |
| 4.0.0 | 2004-01-08 | 2003-11-01 | 14561:2001 Amd 2 | ISO 14651_2003_TABLE1 |
| 9.0 (= 3.1.1) | 2002-07-16 | 2002-07-17 | 14561:2001 Amd 1 | ISO 14651_2002_TABLE1 |
| 8.0 (= 3.0.1) | 2001-03-23 | 2001-03-29 | 14561:2001 | ISO 14651_2000_TABLE1 |
| 6.0 (= 2.1.9) | 2000-08-31 | 2000-04-18 | --- | --- |
| 5.0 (= 2.1.9) | 1999-11-22 | 2000-04-18 | --- | --- |

(For the 1st through the 6th edition, see links at the ISO Standards Maintenance Portal for ISO/IEC 14651.)

---

## Migration Issues

This section summarizes important migration issues which may impact implementations of the UCA when they are updated to a new version.

**UCA 18.0.0 from UCA 17.0.0 (or earlier):**
- **U+FFFE** maps to a collation element with the **lowest primary weight**, which is now **not variable**, with a **minimal, unique weight on identical level**, and with **special handling for backwards secondary level sorting** (§10.1.5). Implementations of the CLDR collation algorithm already do this.
- **Jurchen and Seal** are additional siniform ideographic scripts given implicit primary weights similar to Han ideographs (§10.1.3). The parameters for the weight computation are specified in allkeys.txt (§12.1 Allkeys File Format).
- The **Shift-Trimmed** option has been **removed** from §4 Variable Weighting. Implementers of this option may instead use the **Shifted** option with `strength=tertiary`.

**UCA 13.0.0 from UCA 12.1.0 (or earlier):**
- **Khitan Small Script** is a siniform ideographic script given implicit primary weights similar to Han ideographs (§10.1.3); parameters specified in allkeys.txt (§12.1).
- An additional block has been added to the ranges for calculating implicit weights for the **Tangut** script.

**UCA 10.0.0 from UCA 9.0.0 (or earlier):**
- **Nǚshu** is a siniform ideographic script given implicit primary weights similar to Han ideographs (§10.1.3); parameters specified in allkeys.txt (§12.1).

**UCA 9.0.0 from UCA 8.0.0 (or earlier):**
- **Tangut** is a siniform ideographic script given implicit primary weights similar to Han ideographs (§10.1.3); parameters specified in allkeys.txt (§12.1).

**UCA 8.0.0 from UCA 7.0.0 (or earlier):**
- **Contractions for Cyrillic accented letters** have been removed from the DUCET, except for **Љ and љ (U+0419 & U+0439 Cyrillic letter short i)** and their decomposition mappings. This should improve performance of Cyrillic string comparisons and simplify tailorings. Existing per-language tailorings need to be adjusted: appropriate contractions need to be added, and suppressions of default contractions that are no longer present can be removed.

**UCA 7.0.0 from UCA 6.3.0 (or earlier):**
- There are a number of clarifications to the text that people should revisit, to make sure their understanding is correct. These are listed in the Modifications section.

**UCA 6.3.0 from UCA 6.2.0 (or earlier):**
- A claim of conformance to **C6** (UCA parametric tailoring) from earlier versions is to be interpreted as a claim of conformance to **LDML parametric tailoring** (see UTS35Collation, "Setting Options").
- The **IgnoreSP** option for variable weighted characters has been **removed**. Implementers of this option may instead refer to CLDR Shifted behavior.
- **U+FFFD** is mapped to a collation element with a **very high primary weight**. This changes the behavior of ill-formed code unit sequences if they are weighted as if they were U+FFFD. When using the Shifted option, ill-formed code units are **no longer ignored**.
- **Fourth-level weights** have been **removed** from the DUCET. Parsers of allkeys.txt may need to be modified. If an implementation relies on the fourth-level weights, they can be computed according to the derivation described in UCA version 6.2.
- **CLDR root collation data files** have been moved from the UCA data directory (where they were combined into a CollationAuxiliary.zip) to the **CLDR repository** (see UTS35Collation, "Root Collation Data Files").

**UCA 6.2.0 from UCA 6.1.0 (or earlier):**
- There are a number of clarifications to the text that people should revisit (listed in the modifications section).
- Users of the conformance test data files need to adjust their test code (see CollationTest.html documentation file).

**UCA 6.1.0 from UCA 6.0.0 (or earlier):**
- A new **IgnoreSP** option for variable weighted characters has been added. Implementations may need to be updated to support this additional option.
- Another option for parametric tailoring, **reorder**, has been added. Although parametric tailoring is not a required feature of UCA, it is used by UTS35Collation, and implementers should be aware of its implications.

**UCA 6.0.0 from UCA 5.2.0 (or earlier):**
- **Ill-formed code unit sequences** are no longer required to be mapped to `[.0000.0000.0000]` when not treated as an error; instead, implementations are **strongly encouraged not to give them ignorable primary weights, for security reasons**.
- **Noncharacter code points** are also no longer required to be mapped to `[.0000.0000.0000]`, but are given **implicit weights** instead.
- The addition of a new range of CJK unified ideographs (**Extension D**) means that some implementations may need to change hard-coded ranges for ideographs.

**UCA 5.2.0 from UCA 5.1.0 (or earlier):**
- The clarification of implicit weight **BASE values** in §10.1.3 means that any implementation which weighted unassigned code points in a CJK unified ideograph block as if they were CJK unified ideographs will need to change.
- The addition of a new range of CJK unified ideographs (**Extension C**) means that some implementations may need to change hard-coded ranges for ideographs.

---

## Modifications

The following summarizes modifications from the previous version of this document.

**Revision 55:**
- **Reissued** for Unicode 18.0.0.
- Added **implicit weighting for Jurchen and Seal** in Table 10, Computing Implicit Weights.
- Updated data file references to point to new locations for Version 18.0.0.
- Added explanation in **Tibetan and Well-Formedness of DUCET** regarding the addition of **10 Tibetan contractions** to maintain the well-formedness of DUCET.
- Separated out a subsection of **Reserved Weights** and added an explanation of the special handling of weights for noncharacters **U+FFFE and U+FFFF**.
- Algorithm step **S3.6** (backwards at level L) has been modified for the new collation semantics of **U+FFFE**.
- Added note re abbreviation of "collation element" as "**CE**" in UTS10-D2.
- Adjusted text in **Large Weight Values** and **Avoiding Normalization**.
- The **Shift-Trimmed** option has been removed from §4 Variable Weighting.
- In **Table 16**, Computing Implicit Weights, corrected the highest possible **AAAA** value for Han characters from `0xFB85` to `0xFB86`, for Han characters starting from U+30000.

Previous revisions can be accessed with the "Previous Version" link in the header.

---

## GOTCHAS / EASY-TO-MISS RULES

Prioritized list of the rules most likely to be missed or implemented incorrectly, with section reference and a one-line warning.

1. **Contractions must be identified BEFORE simple mappings (§3.3, §7.2 S2.1–S2.5).** All eligible contraction targets must be found first; if simple mappings are applied first, they "bleed away" the context needed to identify contractions. *Warning: matching character-by-character and applying single-char weights eagerly will silently break contractions.*

2. **WF5: a contraction of N>2 code points ending in a non-starter REQUIRES the prefix contraction of the first N−1 code points (§5 WF5, §7.2 note).** *Warning: without the prefix contraction, a discontiguous match like ABMC (M a skippable non-starter) will never be found; and the prefix cannot be added automatically because it would yield the wrong order for ABD if a contraction BD exists.*

3. **Tibetan §6.7: DUCET before UCA 18.0 was NOT well-formed.** It was missing the two contractions `0FB2 0F71` and `0FB3 0F71` required by WF5, plus eight more to preserve sort order. *Warning: if you are on UCA < 18.0 and sorting Tibetan, your table is ill-formed; use 18.0.0's allkeys.txt or add the 10 contractions.*

4. **Completely ignorable elements do NOT block contractions by themselves — but a STARTER mapped to a completely ignorable CE DOES create a blocking context (§3.5 D34/D35, §8.3).** *Warning: inserting U+00AD SHY or U+034F CGJ inside a sequence prevents contraction formation (e.g. Slovak "ch", Danish "aa"); folding the CGJ away naively would make "c<CGJ>h" wrongly equal "ch".*

5. **Variable weighting: since UCA 18.0 the lowest primary weight `0200` is RESERVED for U+FFFE and is NEVER variable (§3.2 D16, §4.2).** *Warning: do not treat `0200` as a variable/ignorable weight; it is the U+FFFE separator and must not become ignorable in alternate handling.*

6. **U+FFFE is the merge-separator and has special semantics (§10.1.5, §1.6, §3.8.1 D46, §7.3 S3.6/S3.10).** It maps to the fixed lowest primary weight `0200`, must emit a minimal unique weight on the identical level, and backwards-secondary processing splits into segments at U+FFFE (forward segment order, reversed secondary within each segment). *Warning: `sortkey(str1 + "\uFFFE" + str2) == mergeSortkeys(sortkey(str1), sortkey(str2))` only holds with the unique low weights on all levels.*

7. **Discontiguous matching only skips UNBLOCKED non-starters (§3.5 D33–D35, §7.2 S2.1.1/S2.1.2).** A non-starter is a character with ccc ≠ 0; a blocking context exists when an intervening B has ccc(B)=0 OR ccc(B) ≥ ccc(C₂). *Warning: Hangul jamo and other STARTERS are only supported with contiguous matches; skipping a starter would be wrong.*

8. **Canonical equivalence must sort the same (§1.2), and the string is normalized to NFD first (§7.1 S1.1).** *Warning: skipping normalization is only allowed if you get the same results (e.g. via canonical-closure mappings or Fast C or D form detection, §9.5); otherwise canonically equivalent inputs will diverge.*

9. **The level separator is ZERO (0000) and guarantees the longer string sorts after its prefix (§7.3 S3.2, §3.6 D37).** *Warning: "abc" < "abcX" relies on the zero separator being lower than every actual weight; if you use a non-zero separator it must still be lower than the minimum weight at that level.*

10. **Trailing and reserved primary weights must be the HIGHEST primaries and must NOT be subject to parametric reordering (§6.3, §10.1.4, §10.1.5).** Trailing weights FC00–FFFC; reserved FFFD–FFFF and lowest 0200. *Warning: reordering these breaks their function (e.g. CJK-ideograph-after-syllable ordering via trailing weights, §10.1.4).*

11. **Ill-formed code unit sequences must NOT be given ignorable or variable primary weights (§10.1.1).** *Warning: for security, weight them as U+FFFD (fixed high primary FFFD) or as implicit weights for unassigned code points — never as ignorable/variable.*

12. **U+FFFD is NOT variable; it has fixed primary weight FFFD (§10.1.5).** *Warning: implementations using U+FFFD to replace ill-formed sequences will not have those replacements ignored in collation.*

13. **Contractions can form across concatenation/substring boundaries, so collation order is NOT preserved under concatenation or substring (§1.8).** *Warning: `x < y` does NOT imply `xz < yz` or `zx < zy`; never assume substring/concatenation monotonicity.*

14. **Sort keys from two DIFFERENT tailored collations cannot be compared (§9.8).** *Warning: prepend a hash of the collation data to the sort key to catch mismatches and signal an error.*

15. **German ß (U+00DF) sorts as a SECONDARY difference from "SS", not matching at secondary level (§11 Special Cases).** *Warning: for matching, consider tailoring ß to have a tertiary difference from SS; this is the one outlying case that matters for modern text.*

16. **Semi-stability (S3.10): for a deterministic/semi-stable sort, append the NFD original after all level weights (§7.3 S3.10, Appendix A).** *Warning: a deterministic comparison does NOT make a sort stable or deterministic; and it roughly doubles sort key size — usually people actually want a stable sort.*

17. **Implicit weights: BBBB always has bit 15 set (never zero); the pair is `[.AAAA.0020.0002][.BBBB.0000.0000]` (§10.1.3).** *Warning: Han "All other" AAAA range was corrected in Rev 55 from 0xFB85 to 0xFB86 (for Han from U+30000); the "Unassigned" BBBB cell is spanned by the Han row.*

18. **Conformance test files test the UNTAILORED DUCET; CLDR/ICU use a tailored root collation and need the `_CLDR` test files (§12.2).** *Warning: comparing comparison results at strength=identical (S3.10); if your implementation weights surrogate code points differently from reserved code points, filter out ill-formed test lines.*