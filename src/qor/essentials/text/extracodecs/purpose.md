Provides the legacy character codecs that live outside qor_codec: the IBM
PC/DOS, IBM EBCDIC, Adobe and ISO-IR national pages drawn from the three
checked source tiers (Unicode MAPPINGS, icu-data, RFC 1345).

Optional-link semantics (CP-2): the code page instances and their registry
entries are static initialisers inside the shared library, so they register
only when qor_extracodecs is linked or loaded. A consumer that links the
module gets the legacy codecs registered; a consumer that does not sees those
Mib values present in the enum but unregistered, and GetCodePage(Mib) returns
an empty AnyObject.

128 of the 131 INCLUDE Mibs are implemented. 16 are Tier 1 Unicode MAPPINGS
from family F1 (IBM PC/DOS): IBM437, IBM850, IBM852, IBM855, IBM857, IBM860,
IBM861, IBM862, IBM863, IBM864, IBM865, IBM866, IBM869, IBM775, PC8Turkish
and PC8DanishNorwegian. 4 are Tier 1 Unicode MAPPINGS from family F2 (IBM
EBCDIC clean): IBM037, IBM424, IBM500 and IBM1026. 2 are Tier 1 Unicode
MAPPINGS from family F6 (Adobe / DTP publishing): AdobeStandardEncoding (Mib
2005) and AdobeSymbolEncoding (Mib 2020). 51 are Tier 2 icu-data from family
F3 (IBM EBCDIC / CCSID, COMPLETE): IBM038, IBM273, IBM274, IBM275, IBM277,
IBM278, IBM280, IBM281, IBM284, IBM285, IBM290, IBM297, IBM420, IBM423,
IBM851, IBM868, IBM870, IBM871, IBM880, IBM891, IBM903, IBM904, IBM905,
IBM918, EBCDICATDE, EBCDICATDEA, EBCDICCAFR, EBCDICDKNO, EBCDICDKNOA,
EBCDICFISE, EBCDICFISEA, EBCDICFR, EBCDICIT, EBCDICPT, EBCDICES, EBCDICESA,
EBCDICESS, EBCDICUK, EBCDICUS, IBM00924, IBM01140, IBM01141, IBM01142,
IBM01143, IBM01144, IBM01145, IBM01146, IBM01147, IBM01148, IBM01149 and
IBM1047, generated from the UTR #22 characterMapping xml and UCM conversion
sources under the recorded Unicode-3.0 licence check
(docs/src/qor/essentials/text/extracodecs/icu-data-licence-gate.md); all 51
F3 Mibs (2029-2100 and 2102) have landed. F5-2089 (IBM00858, from the
AIX-derived aix-IBM_858 source) and F6-hp-roman8 (hp-roman8, from the
glibc-derived glibc-HP_ROMAN8 source; the hpux-roma8 alternative is recorded,
not used) landed as Tier 2 icu-data codecs under the same recorded licence
check. The Adobe sources are
reversed (Unicode-first) and non-injective — some Adobe bytes carry two Unicode values
— so the generator inverts the table, records a first-match Decode policy for
the multi-valued bytes, and emits a parallel code-point-to-byte pair of arrays
for Encode; zdingbat.txt (Zapf Dingbats) has no IANA MIB in scope and is
recorded, not implemented. Two F1 codecs are shared-table registry twins: the
ibm857 table backs both IBM857 (Mib 2047) and PC8Turkish (Mib 2014), and the
ibm865 table backs both IBM865 (Mib 2052) and PC8DanishNorwegian (Mib 2012).
CP875.TXT (IBM Greek EBCDIC) has no IANA MIB in scope — recorded, not
implemented. 53 are Tier 3 RFC 1345 derivation from family F7 (obsolete ISO-IR
national single-byte codecs): ISOTextComm (Mib 14, ISO_6937-2-add),
ISO4UnitedKingdom (Mib 20, BS_4730), ISO11SwedishForNames (Mib 21,
SEN_850200_C), ISO15Italian (Mib 22, IT), ISO17Spanish (Mib 23, ES),
ISO21German (Mib 24, DIN_66003), ISO60Norwegian1 (Mib 25, NS_4551-1) and
ISO69French (Mib 26, NF_Z_62-010), ISO646basic1983 (Mib 28, ISO_646.basic:1983), ISO2IntlRefVersion (Mib 30, ISO_646.irv:1983), NATSSEFI (Mib 31, NATS-SEFI), NATSDANO (Mib 33, NATS-DANO), ISO10Swedish (Mib 35, SEN_850200_B), ISO14JISC6220ro (Mib 42, JIS_C6220-1969-ro),
ISO16Portuguese (Mib 43, PT), ISO18Greek7Old (Mib 44, greek7-old),
ISO19LatinGreek (Mib 45, latin-greek), ISO25French (Mib 46, NF_Z_62-010_(1973)),
ISO27LatinGreek1 (Mib 47, Latin-greek-1), ISO5427Cyrillic (Mib 48, ISO_5427),
ISO49INIS (Mib 51, INIS), ISO50INIS8 (Mib 52, INIS-8) and
ISO51INISCyrillic (Mib 53, INIS-cyrillic) and
ISO54271981 (Mib 54, ISO_5427:1981) and
ISO5428Greek (Mib 55, ISO_5428:1980) and
ISO57GB1988 (Mib 56, GB_1988-80) and
ISO61Norwegian2 (Mib 58, NS_4551-2) and
ISO84Portuguese2 (Mib 60, PT2), ISO85Spanish2 (Mib 61, ES2) and ISO86Hungarian (Mib 62, MSZ_7795.3) and ISO88Greek7 (Mib 64, greek7) and ISO89ASMO449 (Mib 65, ASMO_449) and ISO90 (Mib 66, iso-ir-90) and ISO111ECMACyrillic (Mib 77, ECMA-cyrillic) and ISO121Canadian1 (Mib 78, CSA_Z243.4-1985-1) and ISO122Canadian2 (Mib 79, CSA_Z243.4-1985-2) and ISO123CSAZ24341985gr (Mib 80, CSA_Z243.4-1985-gr) and ISO128T101G2 (Mib 83, T.101-G2) and ISO139CSN369103 (Mib 86, CSN_369103) and ISO141JUSIB1002 (Mib 87, JUS_I.B1.002) and ISO143IECP271 (Mib 88, IEC_P27-1) and ISO146Serbian (Mib 89, JUS_I.B1.003-serb) and ISO147Macedonian (Mib 90, JUS_I.B1.003-mac) and ISO150GreekCCITT (Mib 91, greek-ccitt) and ISO151Cuba (Mib 92, NC_NC00-10:81) and ISO6937Add (Mib 93, ISO_6937-2-25) and ISO153GOST1976874 (Mib 94, GOST_19768-74) and ISO8859Supp (Mib 95, ISO_8859-supp) and ISO158Lap (Mib 97, latin-lap) and ISO646Danish (Mib 99, DS_2089) and USDK (Mib 100, us-dk) and DKUS (Mib 101, dk-us) and KSC5636 (Mib 102, KSC5636), derived by joining RFC 1345 §5 CHARSET
TABLES (byte position → mnemonic) with §3 CHARACTER MNEMONIC TABLE (mnemonic
→ ISO 2DIS 10646 code point) under the IETF unlimited distribution licence
(RFC 1456 / VISCII precedent, plan §3.3); ?? entries and mnemonics with no §3
entry stay unmapped (documented, never guessed). The forty national sets define
no glyphs above 0x7F, so their 0x80-0xFF are unmapped; ISOTextComm (ISO 6937)
additionally maps 119 positions in 0x80-0xFF (C1 control characters and
combining marks), ISO90 (iso-ir-90, an 8-bit set) maps 116 positions in 0x80-0xFF (C1 control characters and graphic characters), ISO111ECMACyrillic (ECMA-cyrillic, an 8-bit set) maps all 128 positions in 0x80-0xFF (C1 control characters and the Cyrillic block), ISO123CSAZ24341985gr (CSA_Z243.4-1985-gr, an 8-bit set) maps all 128 positions in 0x80-0xFF (C1 control characters, Latin-1 accents and box-drawing), ISO128T101G2 (T.101-G2, an 8-bit set) maps 126 positions in 0x80-0xFF (C1 control characters, ISO-IR-128 non-spacing component characters and Latin extended letters), and ISO139CSN369103 (CSN_369103, an 8-bit set) maps all 128 positions in 0x80-0xFF (C1 control characters, Czech/Slovak Latin extended letters and combining marks), and ISO143IECP271 (IEC_P27-1, an 8-bit set) maps all 128 positions in 0x80-0xFF (C1 control characters, the Greek letter block and mathematical/logic symbols). ISO6937Add (ISO_6937-2-25, an 8-bit set) maps 58 positions in 0x80-0xFF (C1 control characters, arrows, quotation marks, fractions and Latin extended letters). ISO153GOST1976874 (GOST_19768-74, an 8-bit set) maps 100 positions in 0x80-0xFF (C1 control characters and the Cyrillic block). ISO8859Supp (ISO_8859-supp, an 8-bit set) maps 122 positions in 0x80-0xFF (C1 control characters and Latin-1 supplementary letters and symbols), and ISO158Lap (latin-lap, an 8-bit set) maps 74 positions in 0x80-0xFF (C1 control characters, the acute accent U+00B4, the modifier letter U+02BF and the Latin extended capitals and lowercase letters, including the private-use character U+E01E at 0xF2). No INCLUDE Mib remains - all 128 effective INCLUDE Mibs are implemented (the other 3 of the 131 were reclassified to DEFER during F7 execution); the 34 DEFER Mibs
(the 31 plan-defer plus NATS-SEFI-ADD Mib 32 and NATS-DANO-ADD Mib 34, deferred
in F7 run 2 below the 64-of-128 resolvable threshold, and ISO_2033-1983 Mib 73,
deferred in F7 run 6 below the same threshold with only 47 resolvable in 0x00-0x7F
- the §5 block is predominantly ??, resolving only the C0 controls, space and the
digits 0-9) are known deliberate gaps
recorded in src/qor/essentials/text/qor_codec_plan_4.md.