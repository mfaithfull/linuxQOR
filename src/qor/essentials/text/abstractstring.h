// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/abstractstring.md

#ifndef QOR_PP_H_TEXT_ABSTRACTSTRING
#define QOR_PP_H_TEXT_ABSTRACTSTRING

#include <cmath>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include "src/qor/essentials/text/codec/codepages.h"
#include "src/qor/essentials/iterators/iterators.h"
#include "src/qor/essentials/text/codec/codepageregistry.h"
#include "src/qor/essentials/text/unicode/fullcase.h"
#include "src/qor/essentials/text/unicode/collation.h"
#include "src/qor/essentials/text/normalize.h"
#include "src/qor/essentials/text/titlecase.h"
#include "src/qor/essentials/text/segmentation.h"
#include "src/qor/essentials/text/textproperties.h"

namespace qor{

    template< typename C >
    struct std_string_char_for
    {
        typedef C type;
    };

    template<>
    struct std_string_char_for< char8_t >
    {
        typedef char type;
    };

    template<>
    struct std_string_char_for< char16_t >
    {
        typedef std::conditional_t<sizeof(wchar_t)==2, wchar_t, char16_t> type;
    };

    template<>
    struct std_string_char_for< char32_t >
    {
        typedef std::conditional_t<sizeof(wchar_t)==4, wchar_t, char32_t> type;
    };


    template< typename C >
    struct encoding_of
    {
        typedef ASCIICodePage CodePageT;
    };

    template<>
    struct encoding_of< char8_t >
    {
        typedef UTF8CodePage CodePageT;
    };

    template<>
    struct encoding_of< char16_t >
    {
        typedef UTF16CodePage CodePageT;
    };

    template<>
    struct encoding_of< char32_t >
    {
        typedef UTF32CodePage CodePageT;
    };

    enum class ConversionPolicy
    {
        Substitute,
        Strict
    };

    inline bool IsBlankCodePoint(const CodePoint& cp)
    {
        const uint32_t value = cp.Value();
        return (value == 0x0009 || value == 0x0020 || value == 0x00A0 ||
                (value >= 0x2000 && value <= 0x200A) ||
                value == 0x2028 || value == 0x2029 || value == 0x3000);
    }

    template<typename StringT>
    size_t HashCodePoints(const StringT& str)
    {
        auto view = str.view();
        auto codec = str.GetCodec();
        auto chars = view.data();
        size_t available = view.size();
        size_t hash = 0;
        while(available > 0)
        {
            CodePoint cp = codec->Decode(chars, available);
            hash = (hash * 31) + cp.Value();
        }
        return hash;
    }

    template<typename IteratorT, typename CharT>
    bool WhileBlank(IteratorT& it, IteratorT endstop, AbstractCharacterCodec< CharT >* Codec)
    {
        size_t available = static_cast<size_t>(endstop - it);
        const CharT* input = it;
        CodePoint cp = Codec->Decode(input, available);
        return IsBlankCodePoint(cp);
    }

    template<typename ImplT, typename BufferT,
    typename iterator = ImplT::iterator,
    typename const_iterator = ImplT::const_iterator,
    typename reverse_iterator = ImplT::reverse_iterator,
    typename const_reverse_iterator = ImplT::const_reverse_iterator>
    class AbstractString
    {
    public:

        typedef typename BufferT::iterator::value_type CharT;
        typedef std::basic_string< typename std_string_char_for< std::remove_cv_t<CharT> >::type > StdStringT;

        static constexpr size_t npos = static_cast<size_t>(-1);

        //All string classes must implement and expose

        virtual size_t Length() const = 0;
        virtual bool IsEmpty() const = 0;
        virtual void Reset() = 0;
        virtual typename BufferT::View view() const = 0;
        virtual CharT At(size_t index) const = 0;
        virtual ImplT Clone() const = 0;
        virtual BufferT CloneBuffer() const = 0;
        virtual const std::basic_string< typename std_string_char_for< std::remove_cv_t<CharT> >::type > ToStdString() const = 0;
        virtual Mib GetEncoding() const = 0;
        virtual size_t size() const = 0;
        virtual iterator begin() const = 0;
        virtual const_iterator cbegin() const = 0;
        virtual iterator end() const = 0;
        virtual const_iterator cend() const = 0;
        virtual reverse_iterator rbegin() const = 0;
        virtual const_reverse_iterator crbegin() const = 0;
        virtual reverse_iterator rend() const = 0;
        virtual const_reverse_iterator crend() const = 0;

        operator std::basic_string< typename std_string_char_for< std::remove_cv_t<CharT> >::type >() const
        {
            return ToStdString();
        }

        const CharT* c_str() const
        {
            typedef AbstractString< ImplT, BufferT, iterator, const_iterator, reverse_iterator, const_reverse_iterator > SelfT;
            BufferT* buffer = const_cast<SelfT*>(this)->GetModifiableBufferObject();
            if(buffer)
            {
                return buffer->c_str();
            }
            return view().data();
        }

        const CharT* data() const
        {
            return c_str();
        }

        bool operator == (const AbstractString& cmp) const
        {
            return this->view() == cmp.view();
        }

        bool operator != (const AbstractString& cmp) const
        {
            return !(this->view() == cmp.view());
        }

        bool operator < (const AbstractString& cmp) const
        {
            return CodePointCompare(cmp) < 0;
        }

        bool operator <= (const AbstractString& cmp) const
        {
            return CodePointCompare(cmp) <= 0;
        }

        bool operator > (const AbstractString& cmp) const
        {
            return CodePointCompare(cmp) > 0;
        }

        bool operator >= (const AbstractString& cmp) const
        {
            return CodePointCompare(cmp) >= 0;
        }

        bool operator == (const CharT* cmp) const
        {
            return this->view() == std::basic_string_view<CharT>(cmp);
        }

        bool operator != (const CharT* cmp) const
        {
            return !(this->view() == std::basic_string_view<CharT>(cmp));
        }

        bool operator == (const StdStringT& cmp) const
        {
            return ToStdString() == cmp;
        }

        bool operator != (const StdStringT& cmp) const
        {
            return !(ToStdString() == cmp);
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool operator == (const OtherT& cmp) const
        {
            return CodePointCompare(cmp) == 0;
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool operator != (const OtherT& cmp) const
        {
            return CodePointCompare(cmp) != 0;
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool operator < (const OtherT& cmp) const
        {
            return CodePointCompare(cmp) < 0;
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool operator <= (const OtherT& cmp) const
        {
            return CodePointCompare(cmp) <= 0;
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool operator > (const OtherT& cmp) const
        {
            return CodePointCompare(cmp) > 0;
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool operator >= (const OtherT& cmp) const
        {
            return CodePointCompare(cmp) >= 0;
        }

        template<typename OtherT>
        int CodePointCompare(const OtherT& other) const
        {
            AbstractCharacterCodec< CharT >* selfCodec = GetCodec();
            auto otherCodec = other.GetCodec();
            const_iterator a = cbegin();
            const_iterator aEnd = cend();
            auto b = other.cbegin();
            auto bEnd = other.cend();
            typedef std::remove_cv_t<std::remove_reference_t<decltype(*b)>> OtherCharT;

            while(a != aEnd && b != bEnd)
            {
                size_t selfAvailable = static_cast<size_t>(aEnd - a);
                const CharT* selfInput = a;
                CodePoint selfCp = selfCodec->Decode(selfInput, selfAvailable);

                const OtherCharT* otherInput = b;
                size_t otherAvailable = static_cast<size_t>(bEnd - b);
                CodePoint otherCp = otherCodec->Decode(otherInput, otherAvailable);

                if(selfCp.Value() != otherCp.Value())
                {
                    return selfCp.Value() < otherCp.Value() ? -1 : 1;
                }

                ++a;
                ++b;
            }

            if(a == aEnd && b == bEnd)
            {
                return 0;
            }
            return (a == aEnd) ? -1 : 1;
        }

        ImplT& Append(const ImplT& appended)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                auto view = appended.view();
                buffer->Append(view.data(), view.size());
                UpdateLength();
            }
            return *static_cast<ImplT*>(this);
        }

        ImplT& operator += (const ImplT& appended)
        {
            return Append(appended);
        }

        ImplT& Insert(size_t charIndex, const ImplT& inserted)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                size_t unitIndex = UnitIndexOf(charIndex);
                auto view = inserted.view();
                BufferT insertBuffer(view.data(), view.size());
                buffer->Insert(unitIndex, insertBuffer);
                UpdateLength();
            }
            return *static_cast<ImplT*>(this);
        }

        ImplT& EraseInPlace(size_t charIndex, size_t charCount)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer && charCount > 0)
            {
                size_t unitIndex = UnitIndexOf(charIndex);
                size_t endUnitIndex = UnitIndexOf(charIndex + charCount);
                if(endUnitIndex > unitIndex)
                {
                    buffer->Remove(unitIndex, endUnitIndex - unitIndex);
                }
                UpdateLength();
            }
            return *static_cast<ImplT*>(this);
        }

        ImplT& Replace(size_t charIndex, size_t charCount, const ImplT& replacement)
        {
            EraseInPlace(charIndex, charCount);
            Insert(charIndex, replacement);
            return *static_cast<ImplT*>(this);
        }

        ImplT& Resize(size_t charCount)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                size_t current = Length();
                if(charCount < current)
                {
                    EraseInPlace(charCount, current - charCount);
                }
                else if(charCount > current)
                {
                    CharT zero = CharT(0);
                    buffer->Reserve(charCount);
                    for(size_t i = current; i < charCount; ++i)
                    {
                        buffer->Append(&zero, 1);
                    }
                }
                UpdateLength();
            }
            return *static_cast<ImplT*>(this);
        }

        void Reserve(size_t unitCount)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                buffer->Reserve(unitCount);
            }
        }

        size_t Capacity()
        {
            BufferT* buffer = GetModifiableBufferObject();
            return buffer ? buffer->Capacity() : 0;
        }

        void swap(ImplT& other)
        {
            typedef AbstractString< ImplT, BufferT, iterator, const_iterator, reverse_iterator, const_reverse_iterator > BaseT;
            BaseT& selfBase = *this;
            BaseT& otherBase = other;
            BufferT* selfBuffer = selfBase.GetModifiableBufferObject();
            BufferT* otherBuffer = otherBase.GetModifiableBufferObject();
            if(selfBuffer && otherBuffer)
            {
                BufferT held = selfBase.CloneBuffer();
                *selfBuffer = otherBase.CloneBuffer();
                *otherBuffer = held;
                selfBase.UpdateLength();
                otherBase.UpdateLength();
            }
        }

        ImplT& operator = (const CharT* text)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                buffer->Reset();
                if(text != nullptr)
                {
                    size_t unitCount = 0;
                    while(text[unitCount] != CharT(0))
                    {
                        ++unitCount;
                    }
                    buffer->Append(text, unitCount);
                }
                UpdateLength();
            }
            return *static_cast<ImplT*>(this);
        }

        size_t Find(const ImplT& needle) const
        {
            const_iterator it = cbegin();
            const_iterator end = cend();
            size_t index = 0;
            while(it != end)
            {
                if(CodePointsMatchAt(it, end, needle))
                {
                    return index;
                }
                ++it;
                ++index;
            }
            return npos;
        }

        size_t Index(const ImplT& needle) const
        {
            return Find(needle);
        }

        size_t rfind(const ImplT& needle) const
        {
            const_iterator it = cbegin();
            const_iterator end = cend();
            size_t found = npos;
            size_t index = 0;
            while(it != end)
            {
                if(CodePointsMatchAt(it, end, needle))
                {
                    found = index;
                }
                ++it;
                ++index;
            }
            return found;
        }

        bool Contains(const ImplT& needle) const
        {
            return Find(needle) != npos;
        }

        bool StartsWith(const ImplT& prefix) const
        {
            return CodePointsMatchAt(cbegin(), cend(), prefix);
        }

        bool EndsWith(const ImplT& suffix) const
        {
            size_t suffixLength = suffix.Length();
            size_t selfLength = Length();
            if(suffixLength > selfLength)
            {
                return false;
            }
            const_iterator it = cbegin();
            OffsetIterator(it, selfLength - suffixLength);
            return CodePointsMatchAt(it, cend(), suffix);
        }

        size_t Count(const ImplT& needle) const
        {
            size_t needleLength = needle.Length();
            if(needleLength == 0)
            {
                return 0;
            }
            size_t count = 0;
            const_iterator it = cbegin();
            const_iterator end = cend();
            while(it != end)
            {
                if(CodePointsMatchAt(it, end, needle))
                {
                    ++count;
                    OffsetIterator(it, needleLength);
                }
                else
                {
                    ++it;
                }
            }
            return count;
        }

        std::vector<ImplT> Split(const ImplT& separator) const
        {
            std::vector<ImplT> fields;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            size_t separatorLength = separator.Length();
            const_iterator it = cbegin();
            const_iterator end = cend();
            BufferT field;
            while(it != end)
            {
                if(separatorLength > 0 && CodePointsMatchAt(it, end, separator))
                {
                    fields.push_back(ImplT(field));
                    field = BufferT();
                    OffsetIterator(it, separatorLength);
                }
                else
                {
                    size_t available = static_cast<size_t>(end - it);
                    const CharT* input = it;
                    CodePoint cp = Codec->Decode(input, available);
                    EncodeIntoOutput(field, Codec, cp);
                    ++it;
                }
            }
            fields.push_back(ImplT(field));
            return fields;
        }

        template<typename RangeT>
        static ImplT Join(const RangeT& parts, const ImplT& separator)
        {
            ImplT result;
            bool first = true;
            for(const ImplT& part : parts)
            {
                if(!first)
                {
                    result.Append(separator);
                }
                result.Append(part);
                first = false;
            }
            return result;
        }

        std::vector<ImplT> Lines() const
        {
            std::vector<ImplT> lines;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            const_iterator it = cbegin();
            const_iterator end = cend();
            BufferT field;
            bool endedWithTerminator = false;
            while(it != end)
            {
                size_t available = static_cast<size_t>(end - it);
                const CharT* input = it;
                CodePoint cp = Codec->Decode(input, available);
                uint32_t value = cp.Value();
                bool isTerminator = (value == 0x000A || value == 0x000D || value == 0x2028 || value == 0x2029);
                if(isTerminator)
                {
                    if(value == 0x000D)
                    {
                        const_iterator next = it;
                        ++next;
                        if(next != end)
                        {
                            size_t nextAvailable = static_cast<size_t>(end - next);
                            const CharT* nextInput = next;
                            CodePoint nextCp = Codec->Decode(nextInput, nextAvailable);
                            if(nextCp.Value() == 0x000A)
                            {
                                ++it;
                            }
                        }
                    }
                    lines.push_back(ImplT(field));
                    field = BufferT();
                    endedWithTerminator = true;
                }
                else
                {
                    EncodeIntoOutput(field, Codec, cp);
                    endedWithTerminator = false;
                }
                ++it;
            }
            if(!IsEmpty() && !endedWithTerminator)
            {
                lines.push_back(ImplT(field));
            }
            return lines;
        }

        std::vector<ImplT> Tokenize(const ImplT& delimiter) const
        {
            std::vector<ImplT> tokens;
            std::vector<ImplT> fields = Split(delimiter);
            for(size_t i = 0; i < fields.size(); ++i)
            {
                if(!fields[i].IsEmpty())
                {
                    tokens.push_back(fields[i]);
                }
            }
            return tokens;
        }

        //UAX #29 word segmentation through the exported segmentation drivers
        //(segmentation.h; qor_text_plan_8a A6). Words() returns the
        //letter/digit-bearing tokens: the raw UAX #29 segments include the
        //whitespace and punctuation runs, and the IsWordToken filter drops
        //them, so Words("hello world") is {"hello","world"} rather than the
        //three raw segments. The delimiter-only Split/Tokenize are unchanged.
        //Caveat: without the B1 dictionaries the WB machine has no CJK word
        //segmentation, so CJK ideographs come back per-codepoint - Words() is
        //wrong for CJK until B1 lands.
        std::vector<ImplT> Words() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<int> bounds;
            qor::WordBreakPositions(bounds, codePoints);
            std::vector<ImplT> words;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t k = 0; k + 1 < bounds.size(); ++k)
            {
                const int start = bounds[k];
                const int end = bounds[k + 1];
                if(!qor::IsWordToken(codePoints, start, end))
                {
                    continue;
                }
                BufferT field;
                for(int i = start; i < end; ++i)
                {
                    EncodeIntoOutput(field, Codec, CodePoint(codePoints[i]));
                }
                words.push_back(ImplT(field));
            }
            return words;
        }

        //UAX #14 line-break segmentation through the same drivers
        //(qor_text_plan_8a A7). BreakLines() returns the segments between line-
        //break opportunities (soft + hard, kinsoku-aware at the NORMAL style):
        //the UAX #14-aware analog of the newline-only Lines(), which is
        //unchanged. Hard breaks land after the terminator ("one\n" + "two");
        //soft breaks are the indirect opportunities (after the last space,
        //after hyphens, between East Asian codepoints, ...). Width-aware
        //fitting is deferred: it needs a per-codepoint width source (A11) and
        //qor_text has no font metrics. Contract: segmentation.md.
        std::vector<ImplT> BreakLines() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<int> bounds;
            qor::LineBreakPositions(bounds, codePoints);
            std::vector<ImplT> lines;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t k = 0; k + 1 < bounds.size(); ++k)
            {
                BufferT field;
                for(int i = bounds[k]; i < bounds[k + 1]; ++i)
                {
                    EncodeIntoOutput(field, Codec, CodePoint(codePoints[i]));
                }
                lines.push_back(ImplT(field));
            }
            return lines;
        }

        //UAX #29 grapheme segmentation through the same driver (qor_text_plan_8b
        //A5). Graphemes() returns the grapheme clusters of the string - the visual
        //units between grapheme boundaries. A cluster may span several codepoints
        //(combining marks, ZWJ-joined sequences, regional-indicator pairs, Hangul
        //Jamo runs, skin-tone modifiers), so each cluster encodes all its
        //codepoints. Unlike Words() there is no token filtering: a grapheme is a
        //visual unit, not a "word", so whitespace, punctuation and control runs are
        //returned as-is. Grapheme clustering is script-independent - CJK ideographs
        //are each their own cluster (correct, no dictionary gap), and CR+LF is one
        //cluster (UAX #29 GB2). The newline-only Lines() and the codepoint-aware
        //iterators are unchanged. Contract: segmentation.md.
        std::vector<ImplT> Graphemes() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<int> bounds;
            qor::GraphemeBreakPositions(bounds, codePoints);
            std::vector<ImplT> graphemes;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t k = 0; k + 1 < bounds.size(); ++k)
            {
                BufferT field;
                for(int i = bounds[k]; i < bounds[k + 1]; ++i)
                {
                    EncodeIntoOutput(field, Codec, CodePoint(codePoints[i]));
                }
                graphemes.push_back(ImplT(field));
            }
            return graphemes;
        }

        //Whole-string script detection through the exported text-property driver
        //(textproperties.h; qor_text_plan_9 A8). Script() reports the first strong
        //script the break engine's guesser finds, in TS_script - the guesser's
        //native vocabulary (qor_unicode). It is a guess for mono-script input: a
        //mixed-script string reports only its first strong script, and scriptless
        //input (empty, digits-only, punctuation-only) reports DONT_KNOW. This is
        //not UAX #9 and not a per-codepoint script query. Contract:
        //textproperties.md.
        qor::unicode::TS_script Script() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            qor::unicode::TS_script script = qor::unicode::QOR_PP_TS_SCRIPT_DONT_KNOW;
            qor::text_direction_t direction = qor::text_direction_t::DONT_KNOW;
            qor::GuessTextProperties(script, direction, codePoints);
            return script;
        }

        //Whole-string base-direction detection through the same driver
        //(qor_text_plan_9 A8). Direction() reports the first strong base direction
        //the guesser finds, as the local three-value text_direction_t (LTR/RTL/
        //DONT_KNOW) so segment/definitions.h stays out of this header. It is the
        //break engine's base-direction guess, NOT UAX #9 bidirectional resolution
        //(qor_bidi owns that, and qor_text does not link it). CJK/Hangul text and
        //scriptless input report DONT_KNOW. Contract: textproperties.md.
        qor::text_direction_t Direction() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            qor::unicode::TS_script script = qor::unicode::QOR_PP_TS_SCRIPT_DONT_KNOW;
            qor::text_direction_t direction = qor::text_direction_t::DONT_KNOW;
            qor::GuessTextProperties(script, direction, codePoints);
            return direction;
        }

        //Per-codepoint raw East_Asian_Width through the same driver
        //(qor_text_plan_9 A11). EastAsianWidths() returns the real six-value
        //property (N/Na/W/F/H/A) for each codepoint, not the collapsed 1/2-cell
        //model eastasian_width() uses; the caller derives cell width or UAX #11
        //context resolution itself. This is the raw width source A7's deferred
        //width-aware line fitting consumes. Empty string yields an empty vector.
        //Contract: textproperties.md.
        std::vector<qor::unicode::east_asian_width_t> EastAsianWidths() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<qor::unicode::east_asian_width_t> widths;
            qor::EastAsianWidths(widths, codePoints);
            return widths;
        }

        //Whole-string display width in cells (qor_text_plan_9 A11-D3; closes the
        //A7 width-aware fitting gap, greedy fitting itself stays a future item).
        //DisplayWidth() sums the per-codepoint cell widths from the raw
        //East_Asian_Width property: Wide and Fullwidth count as 2 cells,
        //everything else (Neutral, Narrow, Halfwidth, Ambiguous) as 1 - the
        //standard monospace cell model, matching the collapsed eastasian_width()
        //model. Ambiguous collapses to 1 here; UAX #11 context resolution
        //(A -> W in an East Asian context) is consumer policy, not baked in. This
        //is the measurement the future width-aware line fitting
        //(BreakLines(maxWidthCells)) consumes. Empty string yields 0. Contract:
        //textproperties.md.
        int DisplayWidth() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<qor::unicode::east_asian_width_t> widths;
            qor::EastAsianWidths(widths, codePoints);
            int cells = 0;
            for(const qor::unicode::east_asian_width_t width : widths)
            {
                cells += (width == qor::unicode::east_asian_width_t::WIDE
                          || width == qor::unicode::east_asian_width_t::FULLWIDTH) ? 2 : 1;
            }
            return cells;
        }

        //Full Unicode case mapping (core-spec 3.13 "Default Case Algorithms"):
        //the SpecialCasing.txt full mappings plus the UnicodeData.txt simple
        //mappings, with BCP 47 locale tailoring (tr/az/lt) and casing contexts
        //(Final_Sigma, After_I, More_Above, After_Soft_Dotted, Not_Before_Dot)
        //evaluated over the original string. An empty locale selects the root
        //locale, where the language-insensitive rows (e.g. final sigma) still
        //apply. ToUpper/ToLower are implemented by qor::unicode::FullCaseMapping.
        //ToTitle implements core-spec 3.13.2 R3 toTitlecase over UAX #29 word
        //boundaries from qor_textsegment, pairing a whole-string TITLE pass with
        //a whole-string LOWER pass; locale tailoring applies to the Title rows
        //as well (qor::TitleCaseMapping, titlecase.md).
        ImplT ToUpper() const
        {
            return CaseMapped(qor::unicode::case_direction_t::UPPER, std::string_view());
        }

        ImplT ToLower() const
        {
            return CaseMapped(qor::unicode::case_direction_t::LOWER, std::string_view());
        }

        ImplT ToUpper(std::string_view locale) const
        {
            return CaseMapped(qor::unicode::case_direction_t::UPPER, locale);
        }

        ImplT ToLower(std::string_view locale) const
        {
            return CaseMapped(qor::unicode::case_direction_t::LOWER, locale);
        }

        ImplT ToTitle() const
        {
            return TitleMapped(std::string_view());
        }

        ImplT ToTitle(std::string_view locale) const
        {
            return TitleMapped(locale);
        }

        //String-level case folding per CaseFolding.txt (UAX #42 4.2), locale-
        //and context-free; FULL is the default caseless-matching mode.
        ImplT CaseFolded() const
        {
            return CaseFoldMapped(qor::unicode::case_fold_mode_t::FULL);
        }

        ImplT CaseFolded(qor::unicode::case_fold_mode_t mode) const
        {
            return CaseFoldMapped(mode);
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        bool CaselessEquals(const OtherT& other) const
        {
            const std::vector<uint32_t> selfPoints = DecodedCodePoints();
            const std::vector<uint32_t> otherPoints = CodePointsOf(other);
            std::vector<uint32_t> selfFolded;
            std::vector<uint32_t> otherFolded;
            qor::unicode::CaseFoldMapping(selfFolded, selfPoints, qor::unicode::case_fold_mode_t::FULL);
            qor::unicode::CaseFoldMapping(otherFolded, otherPoints, qor::unicode::case_fold_mode_t::FULL);
            return selfFolded == otherFolded;
        }

        //UCA sort key over the DUCET 18.0.0 root at Tertiary strength,
        //Non-ignorable; empty input yields an empty key.
        std::vector<uint16_t> CollationKey() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<uint16_t> key;
            qor::unicode::CollationSortKey(key, codePoints);
            return key;
        }

        template<typename OtherT, typename = decltype(std::declval<const OtherT&>().GetCodec())>
        int CollationCompare(const OtherT& other) const
        {
            const std::vector<uint32_t> selfPoints = DecodedCodePoints();
            const std::vector<uint32_t> otherPoints = CodePointsOf(other);
            return qor::unicode::CollationCompare(selfPoints, otherPoints);
        }

        //String-level Unicode normalization (NFC/NFD/NFKC/NFKD); non-mutating,
        //returns a new string via the exported qor_text driver.
        ImplT Normalize(qor::unicode::normalization_form_t form) const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<uint32_t> normalized;
            NormalizeCodePoints(normalized, codePoints, form);
            BufferT output;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t i = 0; i < normalized.size(); ++i)
            {
                EncodeIntoOutput(output, Codec, CodePoint(normalized[i]));
            }
            return ImplT(output);
        }

        long long ToInteger() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            size_t index = 0;
            bool negative = false;
            if(index < codePoints.size() && (codePoints[index] == '+' || codePoints[index] == '-'))
            {
                negative = (codePoints[index] == '-');
                ++index;
            }
            if(index >= codePoints.size())
            {
                throw std::invalid_argument("ToInteger: no digits");
            }
            long long value = 0;
            while(index < codePoints.size())
            {
                const uint32_t codePoint = codePoints[index];
                if(codePoint < static_cast<uint32_t>('0') || codePoint > static_cast<uint32_t>('9'))
                {
                    throw std::invalid_argument("ToInteger: not a digit");
                }
                value = value * 10 + static_cast<long long>(codePoint - static_cast<uint32_t>('0'));
                ++index;
            }
            return negative ? -value : value;
        }

        double ToDouble() const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            size_t index = 0;
            bool negative = false;
            if(index < codePoints.size() && (codePoints[index] == '+' || codePoints[index] == '-'))
            {
                negative = (codePoints[index] == '-');
                ++index;
            }
            if(index >= codePoints.size())
            {
                throw std::invalid_argument("ToDouble: no digits");
            }
            double mantissa = 0.0;
            size_t fractionDigits = 0;
            bool anyDigits = false;
            while(index < codePoints.size() && IsASCIIDigit(codePoints[index]))
            {
                mantissa = mantissa * 10.0 + static_cast<double>(codePoints[index] - static_cast<uint32_t>('0'));
                ++index;
                anyDigits = true;
            }
            if(index < codePoints.size() && codePoints[index] == '.')
            {
                ++index;
                while(index < codePoints.size() && IsASCIIDigit(codePoints[index]))
                {
                    mantissa = mantissa * 10.0 + static_cast<double>(codePoints[index] - static_cast<uint32_t>('0'));
                    ++fractionDigits;
                    ++index;
                    anyDigits = true;
                }
            }
            if(!anyDigits)
            {
                throw std::invalid_argument("ToDouble: no digits");
            }
            long exponent = 0;
            if(index < codePoints.size() && (codePoints[index] == 'e' || codePoints[index] == 'E'))
            {
                ++index;
                bool exponentNegative = false;
                if(index < codePoints.size() && (codePoints[index] == '+' || codePoints[index] == '-'))
                {
                    exponentNegative = (codePoints[index] == '-');
                    ++index;
                }
                if(index >= codePoints.size())
                {
                    throw std::invalid_argument("ToDouble: malformed exponent");
                }
                long exponentValue = 0;
                bool exponentDigits = false;
                while(index < codePoints.size() && IsASCIIDigit(codePoints[index]))
                {
                    exponentValue = exponentValue * 10 + static_cast<long>(codePoints[index] - static_cast<uint32_t>('0'));
                    ++index;
                    exponentDigits = true;
                }
                if(!exponentDigits)
                {
                    throw std::invalid_argument("ToDouble: malformed exponent");
                }
                exponent = exponentNegative ? -exponentValue : exponentValue;
            }
            if(index < codePoints.size())
            {
                throw std::invalid_argument("ToDouble: trailing input");
            }
            double value = mantissa / std::pow(10.0, static_cast<double>(fractionDigits));
            value *= std::pow(10.0, static_cast<double>(exponent));
            return negative ? -value : value;
        }

        ImplT operator + (const AbstractString& appended) const
        {
            BufferT output;
            const_iterator it = cbegin();
            WriteRemaining(it, output);
            if(appended.size() > 0)
            {
                const_iterator append_it = appended.cbegin();
                appended.WriteRemaining(append_it, output);
            }
            return ImplT(output);
        }

        //All string classes inherit and expose
        template<class Target>
        Target Transcode() const
        {
            return Transcode< Target >(ConversionPolicy::Substitute);
        }

        template<class Target>
        Target Transcode(ConversionPolicy policy) const
        {
            if(IsEmpty())
            {
                return Target();
            }

            typename Target::BufferT output{};
            Target temp;
            AbstractCharacterCodec< typename Target::BufferT::iterator::value_type >* targetCodec = temp.GetCodec();
            const_iterator it = cbegin();
            TranscodeCount(it, Length(), output, targetCodec, policy);
            return Target(output);
        }

        ImplT Left(size_t charCount) const
        {
            if(charCount == 0)
            {
                return ImplT();
            }
            if(charCount >= Length())
            {
                return ImplT(CloneBuffer());
            }
            BufferT output;
            const_iterator it = cbegin();
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT Right(size_t charCount) const
        {
            if( charCount == 0)
            {
                return BufferT();
            }
            if (charCount >= Length())
            {
                return CloneBuffer();
            }
            BufferT output;
            const_iterator it = cbegin();
            size_t offsetCount = Length() - charCount;
            OffsetIterator(it, offsetCount);
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT Mid(size_t from, size_t charCount) const
        {
            if(from >= Length() || charCount == 0)
            {
                return BufferT();
            }
            if(from + charCount > Length())
            {
                charCount = Length() - from;
            }
            BufferT output;
            const_iterator it = cbegin();
            OffsetIterator(it, from);
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT Erase(size_t from, size_t charCount) const
        {
            if(from >= Length() || charCount == 0)
            {
                return CloneBuffer();
            }
            if(from + charCount > Length())
            {
                charCount = Length() - from;
            }
            BufferT output;
            const_iterator in = cbegin();
            WriteUpToCount(in, from, output);
            OffsetIterator(in, charCount);
            WriteRemaining(in, output);
            return ImplT(output);
        }

        ImplT Trim() const
        {
            size_t leading = 0;
            size_t lastContent = 0;
            if(!ScanTrimBounds(leading, lastContent))
            {
                return ImplT();
            }
            BufferT output;
            const_iterator it = cbegin();
            OffsetIterator(it, leading);
            size_t charCount = lastContent - leading + 1;
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        ImplT TrimLeft() const
        {
            BufferT output;
            const_iterator start = cbegin();
            OffsetIterator<const_iterator>(start, &WhileBlank<const_iterator, CharT>, cend());
            if(start == cend())
            {
                return ImplT();
            }
            WriteRemaining(start, output);
            return ImplT(output);
        }

        ImplT TrimRight() const
        {
            size_t leading = 0;
            size_t lastContent = 0;
            if(!ScanTrimBounds(leading, lastContent))
            {
                return ImplT();
            }
            BufferT output;
            const_iterator it = cbegin();
            size_t charCount = lastContent + 1;
            WriteUpToCount(it, charCount, output);
            return ImplT(output);
        }

        void Fill(CharT c)
        {
            FillUpToCount(c, Length());
        }

        void Fill(CharT c, size_t count)
        {
            FillUpToCount(c, count);
        }

        void Fill(const CodePoint& cp)
        {
            FillUpToCount(cp, Length());
        }

        void Fill(const CodePoint& cp, size_t count)
        {
            FillUpToCount(cp, count);
        }

        //Implementation detail used by AbstractString and derived classes
        //has to be public due to use by template members e.g. Transcode.
        AbstractCharacterCodec< CharT >* GetCodec() const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodecCache();
            if(Codec)
            {
                return Codec;
            }
            AnyObject Registration = TheCodePageRegistry()->GetCodePage(GetEncoding());
            Codec = Registration;
            if(Codec == nullptr)
            {
                throw std::logic_error("No CodePage registered for encoding");
            }
            SetCodecCache(Codec);
            return Codec;
        }

    protected:

        //derived classes must override this if they have a modifiable buffer but shouldn't expose it
        virtual BufferT* GetModifiableBufferObject()
        {
            return nullptr;
        }

        //Optionally string classes may override

        virtual void UpdateLength() const{}
        virtual AbstractCharacterCodec< CharT >* GetCodecCache() const{ return nullptr; }
        virtual void SetCodecCache(AbstractCharacterCodec< CharT >* /*codec*/) const{}

    private:

        //Implementation details used only by AbstractString

        static constexpr size_t kMaxCodeUnitsPerCodePoint{6};

        inline void OffsetIterator(const_iterator& it, size_t offsetCount) const
        {
            it += offsetCount;
        }

        template<typename iterator_type>
        inline void OffsetIterator(iterator_type& it, bool(*pred)(iterator_type&, iterator_type, AbstractCharacterCodec< CharT >*), const iterator_type& endstop) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            while(it != endstop && pred(it, endstop, Codec))
            {
                ++it;
            }
        }

        inline void ReverseOffsetIterator(const_iterator& it, size_t offsetCount) const
        {
            while(offsetCount > 0)
            {
                --offsetCount;
                --it;
            }
        }

        inline bool ScanTrimBounds(size_t& leadingCount, size_t& lastContentIndex) const
        {
            const_iterator end = cend();
            const_iterator it = cbegin();
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            size_t index = 0;
            size_t leading = 0;
            size_t lastContent = 0;
            bool hasContent = false;
            bool skipping = true;
            while(it != end)
            {
                if(WhileBlank(it, end, Codec))
                {
                    if(skipping)
                    {
                        ++leading;
                    }
                }
                else
                {
                    skipping = false;
                    hasContent = true;
                    lastContent = index;
                }
                ++it;
                ++index;
            }
            if(!hasContent)
            {
                return false;
            }
            leadingCount = leading;
            lastContentIndex = lastContent;
            return true;
        }

        inline void WriteRemaining(const_iterator& in, BufferT& output) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            while(in != cend())
            {
                size_t charCount = cend() - in;
                const CharT* input = in++;
                CodePoint cp = Codec->Decode(input, charCount);
                EncodeIntoOutput(output, Codec, cp);
            }
        }

        inline bool CodePointsMatchAt(const_iterator it, const_iterator end, const ImplT& needle) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            auto needleIt = needle.cbegin();
            auto needleEnd = needle.cend();
            while(it != end && needleIt != needleEnd)
            {
                size_t available = static_cast<size_t>(end - it);
                const CharT* input = it;
                CodePoint selfCp = Codec->Decode(input, available);

                size_t needleAvailable = static_cast<size_t>(needleEnd - needleIt);
                const CharT* needleInput = needleIt;
                CodePoint needleCp = Codec->Decode(needleInput, needleAvailable);

                if(selfCp.Value() != needleCp.Value())
                {
                    return false;
                }
                ++it;
                ++needleIt;
            }
            return needleIt == needleEnd;
        }

        inline ImplT CaseMapped(qor::unicode::case_direction_t direction, std::string_view locale) const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<uint32_t> mapped;
            qor::unicode::FullCaseMapping(mapped, codePoints, direction, locale);
            BufferT output;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t i = 0; i < mapped.size(); ++i)
            {
                EncodeIntoOutput(output, Codec, CodePoint(mapped[i]));
            }
            return ImplT(output);
        }

        inline ImplT TitleMapped(std::string_view locale) const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<uint32_t> mapped;
            qor::TitleCaseMapping(mapped, codePoints, locale);
            BufferT output;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t i = 0; i < mapped.size(); ++i)
            {
                EncodeIntoOutput(output, Codec, CodePoint(mapped[i]));
            }
            return ImplT(output);
        }

        inline ImplT CaseFoldMapped(qor::unicode::case_fold_mode_t mode) const
        {
            const std::vector<uint32_t> codePoints = DecodedCodePoints();
            std::vector<uint32_t> folded;
            qor::unicode::CaseFoldMapping(folded, codePoints, mode);
            BufferT output;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            for(size_t i = 0; i < folded.size(); ++i)
            {
                EncodeIntoOutput(output, Codec, CodePoint(folded[i]));
            }
            return ImplT(output);
        }

        static inline bool IsASCIIDigit(uint32_t codePoint)
        {
            return codePoint >= static_cast<uint32_t>('0') && codePoint <= static_cast<uint32_t>('9');
        }

        inline std::vector<uint32_t> DecodedCodePoints() const
        {
            std::vector<uint32_t> codePoints;
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            const_iterator it = cbegin();
            const_iterator end = cend();
            while(it != end)
            {
                size_t available = static_cast<size_t>(end - it);
                const CharT* input = it;
                codePoints.push_back(Codec->Decode(input, available).Value());
                ++it;
            }
            return codePoints;
        }

        template<typename OtherT>
        static inline std::vector<uint32_t> CodePointsOf(const OtherT& other)
        {
            std::vector<uint32_t> codePoints;
            auto codec = other.GetCodec();
            auto it = other.cbegin();
            auto end = other.cend();
            typedef std::remove_cv_t<std::remove_reference_t<decltype(*it)>> OtherCharT;
            while(it != end)
            {
                size_t available = static_cast<size_t>(end - it);
                const OtherCharT* input = it;
                codePoints.push_back(codec->Decode(input, available).Value());
                ++it;
            }
            return codePoints;
        }

        inline size_t UnitIndexOf(size_t charIndex) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            const_iterator it = cbegin();
            const_iterator end = cend();
            size_t units = 0;
            size_t remaining = charIndex;
            while(remaining > 0 && it != end)
            {
                size_t available = static_cast<size_t>(end - it);
                const CharT* input = it;
                const CharT* start = input;
                Codec->Decode(input, available);
                units += static_cast<size_t>(input - start);
                ++it;
                --remaining;
            }
            return units;
        }

        inline void FillUpToCount(CharT c, size_t count)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                buffer->Reset();
                while(count-- > 0)
                {
                    buffer->Write(&c, 1);
                }
                UpdateLength();
            }
        }

        inline void FillUpToCount(CodePoint cp, size_t count)
        {
            BufferT* buffer = GetModifiableBufferObject();
            if(buffer)
            {
                AbstractCharacterCodec< CharT >* Codec = GetCodec();
                buffer->Reset();
                CharT interBuffer[kMaxCodeUnitsPerCodePoint]{0};
                while(count-- > 0)
                {
                    size_t capacity = kMaxCodeUnitsPerCodePoint;
                    CharT* space = interBuffer;
                    Codec->Encode(cp, space, capacity);
                    buffer->Write(interBuffer, space - &interBuffer[0]);
                }
                UpdateLength();
            }
        }

        inline void WriteUpToCount(const_iterator& it, size_t& charCount, BufferT& output) const
        {
            AbstractCharacterCodec< CharT >* Codec = GetCodec();
            while(it != cend() && charCount > 0)
            {
                size_t available = cend() - it;
                const CharT* input = it++;
                CodePoint cp = Codec->Decode(input, available);
                EncodeIntoOutput(output, Codec, cp);
                --charCount;
            }
        }

        template<typename TargetBufferT = BufferT, typename TargetCodecT = AbstractCharacterCodec< CharT > >
        inline void EncodeIntoOutput(TargetBufferT& output, TargetCodecT* Codec, const CodePoint& cp) const
        {
            typename TargetBufferT::iterator::value_type interBuffer[kMaxCodeUnitsPerCodePoint]{0};
            size_t capacity = kMaxCodeUnitsPerCodePoint;
            typename TargetBufferT::iterator::value_type* space = interBuffer;
            Codec->Encode(cp, space, capacity);
            output.Write(interBuffer, space - &interBuffer[0]);
        }

        template<typename TargetBufferT, typename TargetCodec>
        inline void TranscodeCount(const_iterator& it, size_t charCount, TargetBufferT& output, TargetCodec* targetCodec, ConversionPolicy policy = ConversionPolicy::Substitute) const
        {
            AbstractCharacterCodec< CharT >* sourceCodec = GetCodec();
            while(it != cend() && charCount > 0)
            {
                size_t available = cend() - it;
                const CharT* input = it;
                const CharT* start = input;
                CodePoint cp = sourceCodec->Decode(input, available);
                if(policy == ConversionPolicy::Strict)
                {
                    if(!SourceRoundTrip(sourceCodec, start, static_cast<size_t>(input - start), cp))
                    {
                        throw std::invalid_argument("Transcode: invalid source input");
                    }
                }
                EncodeIntoOutput<TargetBufferT>(output, targetCodec, cp);
                ++it;
                --charCount;
            }
        }

        inline bool SourceRoundTrip(AbstractCharacterCodec< CharT >* Codec, const CharT* start, size_t consumed, const CodePoint& cp) const
        {
            CharT reEncoded[kMaxCodeUnitsPerCodePoint]{0};
            CharT* space = reEncoded;
            size_t capacity = kMaxCodeUnitsPerCodePoint;
            Codec->Encode(cp, space, capacity);
            const size_t written = kMaxCodeUnitsPerCodePoint - capacity;
            if(written != consumed)
            {
                return false;
            }
            for(size_t unit = 0; unit < written; ++unit)
            {
                if(reEncoded[unit] != start[unit])
                {
                    return false;
                }
            }
            return true;
        }
    };
}//qor

#endif//QOR_PP_H_TEXT_ABSTRACTSTRING
