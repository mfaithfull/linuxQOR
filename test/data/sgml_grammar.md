# SGML (ISO 8879:1986) Grammar

Source: ISO 8879:1986 as printed in FIPS PUB 152 (scan-verified page by page).
203 numbered productions, [1]–[203]. No sub-productions; no gaps.

## Notation

| Symbol | Meaning |
|---|---|
| `=` | defines |
| `,` | concatenation (in order) |
| `\|` | union (either alternative) |
| `\` | difference (left alternative, excluding what the right alternative would also match); ISO prints `\` for mutually exclusive alternatives |
| `?` | optional (0 or 1) |
| `*` | repeat (0 or more) |
| `+` | repeat (1 or more) |
| `"..."` | literal character string |
| *italic* | nonterminal |
| `stago`, `mdc`, ... | delimiter role names — resolved to strings by the concrete syntax (see Reference Delimiter Set) |

> The standard's own notation mixes `\` and `|` inside productions (e.g. [24], [27]). `\` marks alternatives that are distinguished by context or by semantic constraints, not by syntax alone. A parser must implement the contextual constraints, not just the BNF.

## Lexical layer

### Character classes (abstract, figure 1)

| Class | Members | Codes |
|---|---|---|
| Digit | 0–9 | 48–57 |
| E | E, e | 69, 101 |
| LC Letter | a–z | 97–122 |
| Special | `' ( ) + , - . / : = ?` | 39–41, 43–47, 58, 61, 63 |
| UC Letter | A–Z | 65–90 |

### Character classes (concrete, figure 2)

| Class | Members | Codes |
|---|---|---|
| DATACHAR | implicit (all SGML characters not otherwise classified) | — |
| DELMCHAR | implicit (characters beginning general delimiters) | — |
| FUNCHAR | none | — |
| LCNMCHAR | `-` `.` | 45, 46 |
| LCNMSTRT | none | — |
| MSICHAR / MSOCHAR / MSSCHAR | none | — |
| RE | record end | 13 |
| RS | record start | 10 |
| SEPCHAR | tab | 9 |
| SPACE | space | 32 |
| UCNMCHAR | `-` `.` | 45, 46 |
| UCNMSTRT | none | — |

> Note: in the reference concrete syntax, `-` and `.` are name characters but **not** name start characters, and `_` is **not** a name character at all. Names must begin with a letter.

### Reference Delimiter Set: general delimiters (figure 3)

| Role | String | Mode | Constraint |
|---|---|---|---|
| AND | `&` | GRP | |
| COM | `--` | CXT | CREF |
| CRO | `&#` | REF | |
| DSC | `]` | GRP | |
| DSO | `[` | GRP | |
| DTGC | `]` | GRP | |
| DTGO | `[` | GRP | |
| ERO | `&` | REF | |
| ETAGO | `</` | TAG | |
| GRPC | `)` | GRP | |
| GRPO | `(` | GRP | |
| LIT | `"` | LIT | |
| LITA | `'` | LIT | |
| MDC | `>` | MD | |
| MDO | `<!` | MD | |
| MINUS | `-` | GRP | |
| MSC | `]]` | CXT | MSE |
| NET | `/` | TAG | |
| OPT | `?` | GRP | |
| OR | `\|` | GRP | |
| PERO | `%` | REF | |
| PIC | `>` | PI | |
| PIO | `<?` | PI | |
| PLUS | `+` | GRP | |
| REFC | `;` | REF | |
| REP | `*` | GRP | |
| RNI | `#` | GRP | |
| SEQ | `,` | GRP | |
| STAGO | `<` | TAG | |
| TAGC | `>` | TAG | |
| VI | `=` | TAG | |

Recognition modes: CON (constant, recognized anywhere), CXT (context-dependent), DS (declaration separator), GRP (group/parameter context), LIT (literal), MD (markup declaration), PI (processing instruction), REF (reference), TAG (tag).

Contextual constraints (13.4.6): GI — a TAG-mode delimiter is recognized only when followed by a name start character (or `/` for ETAGO); ELEM — NET recognized only where an element may occur; NMS — name-start constraint; DCL — declaration context; CREF — COM (`--`) is not recognized where it could be part of a character reference; MSE — MSC (`]]`) recognized only as the end of a marked section.

### Reference Delimiter Set: short references (figure 4)

`&#TAB;` (9), `&#RE;` (13), `&#RS;` (10), `&#RS;B` (10 66), `&#RS;&#RE;` (10 13), `&#RS;B&#RE;` (10 66 13), `B&#RE;` (66 13), `&#SPACE;` (32), `BB` (66 66), and the single characters `" # % ' ( ) * + , - -- : ; = @ [ ] ^ _ { | } ~`

### Reference concrete syntax (figure 7)

```
SHUNCHAR CONTROLS 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 127 255
BASESET ISO 646 IRV
DESCSET 0 128 0
FUNCTION RE 13 RS 10 SPACE 32 TAB SEPCHAR 9
NAMING LCNMSTRT "" UCNMSTRT "" LCNMCHAR "-." UCNMCHAR "-."
       NAMECASE GENERAL YES ENTITY NO
DELIM GENERAL SGMLREF
SHORTREF SGMLREF
NAMES SGMLREF
QUANTITY SGMLREF
```

Basic SGML declaration example (figure 8, clause 15.1.1):

```
<!SGML  "ISO 8879:1986"
  CHARSET
    BASESET  "ISO 646:1983 (1986) ANSI X3.4-1986"
    DESCSET  0 32 UNUSED
             32 95 32
             127 1 UNUSED
  CAPACITY   SGMLREF
  SCOPE      DOCUMENT
  SYNTAX     SHUNCHAR CONTROLS 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 127 255
             BASESET "ISO 646:1983 (1986) ANSI X3.4-1986"
             DESCSET 0 32 UNUSED 32 95 32 127 1 UNUSED
             FUNCTION RE 13 RS 10 SPACE 32 TAB SEPCHAR 9
             NAMING LCNMSTRT "" UCNMSTRT "" LCNMCHAR "-." UCNMCHAR "-."
                    NAMECASE GENERAL YES ENTITY NO
             DELIM GENERAL SGMLREF SHORTREF SGMLREF
             NAMES SGMLREF
             QUANTITY SGMLREF ATTCNT 30 ATTSPLEN 6000 BSEQLEN 6000
                    DTAGLEN 16 DTEMPLEN 16 ENTLVL 8 GRPCNT 128
                    GRPGTCNT 64 GRPLVL 8 LITLEN 6000 NAMELEN 72
                    NORMSEP 2 PILEN 6000 TAGLEN 2000 TAGLVL 64
  FEATURES   MINIMIZE DATATAG NO OMITTAG NO RANK NO SHORTTAG YES
             LINK SIMPLE NO IMPLICIT NO EXPLICIT NO
             OTHER CONCUR NO SUBDOC NO FORMAL NO
  APPINFO    NONE
>
```

## Productions

### Clause 6 — SGML model

```
[1]  SGML document = SGML document entity, (SGML subdocument entity | SGML text entity \ non-SGML data entity)*
[2]  SGML document entity = SGML declaration, s*, prolog, s*, document instance set, Ee
[3]  SGML subdocument entity = prolog, s*, document instance set, Ee
[4]  SGML text entity = SGML character*, Ee
[5]  s = SPACE \ RE \ RS \ SEPCHAR
[6]  non-SGML data entity = character*, Ee
```

> `Ee` is the entity-end signal, not a character. It appears only where expressly permitted.

### Clause 7 — Element structure

```
[7]  prolog = other prolog*, base document type declaration, (document type declaration \ other prolog)*, (link type declaration | other prolog)*
[8]  other prolog = comment declaration \ processing instruction \ s
[9]  base document type declaration = document type declaration
[10] document instance set = base document element
[11] base document element = document element
[12] document element = element
[13] element = start-tag?, content, end-tag?
[14] start-tag = (stago, document type specification, generic identifier specification, attribute specification list, s*, tagc) | minimized start-tag
[15] minimized start-tag = empty start-tag | unclosed start-tag | net-enabling start-tag
[16] empty start-tag = stago, document type specification, s*, tagc
[17] unclosed start-tag = stago, document type specification, generic identifier specification, attribute specification list, s*
[18] net-enabling start-tag = stago, document type specification, generic identifier specification, attribute specification list, s*, net
[19] end-tag = (etago, document type specification, generic identifier specification, s*, tagc) | minimized end-tag
[20] minimized end-tag = empty end-tag | unclosed end-tag | null end-tag
[21] empty end-tag = etago, s*, tagc
[22] unclosed end-tag = etago, document type specification, generic identifier specification, s*
[23] null end-tag = net
[24] content = mixed content \ element content \ replaceable character data | character data
[25] mixed content = (data character | element | other content)*
[26] element content = (element | other content | s)*
[27] other content = comment declaration \ short reference use declaration | link type use declaration | processing instruction \ shortref \ character reference \ general entity reference | marked section declaration | Ee
[28] document type specification = name group?
[29] generic identifier specification = generic identifier | rank stem
[30] generic identifier = name
[31] attribute specification list = attribute specification*
[32] attribute specification = s*, (name, s*, vi, s*)?, attribute value specification
[33] attribute value specification = attribute value \ attribute value literal
[34] attribute value literal = (lit, replaceable character data*, lit) \ (lita, replaceable character data*, lita)
[35] attribute value = character data \ general entity name | id value | id reference value | id reference list | name | name list \ name token | name token list | notation name | number | number list \ number token \ number token list
[36] id value = name
[37] id reference list = name list
[38] id reference value = name
[39] name list = name, (s+, name)*
[40] name token list = name token, (s+, name token)*
[41] notation name = name
[42] number list = number, (s+, number)*
[43] number token list = number token, (s+, number token)*
```

> Minimized start/end tags ([15], [20]) require `SHORTTAG YES`. Empty start-tag ([16]) and net-enabling start-tag ([18]) apply only in the base document instance. Unclosed tags ([17], [22]) are followed immediately by `stago`/`etago` with no `tagc`.
> Omitted tags ([13]) require `OMITTAG YES` plus the element's omitted-tag minimization ([122]–[124]).
> Attribute minimization (name-only, e.g. `<p 1>` for `#IMPLIED`/`#REQUIRED`-style defaults) is governed by [32]'s optional `(name, s*, vi, s*)?` — the `vi` and value may be dropped only for `#REQUIRED`/`#IMPLIED`/`#CURRENT` defaults.

### Clause 8 — Processing instruction

```
[44] processing instruction = pio, system data, pic
[45] system data = character data
```

### Clause 9 — Characters, names, references, parameters

```
[46] replaceable character data = (data character | character reference \ general entity reference | Ee)*
[47] character data = data character*
[48] data character = SGML character
[49] character = SGML character \ NONSGML
[50] SGML character = markup character \ DATACHAR
[51] markup character = name character | function character \ DELMCHAR
[52] name character = name start character \ Digit | LCNMCHAR \ UCNMCHAR
[53] name start character = LC Letter | UC Letter | LCNMSTRT | UCNMSTRT
[54] function character = RE | RS \ SPACE \ SEPCHAR | MSOCHAR | MSICHAR \ MSSCHAR | FUNCHAR
[55] name = name start character, name character*
[56] number = Digit+
[57] name token = name character+
[58] number token = Digit, name character*
[59] general entity reference = ero, document type specification, name, reference end
[60] parameter entity reference = pero, document type specification, name, reference end
[61] reference end = (refc \ RE)?
[62] character reference = cro, (function name \ character number), reference end
[63] function name = "RE" | "RS" | "SPACE" | name
[64] character number = number
[65] ps = s | Ee | parameter entity reference \ comment
[66] parameter literal = (lit, replaceable parameter data, lit) \ (lita, replaceable parameter data, lita)
[67] replaceable parameter data = (data character \ character reference | parameter entity reference | Ee)*
[68] name token group = grpo, ts*, name token, (ts*, connector, ts*, name token)*, ts*, grpc
[69] name group = grpo, ts*, name, (ts*, connector, ts*, name)*, ts*, grpc
[70] ts = s | Ee | parameter entity reference
[71] ds = s | Ee | parameter entity reference \ comment declaration \ processing instruction | marked section declaration
```

> `reference end` may be omitted only when the reference is not followed by a name character or by a character that could be read as the omitted reference end ([61]).
> `ps` (parameter separator) allows `Ee` and comments; `ts` (token separator) does not; `ds` (declaration separator) additionally allows full declarations and marked sections.

### Clause 10 — Markup declarations: general

```
[72] associated element type = generic identifier | name group
[73] external identifier = ("SYSTEM" | ("PUBLIC", ps+, public identifier)), (ps+, system identifier)?
[74] public identifier = minimum literal
[75] system identifier = (lit, system data, lit) | (lita, system data, lita)
[76] minimum literal = (lit, minimum data, lit) \ (lita, minimum data, lita)
[77] minimum data = minimum data character*
[78] minimum data character = RS \ RE \ SPACE | LC Letter | UC Letter \ Digit \ Special
[79] formal public identifier = owner identifier, "//", text identifier
[80] owner identifier = ISO owner identifier | registered owner identifier \ unregistered owner identifier
[81] ISO owner identifier = minimum data
[82] registered owner identifier = "+//", minimum data
[83] unregistered owner identifier = "-//", minimum data
[84] text identifier = public text class, SPACE, unavailable text indicator?, public text description, "//", (public text language | public text designating sequence), ("//", public text display version)?
[85] unavailable text indicator = "-//"
[86] public text class = name
[87] public text description = ISO text description | minimum data
[88] public text language = name
[89] public text designating sequence = minimum literal
[90] public text display version = minimum data
[91] comment declaration = mdo, (comment, (s | comment)*)?, mdc
[92] comment = com, SGML character*, com
[93] marked section declaration = marked section start, status keyword specification, dso, marked section, marked section end
[94] marked section start = mdo, dso
[95] marked section end = msc, mdc
[96] marked section = SGML character*
[97] status keyword specification = (ps+, qualified status keyword \ status keyword \ "TEMP")*, ps*
[98] qualified status keyword = status keyword qualifier, status keyword
[99] status keyword qualifier = name group
[100] status keyword = "CDATA" | "IGNORE" | "INCLUDE" | "RCDATA"
[101] entity declaration = mdo, "ENTITY", ps+, entity name, ps+, entity text, ps*, mdc
[102] entity name = general entity name | parameter entity name
[103] general entity name = name | (rni, "DEFAULT")
[104] parameter entity name = pero, ps+, name
[105] entity text = parameter literal | data text \ bracketed text \ external entity specification
[106] data text = ("CDATA" | "SDATA" | "PI"), ps+, parameter literal
[107] bracketed text = ("STARTTAG" | "ENDTAG" | "MS" | "MD"), ps+, parameter literal
[108] external entity specification = external identifier, (ps+, entity type)?
[109] entity type = "SUBDOC" | ("NDATA", ps+, notation name)
```

> [109] in the 1986 text has only `SUBDOC` and `NDATA`. `CDATA`/`SDATA`/`PI` entity types are declared via [106] data text, not via entity type. (Later revisions add `CDATA`/`SDATA` and data attributes here — see Appendix.)
> A comment ([91]) may contain `--` only as a complete `com` pair; `com` is `--`, so `<!--a--b-->` is one comment with inner `--` pairs.
> Marked sections nest: `<![` ... `]]>` with status keywords `CDATA`/`RCDATA`/`IGNORE`/`INCLUDE`, optionally qualified by a name group and/or `TEMP`.

### Clause 11 — Markup declarations: DTD

```
[110] document type declaration = mdo, "DOCTYPE", ps+, document type name, (ps+, external identifier)?, (ps+, dso, document type declaration subset, dsc)?, ps*, mdc
[111] document type name = generic identifier
[112] document type declaration subset = (entity set \ element set \ short reference set)*
[113] entity set = (entity declaration \ ds)*
[114] element set = (element declaration | attribute definition list declaration \ notation declaration \ ds)*
[115] short reference set = (entity declaration | short reference mapping declaration | short reference use declaration | ds)*
[116] element declaration = mdo, "ELEMENT", ps+, element type, (ps+, omitted tag minimization)?, ps+, (declared content | content model), ps*, mdc
[117] element type = generic identifier \ name group \ ranked element | ranked group
[118] ranked element = rank stem, ps+, rank suffix
[119] ranked group = grpo, ts*, rank stem, (ts*, connector, ts*, rank stem)*, ts*, grpc, ps+, rank suffix
[120] rank stem = name
[121] rank suffix = number
[122] omitted tag minimization = start-tag minimization, ps+, end-tag minimization
[123] start-tag minimization = "O" | minus
[124] end-tag minimization = "O" | minus
[125] declared content = "CDATA" | "RCDATA" | "EMPTY"
[126] content model = (model group | "ANY"), (ps+, exceptions)?
[127] model group = grpo, ts*, content token, (ts*, connector, ts*, content token)*, ts*, grpc, occurrence indicator?
[128] content token = primitive content token | model group
[129] primitive content token = (rni, "PCDATA") | element token \ data tag group
[130] element token = generic identifier, occurrence indicator?
[131] connector = and \ or \ seq
[132] occurrence indicator = opt | plus \ rep
[133] data tag group = dtgo, ts*, generic identifier, ts*, seq, ts*, data tag pattern, ts*, dtgc
[134] data tag pattern = (data tag template group | data tag template), (ts*, seq, ts*, data tag padding template)?
[135] data tag template group = grpo, ts*, data tag template, (ts*, or, ts*, data tag template)*, ts*, grpc
[136] data tag template = parameter literal
[137] data tag padding template = parameter literal
[138] exceptions = (exclusions, (ps+, inclusions)?) | inclusions
[139] inclusions = plus, name group
[140] exclusions = minus, name group
[141] attribute definition list declaration = mdo, "ATTLIST", ps+, associated element type, ps+, attribute definition list, ps*, mdc
[142] attribute definition list = attribute definition, (ps+, attribute definition)*
[143] attribute definition = attribute name, ps+, declared value, ps+, default value
[144] attribute name = name
[145] declared value = "CDATA" | "ENTITY" | "ID" | "IDREF" | "IDREFS" | "NAME" | "NAMES" | "NMTOKEN" | "NMTOKENS" | "NUMBER" | "NUMBERS" | "NUTOKEN" | "NUTOKENS" | notation | name token group
[146] notation = "NOTATION", ps+, name group
[147] default value = ((rni, "FIXED", ps+)?, attribute value specification) | (rni, ("REQUIRED" | "CURRENT" | "CONREF" | "IMPLIED"))
[148] notation declaration = mdo, "NOTATION", ps+, notation name, ps+, notation identifier, ps*, mdc
[149] notation identifier = external identifier
[150] short reference mapping declaration = mdo, "SHORTREF", ps+, map name, (ps+, parameter literal, ps+, name)+, ps*, mdc
[151] map name = name
[152] short reference use declaration = mdo, "USEMAP", ps+, map specification, (ps+, associated element type)?, ps*, mdc
[153] map specification = map name \ (rni, "EMPTY")
```

> [141] in the 1986 text has **no** associated-notation-name alternative (later revisions add `ATTLIST` for notation attributes).
> [145] prints `"NUTOKEN"`/`"NUTOKENS"` — a typo in the 1986 text for `"NUTOKEN"`... (the intended keyword is `NUTOKEN`, a number-or-token; treat as `NMTOKEN`-like with leading-digit allowance).
> `O` in [123]/[124] means omission is allowed; `-` (MINUS) means omission is an error.
> Content model connectors: `seq` (`,`), `and` (`&`), `or` (`|`); occurrence indicators: `opt` (`?`), `plus` (`+`), `rep` (`*`).
> Data tags ([133]–[137]) require `DATATAG YES`; they are a seq group of an element followed by `//PCDATA`.

### Clause 12 — Markup declarations: link type definitions (1986 SIMPLE form)

```
[154] link type declaration = mdo, "LINKTYPE", ps+, link type name, (simple link specification | implicit link specification \ explicit link specification), (ps+, external identifier)?, (ps+, dso, link type declaration subset, dsc)?, ps*, mdc
[155] link type name = name
[156] simple link specification = rni, "SIMPLE", rni, "IMPLIED"
[157] implicit link specification = source document type name, rni, "IMPLIED"
[158] explicit link specification = source document type name, result document type name
[159] source document type name = document type name
[160] result document type name = document type name
[161] link type declaration subset = link attribute set?, (link set declaration | link set use declaration \ entity set)*
[162] link attribute set = (attribute definition list declaration | entity set)*
[163] link set declaration = mdo, "LINK", ps+, link set name, (ps+, source element specification, ps+, result element specification)+, ps*, mdc
[164] link set name = name
[165] source element specification = associated element type, link attribute specification?
[166] link attribute specification = ps+, dso, attribute specification list, ps*, dsc
[167] result element specification = (rni, "IMPLIED") | (generic identifier, result attribute specification?)
[168] result attribute specification = ps+, dso, attribute specification list, ps*, dsc
[169] link set use declaration = mdo, "USELINK", ps+, link set specification, ps+, (associated element type | link type name), ps*, mdc
[170] link set specification = link set name \ (rni, "EMPTY")
```

> The 1986 clause 12 is the simple link-set mechanism only. There is no `IDLINK`, no link rule, no `#INITIAL`/`#POSTLINK`, no `RESTORE` in the 1986 text. See Appendix for the revised (Handbook) variant that sgmljs and most implementations follow.

### Clause 13 — SGML declaration

```
[171] SGML declaration = mdo, "SGML", ps+, "ISO 8879-1986", ps+, document character set, ps+, capacity set, ps+, concrete syntax scope, ps+, concrete syntax, ps+, feature use, ps+, application-specific information, ps*, mdc
[172] document character set = "CHARSET", ps+, character set description
[173] character set description = (base character set, ps+, described character set portion)+
[174] base character set = "BASESET", ps+, public identifier
[175] described character set portion = "DESCSET", (ps+, character description)+
[176] character description = described set character number, ps+, number of characters, ps+, (base set character number | minimum literal | "UNUSED")
[177] described set character number = character number
[178] base set character number = character number
[179] number of characters = number
[180] capacity set = "CAPACITY", ps+, (("PUBLIC", ps+, public identifier) | ("SGMLREF", (ps+, name, ps+, number)+))
[181] concrete syntax scope = "SCOPE", ps+, ("DOCUMENT" | "INSTANCE")
[182] concrete syntax = "SYNTAX", ps+, (public concrete syntax | (shunned character number identification, ps+, syntax-reference character set, ps+, function character identification, ps+, naming rules, ps+, delimiter set, ps+, reserved name use, ps+, quantity set))
[183] public concrete syntax = "PUBLIC", ps+, public identifier, (ps+, "SWITCHES", (ps+, character number, ps+, character number)+)?
[184] shunned character number identification = "SHUNCHAR", ps+, ("NONE" | (("CONTROLS" | character number), (ps+, character number)*))
[185] syntax-reference character set = character set description
[186] function character identification = "FUNCTION", ps+, "RE", ps+, character number, ps+, "RS", ps+, character number, ps+, "SPACE", ps+, character number, (ps+, added function, ps+, function class, ps+, character number)*
[187] added function = name
[188] function class = "FUNCHAR" | "MSICHAR" | "MSOCHAR" | "MSSCHAR" | "SEPCHAR"
[189] naming rules = "NAMING", ps+, "LCNMSTRT", ps+, parameter literal, ps+, "UCNMSTRT", ps+, parameter literal, ps+, "LCNMCHAR", ps+, parameter literal, ps+, "UCNMCHAR", ps+, parameter literal, ps+, "NAMECASE", ps+, "GENERAL", ps+, ("NO" | "YES"), ps+, "ENTITY", ps+, ("NO" | "YES")
[190] delimiter set = "DELIM", ps+, general delimiters, ps+, short reference delimiters
[191] general delimiters = "GENERAL", ps+, "SGMLREF", (ps+, name, ps+, parameter literal)*
[192] short reference delimiters = "SHORTREF", ps+, ("SGMLREF" | "NONE"), (ps+, parameter literal)*
[193] reserved name use = "NAMES", ps+, "SGMLREF", (ps+, name, ps+, name)*
[194] quantity set = "QUANTITY", ps+, "SGMLREF", (ps+, name, ps+, number)*
[195] feature use = "FEATURES", ps+, markup minimization features, ps+, link type features, ps+, other features
[196] markup minimization features = "MINIMIZE", ps+, "DATATAG", ps+, ("NO" | "YES"), ps+, "OMITTAG", ps+, ("NO" | "YES"), ps+, "RANK", ps+, ("NO" | "YES"), ps+, "SHORTTAG", ps+, ("NO" | "YES")
[197] link type features = "LINK", ps+, "SIMPLE", ps+, ("NO" | "YES"), ps+, "IMPLICIT", ps+, ("NO" | "YES"), ps+, "EXPLICIT", ps+, ("NO" | ("YES", ps+, number))
[198] other features = "OTHER", ps+, "CONCUR", ps+, ("NO" | ("YES", ps+, number)), ps+, "SUBDOC", ps+, ("NO" | ("YES", ps+, number)), ps+, "FORMAL", ps+, ("NO" | "YES")
[199] application-specific information = "APPINFO", ps+, ("NONE" | minimum literal)
```

> [171] contains the literal `"ISO 8879-1986"` (with hyphen, not colon) as printed.
> [197]: `SIMPLE` and `IMPLICIT` take only `NO`/`YES`; only `EXPLICIT YES` may carry a number (max link types).
> [189]: each naming keyword takes exactly one parameter literal.

### Clause 14 — System declaration

```
[200] system declaration = mdo, "SYSTEM", ps+, capacity set, ps+, feature use, ps+, concrete syntax scope, ps+, concrete syntaxes supported, ps+, validation services, ps*, mdc
[201] concrete syntaxes supported = (ps+, concrete syntax, (ps+, concrete syntax changes)?, (ps+, character set translation)?)+
[202] concrete syntax changes = "CHANGES", ps+, ("SWITCHES" | ("DELIMLEN", ps+, number, ps+, "SEQUENCE", ps+, ("YES" | "NO"), ps+, "SRCNT", ps+, number))
[203] validation services = "VALIDATE", ps+, "GENERAL", ps+, ("NO" | "YES"), ps+, "MODEL", ps+, ("NO" | "YES"), ps+, "EXCLUDE", ps+, ("NO" | "YES"), ps+, "CAPACITY", ps+, ("NO" | "YES"), ps+, "NONSGML", ps+, ("NO" | "YES"), ps+, "SGML", ps+, ("NO" | "YES"), ps+, "FORMAL", ps+, ("NO" | "YES")
```

> `character set translation` in [201] is defined in the 14.2 text but has no numbered production.

## Reference sets

### Capacity set (figure 5) — all values 35000

TOTALCAP, ENTCAP, ENTCHCAP, ELEMCAP, GRPCAP, EXGRPCAP, EXNMCAP, ATTCAP, ATTCHCAP, AVGRPCAP, NOTCAP, NOTCHCAP, IDCAP, IDREFCAP, MAPCAP, LKSETCAP, LKNMCAP

### Quantity set (figure 6)

| Name | Value | Limits |
|---|---|---|
| ATTCNT | 40 | attributes per element |
| ATTSPLEN | 960 | attribute specification list length |
| BSEQLEN | 960 | bracketed text length |
| DTAGLEN | 16 | data tag length |
| DTEMPLEN | 16 | data tag template length |
| ENTLVL | 16 | entity reference nesting |
| GRPCNT | 32 | tokens per group |
| GRPGTCNT | 96 | groups per content model |
| GRPLVL | 16 | group nesting |
| LITLEN | 240 | minimum literal length |
| NAMELEN | 8 | name length |
| NORMSEP | 2 | normalized separator length |
| PILEN | 240 | processing instruction length |
| TAGLEN | 960 | tag length |
| TAGLVL | 24 | element nesting |

## Semantic constraints (not expressible in the BNF)

1. **Delimiter recognition is mode- and context-driven.** A string is a delimiter only in the mode assigned to its role and only when its contextual constraint (GI, ELEM, NMS, DCL, CREF, MSE) is satisfied. `<` is STAGO only when followed by a name start character or `/`; `--` is COM only outside character-reference context; `]]` is MSC only closing a marked section.
2. **Entity references must be declared before use**, except `&#...;` character references and the default entity (`#DEFAULT`). Redefinition of an entity is ignored, not an error.
3. **Parameter entity references** must expand to zero or more complete consecutive parameters (or complete declarations for `ds`) and must end within the same declaration.
4. **Tag omission** requires `OMITTAG YES` plus per-element `O`/`-` settings; an element with declared content `EMPTY` or an explicit content reference must omit its end-tag.
5. **Minimized tags** require `SHORTTAG YES`; empty/net tags apply only in the base document instance.
6. **Attribute validity** is determined by the ATTLIST associated with the element type; with no ATTLIST, the attribute specification list must be empty. Attribute values must conform to the declared value type; `NAMECASE GENERAL YES` folds names to upper case, `ENTITY NO` leaves entity names case-sensitive.
7. **Quantities and capacities** bound lengths, counts, and nesting as listed above; exceeding them is a conformance error, not a syntax error.
8. **Document type / link type names** must be unique within a prolog; a generic identifier is valid only if declared and named in the containing content model or an applicable inclusion.

## Appendix — Revised clause 12 (Handbook / implementation variant)

The 1996 revised draft (and the SGML Handbook; implemented by sgmljs and most toolkits) replaces clause 12 with ID-based linking. These productions are **not** in ISO 8879:1986:

```
[161] link type declaration subset = link attribute set?, (link rule | link set declaration | link set use declaration \ entity set)*
[163.1] link rule = mdo, "LINK", ps+, link set name, ps+, (associated element type | link type name), ps+, (source element specification, ps+, result element specification)+, ps*, mdc
[164] link set name = name | (rni, "IMPLICIT")
[165] source element specification = associated element type, link attribute specification?
[167] result element specification = (rni, "IMPLIED") | (generic identifier, result attribute specification?)
[168.1] IDLINK = mdo, "IDLINK", ps+, (simple link specification | implicit link specification \ explicit link specification), ps+, source element specification, ps+, result element specification, ps*, mdc
[169] link set use declaration = mdo, "USELINK", ps+, link set specification, ps+, (associated element type | link type name), ps*, mdc
[170] link set specification = link set name \ (rni, "EMPTY") | (rni, "RESTORE")
```

Plus `#INITIAL` and `#POSTLINK` link attribute specifications and `ID`/`IDREF`-based source/result resolution. If the parser targets real-world SGML (HTML 4, DocBook, sgmljs documents), implement this variant; gate it behind a feature flag separate from the 1986 core.

## Implementation notes

> The 1986 text differs from the commonly circulated "204 productions" cover-page list: [109] lacks CDATA/SDATA entity types, [141] lacks the notation ATTLIST form, [149.1]/[149.2] (data attributes) do not exist, clause 12 is the simple form, and [197] has no number after `SIMPLE`. Treat those as revision-era additions.
> For a parser: build the delimiter automaton from the concrete syntax (general + shortref sets), then run the mode/constraint table from figure 3. The BNF alone under-constrains SGML; the constraints above are normative.
