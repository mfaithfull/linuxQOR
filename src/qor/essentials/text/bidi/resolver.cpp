// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/bidi/resolver.md

#include "src/configuration/configuration.h"

#include <algorithm>
#include <vector>

#include "src/qor/essentials/text/unicode/ucdfunctions.h"

#include "api.h"
#include "definitions.h"
#include "resolver.h"

namespace qor{ namespace bidi{

static qor::unicode::UCDFunctions UCD;

// UCD BIDI_CLASS ordinals (ucd_bc_names ordering, UCD 18.0.0):
//   0 AL, 1 AN, 2 B, 3 BN, 4 CS, 5 EN, 6 ES, 7 ET, 8 FSI, 9 L, 10 LRE, 11 LRI,
//   12 LRO, 13 NSM, 14 ON, 15 PDF, 16 PDI, 17 R, 18 RLE, 19 RLI, 20 RLO, 21 S, 22 WS.
// Unassigned codepoints resolve to ordinal 9 (L), per tr9-52 §3.2.
bidi_class_t BidiClassFromUcdOrdinal(uint32_t Ordinal)
{
    switch (Ordinal)
    {
    case 0: return bidi_class_t::AL;
    case 1: return bidi_class_t::AN;
    case 2: return bidi_class_t::B;
    case 3: return bidi_class_t::BN;
    case 4: return bidi_class_t::CS;
    case 5: return bidi_class_t::EN;
    case 6: return bidi_class_t::ES;
    case 7: return bidi_class_t::ET;
    case 8: return bidi_class_t::FSI;
    case 9: return bidi_class_t::L;
    case 10: return bidi_class_t::LRE;
    case 11: return bidi_class_t::LRI;
    case 12: return bidi_class_t::LRO;
    case 13: return bidi_class_t::NSM;
    case 14: return bidi_class_t::ON;
    case 15: return bidi_class_t::PDF;
    case 16: return bidi_class_t::PDI;
    case 17: return bidi_class_t::R;
    case 18: return bidi_class_t::RLE;
    case 19: return bidi_class_t::RLI;
    case 20: return bidi_class_t::RLO;
    case 21: return bidi_class_t::S;
    case 22: return bidi_class_t::WS;
    default: return bidi_class_t::L;
    }
}

bidi_class_t BidiClass(int Codepoint)
{
    return BidiClassFromUcdOrdinal(UCD.property((qor::unicode::codepoint_t)Codepoint, qor::unicode::unicode_property_t::BIDI_CLASS));
}

// BD9: the matching PDI for an isolate initiator at Position, or -1 when there is
// none. All formatting characters except isolate initiators and PDIs are ignored.
static int MatchingPdi(const int* Utf32, int Count, int Position)
{
    int Counter = 1;
    for (int i = Position + 1; i < Count; ++i)
    {
        bidi_class_t Type = BidiClass(Utf32[i]);
        if (Type == bidi_class_t::LRI || Type == bidi_class_t::RLI || Type == bidi_class_t::FSI)
        {
            ++Counter;
        }
        else if (Type == bidi_class_t::PDI)
        {
            --Counter;
            if (Counter == 0)
            {
                return i;
            }
        }
    }
    return -1;
}

int AutoParagraphLevel(const int* Utf32, int Start, int End)
{
    for (int i = Start; i < End; ++i)
    {
        bidi_class_t Type = BidiClass(Utf32[i]);
        if (Type == bidi_class_t::LRI || Type == bidi_class_t::RLI || Type == bidi_class_t::FSI)
        {
            int Pdi = MatchingPdi(Utf32, End, i);
            i = (Pdi >= 0) ? Pdi : End - 1;
            continue;
        }
        if (Type == bidi_class_t::L)
        {
            return 0;
        }
        if (Type == bidi_class_t::AL || Type == bidi_class_t::R)
        {
            return 1;
        }
    }
    return 0;
}

int EffectiveParagraphLevel(const int* Utf32, int Count, int ExplicitLevel)
{
    if (ExplicitLevel >= 0)
    {
        return ExplicitLevel;
    }
    return AutoParagraphLevel(Utf32, 0, Count);
}

// Directional status stack entry (tr9-52 X1): embedding level, directional
// override status and directional isolate status. Sized max_depth+2 (BD2).
struct BidiStackEntry
{
    bidi_level_t Level;
    bidi_override_status_t Override;
    bool Isolate;
};

static bidi_level_t LeastOddAbove(bidi_level_t Level)
{
    return (Level % 2 == 0) ? (bidi_level_t)(Level + 1) : (bidi_level_t)(Level + 2);
}

static bidi_level_t LeastEvenAbove(bidi_level_t Level)
{
    return (Level % 2 == 0) ? (bidi_level_t)(Level + 2) : (bidi_level_t)(Level + 1);
}

static bidi_class_t OverrideType(bidi_override_status_t Override)
{
    return (Override == bidi_override_status_t::LEFT_TO_RIGHT) ? bidi_class_t::L : bidi_class_t::R;
}

void ResolveExplicitLevels(const int* Utf32, int Count, int ParagraphLevel,
                           std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types)
{
    Levels.assign(Count, 0);
    Types.assign(Count, bidi_class_t::L);

    BidiStackEntry Stack[MAX_DEPTH + 2];
    int StackSize = 0;
    Stack[StackSize].Level = (bidi_level_t)ParagraphLevel;
    Stack[StackSize].Override = bidi_override_status_t::NEUTRAL;
    Stack[StackSize].Isolate = false;
    ++StackSize;

    int OverflowIsolateCount = 0;
    int OverflowEmbeddingCount = 0;
    int ValidIsolateCount = 0;

    for (int i = 0; i < Count; ++i)
    {
        bidi_class_t Type = BidiClass(Utf32[i]);
        Types[i] = Type;
        bidi_level_t TopLevel = Stack[StackSize - 1].Level;
        bidi_override_status_t TopOverride = Stack[StackSize - 1].Override;

        switch (Type)
        {
        case bidi_class_t::B:
            // X8: a paragraph separator is not included in any scope; it takes
            // the paragraph level and terminates all embeddings/overrides/
            // isolates. The paragraph entry (index 0) is never popped, so
            // collapsing the stack to it is sufficient.
            Levels[i] = (bidi_level_t)ParagraphLevel;
            StackSize = 1;
            OverflowIsolateCount = 0;
            OverflowEmbeddingCount = 0;
            ValidIsolateCount = 0;
            break;

        case bidi_class_t::BN:
            // §5.2 retention: BN takes the top level; its type is unchanged.
            Levels[i] = TopLevel;
            break;

        case bidi_class_t::RLE:
            // X2: §5.2 retention sets the character's level to the enclosing
            // (top) level, then opens the least odd level above it.
            Levels[i] = TopLevel;
            {
                bidi_level_t NewLevel = LeastOddAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::NEUTRAL;
                    Stack[StackSize].Isolate = false;
                    ++StackSize;
                }
                else if (OverflowIsolateCount == 0)
                {
                    ++OverflowEmbeddingCount;
                }
            }
            break;

        case bidi_class_t::LRE:
            // X3: least even level above the top.
            Levels[i] = TopLevel;
            {
                bidi_level_t NewLevel = LeastEvenAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::NEUTRAL;
                    Stack[StackSize].Isolate = false;
                    ++StackSize;
                }
                else if (OverflowIsolateCount == 0)
                {
                    ++OverflowEmbeddingCount;
                }
            }
            break;

        case bidi_class_t::RLO:
            // X4: least odd level above the top, right-to-left override.
            Levels[i] = TopLevel;
            {
                bidi_level_t NewLevel = LeastOddAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::RIGHT_TO_LEFT;
                    Stack[StackSize].Isolate = false;
                    ++StackSize;
                }
                else if (OverflowIsolateCount == 0)
                {
                    ++OverflowEmbeddingCount;
                }
            }
            break;

        case bidi_class_t::LRO:
            // X5: least even level above the top, left-to-right override.
            Levels[i] = TopLevel;
            {
                bidi_level_t NewLevel = LeastEvenAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::LEFT_TO_RIGHT;
                    Stack[StackSize].Isolate = false;
                    ++StackSize;
                }
                else if (OverflowIsolateCount == 0)
                {
                    ++OverflowEmbeddingCount;
                }
            }
            break;

        case bidi_class_t::RLI:
            // X5a: the isolate initiator takes the enclosing level; under a
            // non-neutral override its type resets to the override direction.
            // Opens the least odd level above the top.
            Levels[i] = TopLevel;
            if (TopOverride != bidi_override_status_t::NEUTRAL)
            {
                Types[i] = OverrideType(TopOverride);
            }
            {
                bidi_level_t NewLevel = LeastOddAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    ++ValidIsolateCount;
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::NEUTRAL;
                    Stack[StackSize].Isolate = true;
                    ++StackSize;
                }
                else
                {
                    ++OverflowIsolateCount;
                }
            }
            break;

        case bidi_class_t::LRI:
            // X5b: as X5a but opens the least even level above the top.
            Levels[i] = TopLevel;
            if (TopOverride != bidi_override_status_t::NEUTRAL)
            {
                Types[i] = OverrideType(TopOverride);
            }
            {
                bidi_level_t NewLevel = LeastEvenAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    ++ValidIsolateCount;
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::NEUTRAL;
                    Stack[StackSize].Isolate = true;
                    ++StackSize;
                }
                else
                {
                    ++OverflowIsolateCount;
                }
            }
            break;

        case bidi_class_t::FSI:
            // X5c: P2/P3 over the FSI..PDI span (or end of paragraph) decide
            // RLI vs LRI behaviour. HL1 does not apply here, so the explicit
            // paragraph level is irrelevant; the auto level of the span drives it.
            Levels[i] = TopLevel;
            if (TopOverride != bidi_override_status_t::NEUTRAL)
            {
                Types[i] = OverrideType(TopOverride);
            }
            {
                int Pdi = MatchingPdi(Utf32, Count, i);
                int SpanEnd = (Pdi >= 0) ? Pdi : Count;
                bidi_level_t NewLevel = (AutoParagraphLevel(Utf32, i + 1, SpanEnd) == 1)
                                           ? LeastOddAbove(TopLevel)
                                           : LeastEvenAbove(TopLevel);
                if (NewLevel <= MAX_DEPTH && OverflowIsolateCount == 0 && OverflowEmbeddingCount == 0)
                {
                    ++ValidIsolateCount;
                    Stack[StackSize].Level = NewLevel;
                    Stack[StackSize].Override = bidi_override_status_t::NEUTRAL;
                    Stack[StackSize].Isolate = true;
                    ++StackSize;
                }
                else
                {
                    ++OverflowIsolateCount;
                }
            }
            break;

        case bidi_class_t::PDF:
            // X7: terminate the matching embedding/override. §5.2 retention then
            // gives the PDF the post-termination top level, in all cases.
            if (OverflowIsolateCount > 0)
            {
                // Inside an overflow isolate scope; matches nothing here.
            }
            else if (OverflowEmbeddingCount > 0)
            {
                --OverflowEmbeddingCount;
            }
            else if (!Stack[StackSize - 1].Isolate && StackSize >= 2)
            {
                --StackSize;
            }
            Levels[i] = Stack[StackSize - 1].Level;
            break;

        case bidi_class_t::PDI:
            // X6a: an overflow-isolate PDI decrements the overflow isolate count;
            // a valid-isolate PDI pops the embedded scopes up to and including
            // its initiator; an unmatched PDI does nothing. In all cases the PDI
            // takes the surviving top level and resets under a non-neutral override.
            if (OverflowIsolateCount > 0)
            {
                --OverflowIsolateCount;
            }
            else if (ValidIsolateCount == 0)
            {
                // Matches no isolate initiator; ignored.
            }
            else
            {
                OverflowEmbeddingCount = 0;
                while (!Stack[StackSize - 1].Isolate)
                {
                    --StackSize;
                }
                --StackSize;
                --ValidIsolateCount;
            }
            Levels[i] = Stack[StackSize - 1].Level;
            if (Stack[StackSize - 1].Override != bidi_override_status_t::NEUTRAL)
            {
                Types[i] = OverrideType(Stack[StackSize - 1].Override);
            }
            break;

        default:
            // X6: all other types take the top level; under a non-neutral
            // override their type resets to the override direction.
            Levels[i] = TopLevel;
            if (TopOverride != bidi_override_status_t::NEUTRAL)
            {
                Types[i] = OverrideType(TopOverride);
            }
            break;
        }
    }
}

// X9 removal set (§5.2 retention treats these as BN): skipped everywhere in the
// W/N/I passes, but retained in Levels/Types.
static bool IsSkipped(bidi_class_t Type)
{
    return Type == bidi_class_t::RLE || Type == bidi_class_t::LRE ||
           Type == bidi_class_t::RLO || Type == bidi_class_t::LRO ||
           Type == bidi_class_t::PDF || Type == bidi_class_t::BN;
}

// NI set (Table 3): neutral or isolate formatting characters, resolved by N0-N2.
static bool IsNeutralOrIsolate(bidi_class_t Type)
{
    return Type == bidi_class_t::B || Type == bidi_class_t::S ||
           Type == bidi_class_t::WS || Type == bidi_class_t::ON ||
           Type == bidi_class_t::FSI || Type == bidi_class_t::LRI ||
           Type == bidi_class_t::RLI || Type == bidi_class_t::PDI;
}

static bidi_class_t DirectionOfLevel(bidi_level_t Level)
{
    return (Level % 2 == 0) ? bidi_class_t::L : bidi_class_t::R;
}

// Effective strong direction for N0/N1 neighbour searches: L -> L; R, EN, AN ->
// R (European and Arabic numbers act as if they were R). Anything else is not
// strong. Returns false when the type is not strong-equivalent.
static bool StrongDirection(bidi_class_t Type, bidi_class_t& Direction)
{
    if (Type == bidi_class_t::L)
    {
        Direction = bidi_class_t::L;
        return true;
    }
    if (Type == bidi_class_t::R || Type == bidi_class_t::EN || Type == bidi_class_t::AN)
    {
        Direction = bidi_class_t::R;
        return true;
    }
    return false;
}

// Search backward from (From-1) for the first literal strong type (L, R, or AL
// when IncludeAL), skipping X9-removed/BN characters. Returns the index, or -1
// when the start of the sequence is reached (the caller then applies sos).
static int PrevLiteralStrongIndex(const std::vector<bidi_class_t>& Types, int From, bool IncludeAL)
{
    for (int i = From - 1; i >= 0; --i)
    {
        bidi_class_t T = Types[i];
        if (IsSkipped(T))
        {
            continue;
        }
        if (T == bidi_class_t::L || T == bidi_class_t::R || (IncludeAL && T == bidi_class_t::AL))
        {
            return i;
        }
    }
    return -1;
}

// Search backward from (From-1) for the first effective strong direction,
// skipping removed/BN and non-strong types. Returns the direction, or Fallback
// (sos) when none is found.
static bidi_class_t PrevStrongDirection(const std::vector<bidi_class_t>& Types, int From, bidi_class_t Fallback)
{
    for (int i = From - 1; i >= 0; --i)
    {
        bidi_class_t Direction;
        if (StrongDirection(Types[i], Direction))
        {
            return Direction;
        }
    }
    return Fallback;
}

// Search forward from From for the first effective strong direction, skipping
// removed/BN and non-strong types. Returns the direction, or Fallback (eos).
static bidi_class_t NextStrongDirection(const std::vector<bidi_class_t>& Types, int From, int Count, bidi_class_t Fallback)
{
    for (int i = From; i < Count; ++i)
    {
        bidi_class_t Direction;
        if (StrongDirection(Types[i], Direction))
        {
            return Direction;
        }
    }
    return Fallback;
}

// W1-W7 weak-type resolution over the single isolating run sequence. Each rule
// is applied to the whole sequence before the next rule touches any character.
static void ResolveWeakTypes(const int* Utf32, int Count, std::vector<bidi_class_t>& Types, bidi_class_t Sos)
{
    // W1: NSM takes the preceding character's type (ON after an isolate
    // initiator/PDI, identified by original codepoint type); sos at the start.
    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] != bidi_class_t::NSM)
        {
            continue;
        }
        int Prev = -1;
        for (int j = i - 1; j >= 0; --j)
        {
            if (!IsSkipped(Types[j]))
            {
                Prev = j;
                break;
            }
        }
        if (Prev < 0)
        {
            Types[i] = Sos;
        }
        else
        {
            bidi_class_t OrigPrev = BidiClass(Utf32[Prev]);
            if (OrigPrev == bidi_class_t::LRI || OrigPrev == bidi_class_t::RLI ||
                OrigPrev == bidi_class_t::FSI || OrigPrev == bidi_class_t::PDI)
            {
                Types[i] = bidi_class_t::ON;
            }
            else
            {
                Types[i] = Types[Prev];
            }
        }
    }

    // W2: EN -> AN when the first strong type before it is AL.
    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] != bidi_class_t::EN)
        {
            continue;
        }
        int Prev = PrevLiteralStrongIndex(Types, i, true);
        if (Prev >= 0 && Types[Prev] == bidi_class_t::AL)
        {
            Types[i] = bidi_class_t::AN;
        }
    }

    // W3: all AL -> R.
    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] == bidi_class_t::AL)
        {
            Types[i] = bidi_class_t::R;
        }
    }

    // W4: single ES between two ENs -> EN; single CS between two same-type
    // numbers -> that type.
    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] != bidi_class_t::ES && Types[i] != bidi_class_t::CS)
        {
            continue;
        }
        int Prev = -1, Next = -1;
        for (int j = i - 1; j >= 0; --j) { if (!IsSkipped(Types[j])) { Prev = j; break; } }
        for (int j = i + 1; j < Count; ++j) { if (!IsSkipped(Types[j])) { Next = j; break; } }
        if (Prev < 0 || Next < 0)
        {
            continue;
        }
        bidi_class_t PT = Types[Prev], NT = Types[Next];
        if (Types[i] == bidi_class_t::ES)
        {
            if (PT == bidi_class_t::EN && NT == bidi_class_t::EN)
            {
                Types[i] = bidi_class_t::EN;
            }
        }
        else if (PT == NT && (PT == bidi_class_t::EN || PT == bidi_class_t::AN))
        {
            Types[i] = PT;
        }
    }

    // W5: a maximal run of ET adjacent to a European number (EN) -> all EN.
    int Run = 0;
    while (Run < Count)
    {
        if (Types[Run] != bidi_class_t::ET)
        {
            ++Run;
            continue;
        }
        int RunStart = Run;
        while (Run < Count && Types[Run] == bidi_class_t::ET)
        {
            ++Run;
        }
        int RunEnd = Run - 1;
        int Before = -1;
        for (int j = RunStart - 1; j >= 0; --j) { if (!IsSkipped(Types[j])) { Before = j; break; } }
        int After = -1;
        for (int j = RunEnd + 1; j < Count; ++j) { if (!IsSkipped(Types[j])) { After = j; break; } }
        bool AdjacentEN = (Before >= 0 && Types[Before] == bidi_class_t::EN) ||
                          (After >= 0 && Types[After] == bidi_class_t::EN);
        if (AdjacentEN)
        {
            for (int k = RunStart; k <= RunEnd; ++k)
            {
                Types[k] = bidi_class_t::EN;
            }
        }
    }

    // W6: remaining separators and terminators -> ON.
    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] == bidi_class_t::ES || Types[i] == bidi_class_t::ET || Types[i] == bidi_class_t::CS)
        {
            Types[i] = bidi_class_t::ON;
        }
    }

    // W7: EN -> L when the first strong type before it is L (sos counts).
    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] != bidi_class_t::EN)
        {
            continue;
        }
        int Prev = PrevLiteralStrongIndex(Types, i, false);
        if (Prev >= 0)
        {
            if (Types[Prev] == bidi_class_t::L)
            {
                Types[i] = bidi_class_t::L;
            }
        }
        else if (Sos == bidi_class_t::L)
        {
            Types[i] = bidi_class_t::L;
        }
    }
}

struct BracketPair
{
    int Open;
    int Close;
};

// BD16 mirror-based v1 (plan §4.8): a bracket candidate is a current-ON
// character with a Bidi_Mirroring_Glyph distinct from itself; opening when the
// codepoint is below its mirror, closing when above; matching by mirror
// equality. No Bidi_Paired_Bracket value or U+3008/3009 / U+2329/232A canonical
// equivalence (recorded deviation). 63-slot stack, pairs sorted by opening
// position.
static void ComputeBracketPairs(const int* Utf32, const std::vector<bidi_class_t>& Types,
                                int Count, std::vector<BracketPair>& Pairs)
{
    qor::unicode::codepoint_t StackCode[BRACKET_STACK_SIZE];
    int StackPos[BRACKET_STACK_SIZE];
    int StackSize = 0;

    for (int i = 0; i < Count; ++i)
    {
        if (Types[i] != bidi_class_t::ON)
        {
            continue;
        }
        qor::unicode::codepoint_t Cp = (qor::unicode::codepoint_t)Utf32[i];
        qor::unicode::codepoint_t Mirror = UCD.mirroring(Cp);
        if (Mirror == Cp)
        {
            continue;
        }
        if (Cp < Mirror)
        {
            if (StackSize == BRACKET_STACK_SIZE)
            {
                Pairs.clear();
                return;
            }
            StackCode[StackSize] = Cp;
            StackPos[StackSize] = i;
            ++StackSize;
        }
        else
        {
            if (StackSize == 0)
            {
                continue;
            }
            int Ref = StackSize - 1;
            while (Ref >= 0)
            {
                if (UCD.mirroring(StackCode[Ref]) == Cp)
                {
                    Pairs.push_back({StackPos[Ref], i});
                    StackSize = Ref;
                    break;
                }
                --Ref;
            }
        }
    }

    std::sort(Pairs.begin(), Pairs.end(),
              [](const BracketPair& A, const BracketPair& B) { return A.Open < B.Open; });
}

// N0: resolve each bracket pair to one direction (embedding direction when a
// matching strong type is enclosed, otherwise the established preceding context,
// otherwise left for N1/N2). Original-NSM characters right after a resolved
// closing bracket take the pair's type.
static void ResolveBracketPairs(const int* Utf32, int Count, bidi_class_t Sos,
                                std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types)
{
    std::vector<BracketPair> Pairs;
    ComputeBracketPairs(Utf32, Types, Count, Pairs);

    for (const BracketPair& Pair : Pairs)
    {
        bidi_class_t E = DirectionOfLevel(Levels[Pair.Open]);
        bidi_class_t O = (E == bidi_class_t::L) ? bidi_class_t::R : bidi_class_t::L;
        bool HasMatchE = false;
        bool HasAnyStrong = false;
        for (int i = Pair.Open + 1; i < Pair.Close; ++i)
        {
            if (IsSkipped(Types[i]))
            {
                continue;
            }
            bidi_class_t Dir;
            if (StrongDirection(Types[i], Dir))
            {
                HasAnyStrong = true;
                if (Dir == E)
                {
                    HasMatchE = true;
                }
            }
        }

        if (!HasMatchE && !HasAnyStrong)
        {
            continue;
        }

        bidi_class_t PairType = E;
        if (!HasMatchE)
        {
            bidi_class_t Prev = PrevStrongDirection(Types, Pair.Open, Sos);
            PairType = (Prev == O) ? O : E;
        }
        Types[Pair.Open] = PairType;
        Types[Pair.Close] = PairType;

        for (int i = Pair.Close + 1; i < Count; ++i)
        {
            if (IsSkipped(Types[i]))
            {
                continue;
            }
            if (BidiClass(Utf32[i]) != bidi_class_t::NSM)
            {
                break;
            }
            Types[i] = PairType;
        }
    }
}

// N1/N2 neutral and isolate formatting resolution. N1: a run of NIs with the
// same strong direction on both sides takes that direction. N2: remaining NIs
// take the embedding direction.
static void ResolveNeutrals(int Count, bidi_class_t Sos, bidi_class_t Eos,
                            std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types)
{
    int i = 0;
    while (i < Count)
    {
        if (IsSkipped(Types[i]) || !IsNeutralOrIsolate(Types[i]))
        {
            ++i;
            continue;
        }
        int RunStart = i;
        int RunEnd = i;
        int j = i + 1;
        while (j < Count)
        {
            if (IsSkipped(Types[j]))
            {
                ++j;
                continue;
            }
            if (!IsNeutralOrIsolate(Types[j]))
            {
                break;
            }
            RunEnd = j;
            ++j;
        }
        bidi_class_t Before = PrevStrongDirection(Types, RunStart, Sos);
        bidi_class_t After = NextStrongDirection(Types, RunEnd + 1, Count, Eos);
        if (Before == After)
        {
            for (int k = RunStart; k <= RunEnd; ++k)
            {
                if (!IsSkipped(Types[k]))
                {
                    Types[k] = Before;
                }
            }
        }
        i = RunEnd + 1;
    }

    for (int k = 0; k < Count; ++k)
    {
        if (IsSkipped(Types[k]))
        {
            continue;
        }
        if (IsNeutralOrIsolate(Types[k]))
        {
            Types[k] = DirectionOfLevel(Levels[k]);
        }
    }
}

// I1/I2 implicit levels. I1 (even): R -> +1, AN/EN -> +2. I2 (odd): L/EN/AN ->
// +1. Can reach max_depth+1 = 126. Skipped characters keep their X-pass level.
static void ResolveImplicitLevels(int Count, std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types)
{
    for (int i = 0; i < Count; ++i)
    {
        if (IsSkipped(Types[i]))
        {
            continue;
        }
        bidi_level_t Level = Levels[i];
        bidi_class_t Type = Types[i];
        if (Level % 2 == 0)
        {
            if (Type == bidi_class_t::R)
            {
                Levels[i] = (bidi_level_t)(Level + 1);
            }
            else if (Type == bidi_class_t::AN || Type == bidi_class_t::EN)
            {
                Levels[i] = (bidi_level_t)(Level + 2);
            }
        }
        else if (Type == bidi_class_t::L || Type == bidi_class_t::EN || Type == bidi_class_t::AN)
        {
            Levels[i] = (bidi_level_t)(Level + 1);
        }
    }
}

void ResolveImplicit(const int* Utf32, int Count, int ParagraphLevel,
                     std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types)
{
    // X10 sos/eos for the single isolating run sequence (the whole paragraph):
    // the higher of the boundary character's level and the paragraph level.
    int First = -1;
    int Last = -1;
    for (int i = 0; i < Count; ++i)
    {
        if (!IsSkipped(Types[i]))
        {
            if (First < 0)
            {
                First = i;
            }
            Last = i;
        }
    }

    bidi_class_t Sos;
    bidi_class_t Eos;
    if (First < 0)
    {
        Sos = DirectionOfLevel((bidi_level_t)ParagraphLevel);
        Eos = Sos;
    }
    else
    {
        int HigherSos = std::max((int)Levels[First], ParagraphLevel);
        int HigherEos = std::max((int)Levels[Last], ParagraphLevel);
        Sos = DirectionOfLevel((bidi_level_t)HigherSos);
        Eos = DirectionOfLevel((bidi_level_t)HigherEos);
    }

    ResolveWeakTypes(Utf32, Count, Types, Sos);
    ResolveBracketPairs(Utf32, Count, Sos, Levels, Types);
    ResolveNeutrals(Count, Sos, Eos, Levels, Types);
    ResolveImplicitLevels(Count, Levels, Types);
}

// L1: reset the embedding level of segment/paragraph separators and of trailing
// (or separator-preceding) whitespace/isolate sequences to the paragraph level.
// Uses original types. Operates on the caller's working Levels copy.
static void ResolveLineReset(const int* Utf32, int Count, int ParagraphLevel, std::vector<uint8_t>& Levels)
{
    auto IsTrailingNeutral = [](int Cp)
    {
        bidi_class_t Orig = BidiClass(Cp);
        return Orig == bidi_class_t::WS || Orig == bidi_class_t::FSI || Orig == bidi_class_t::LRI ||
               Orig == bidi_class_t::RLI || Orig == bidi_class_t::PDI;
    };

    for (int i = 0; i < Count; ++i)
    {
        bidi_class_t Orig = BidiClass(Utf32[i]);
        if (Orig == bidi_class_t::B || Orig == bidi_class_t::S)
        {
            Levels[i] = (bidi_level_t)ParagraphLevel;
            for (int j = i - 1; j >= 0 && IsTrailingNeutral(Utf32[j]); --j)
            {
                Levels[j] = (bidi_level_t)ParagraphLevel;
            }
        }
    }

    for (int i = Count - 1; i >= 0 && IsTrailingNeutral(Utf32[i]); --i)
    {
        Levels[i] = (bidi_level_t)ParagraphLevel;
    }
}

// L1-L4 display ordering: L1 resets, L2 reverses level runs, L4 mirrors odd-level
// codepoints. X9-removed characters are excluded from the display order.
void ResolveVisualOrder(const int* Utf32, int Count, int ParagraphLevel,
                        std::vector<uint8_t>& Levels, std::vector<bidi_class_t>& Types,
                        std::vector<int>& VisualOrder)
{
    ResolveLineReset(Utf32, Count, ParagraphLevel, Levels);

    std::vector<int> Display;
    Display.reserve(Count);
    for (int i = 0; i < Count; ++i)
    {
        if (!IsSkipped(Types[i]))
        {
            Display.push_back(i);
        }
    }

    VisualOrder.clear();
    if (Display.empty())
    {
        return;
    }

    std::vector<size_t> Order(Display.size());
    for (size_t k = 0; k < Display.size(); ++k)
    {
        Order[k] = k;
    }

    int MaxLevel = 0;
    for (int idx : Display)
    {
        MaxLevel = std::max(MaxLevel, (int)Levels[idx]);
    }

    for (int level = MaxLevel; level >= 1; --level)
    {
        size_t i = 0;
        while (i < Display.size())
        {
            if ((int)Levels[Display[Order[i]]] >= level)
            {
                size_t Start = i;
                while (i < Display.size() && (int)Levels[Display[Order[i]]] >= level)
                {
                    ++i;
                }
                size_t End = i - 1;
                std::reverse(Order.begin() + Start, Order.begin() + End + 1);
            }
            else
            {
                ++i;
            }
        }
    }

    VisualOrder.resize(Display.size());
    for (size_t k = 0; k < Display.size(); ++k)
    {
        int OrigIdx = Display[Order[k]];
        int Cp = Utf32[OrigIdx];
        if (Levels[OrigIdx] % 2 == 1)
        {
            qor::unicode::codepoint_t Mirror = UCD.mirroring((qor::unicode::codepoint_t)Cp);
            if (Mirror != (qor::unicode::codepoint_t)Cp)
            {
                Cp = (int)Mirror;
            }
        }
        VisualOrder[k] = Cp;
    }
}

BidiResolver::BidiResolver()
{
}

BidiResolver::BidiResolver(BidiResolver &&) noexcept
{
}

BidiResolver & BidiResolver::operator =(BidiResolver &&) noexcept
{
    return *this;
}

BidiResolver::~BidiResolver()
{
}

int BidiResolver::ParagraphLevel(const int* Utf32, int Count, int ExplicitLevel)
{
    return EffectiveParagraphLevel(Utf32, Count, ExplicitLevel);
}

void BidiResolver::Resolve(const int* Utf32, int Count, std::vector<uint8_t>& Levels,
                           std::vector<int>* VisualOrder, int ExplicitLevel)
{
    int ParagraphLevel = EffectiveParagraphLevel(Utf32, Count, ExplicitLevel);
    std::vector<bidi_class_t> Types;
    ResolveExplicitLevels(Utf32, Count, ParagraphLevel, Levels, Types);
    ResolveImplicit(Utf32, Count, ParagraphLevel, Levels, Types);

    if (VisualOrder != nullptr)
    {
        std::vector<uint8_t> ReorderLevels = Levels;
        ResolveVisualOrder(Utf32, Count, ParagraphLevel, ReorderLevels, Types, *VisualOrder);
    }
}

}}//qor::bidi