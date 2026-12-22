// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

/*
LICENSE
	zlib License

	(C) Copyright 2024-2025 Jimmy Lefevre

	This software is provided 'as-is', without any express or implied
	warranty.  In no event will the authors be held liable for any damages
	arising from the use of this software.

	Permission is granted to anyone to use this software for any purpose,
	including commercial applications, and to alter it and redistribute it
	freely, subject to the following restrictions:

	1. The origin of this software must not be misrepresented; you must not
			claim that you wrote the original software. If you use this software
			in a product, an acknowledgment in the product documentation would be
			appreciated but is not required.
	2. Altered source versions must be plainly marked as such, and must not be
			misrepresented as being the original software.
	3. This notice may not be removed or altered from any source distribution.
*/

// doc: docs/src/qor/essentials/text/segment/break_engine.md

#include "src/configuration/configuration.h"

#include "definitions.h"
#include "api.h"
#define QOR_PP_TS__ZERO {}
#define QOR_PP_TS__FOR(I, Start, End) for(size_t I = (Start); I < (End); ++I)
#define QOR_PP_TS__ARRAY_LENGTH(A) (sizeof(A)/sizeof(*(A)))
#define QOR_PP_TS__PASTE_1(A, B) A##B
#define QOR_PP_TS__PASTE_0(A, B) QOR_PP_TS__PASTE_1(A, B)
#define QOR_PP_TS__PASTE(A, B) QOR_PP_TS__PASTE_0(A, B)
#define QOR_PP_TS__IN_SET(X, Set) ((1u << (X)) & (Set))
#define QOR_PP_TS__SET32_0(Arg) | (1u << (Arg)) QOR_PP_TS__SET32_1
#define QOR_PP_TS__SET32_1(Arg) | (1u << (Arg)) QOR_PP_TS__SET32_0
#define QOR_PP_TS__SET32_0End
#define QOR_PP_TS__SET32_1End
#define QOR_PP_TS__SET32(Args) (0u QOR_PP_TS__PASTE(QOR_PP_TS__SET32_0 Args, End))
#include "tables.h"
#include "classification.h"
#include "break_engine.h"

namespace qor{ namespace textsegment{

	void TSDoBreak(TS_break_state *State, int32_t Position, TS_break_flags Flags, TS_direction Direction, TS_direction ParagraphDirection, TS_script Script)
	{
		uint32_t BreakPosition = State->CurrentPosition + (uint32_t)Position;
		if(Flags && (BreakPosition <= State->CurrentPosition))
		{
			TS_break Break = QOR_PP_TS__ZERO;
			Break.Position = (int)BreakPosition;
			Break.Flags = Flags;
			Break.Direction = Direction;
			Break.ParagraphDirection = ParagraphDirection;
			Break.Script = Script;

			if((Flags & QOR_PP_TS_BREAK_FLAG_SCRIPT) && (State->LastScriptBreakScript))
			{
				size_t LastScriptBreakPosition = State->LastScriptBreakPosition;
				uint8_t LastScriptBreakScript = State->LastScriptBreakScript;

				// Resolve bracket scripts here.
				// The only span we can fully resolve is the _previous_ script, but we don't
				// know when it starts, so we might as well tag all of the brackets we have stored so far.
				for(size_t BracketIndex = State->BracketCount; BracketIndex; --BracketIndex)
				{
					TS_bracket *Bracket = &State->Brackets[BracketIndex - 1];

					if(Bracket->Position >= BreakPosition)
					{
						Bracket->Script = (uint8_t)Script;
					}
					else if(Bracket->Position >= LastScriptBreakPosition)
					{
						Bracket->Script = LastScriptBreakScript;
					}
					else
					{
						break;
					}
				}

				State->LastScriptBreakPosition = BreakPosition;
				State->LastScriptBreakScript = (uint8_t)Script;
			}

			if((Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION) && (State->LastDirectionBreakDirection))
			{
				size_t LastDirectionBreakPosition = State->LastDirectionBreakPosition;
				uint8_t LastDirectionBreakDirection = State->LastDirectionBreakDirection;

				for(size_t BracketIndex = State->BracketCount; BracketIndex; --BracketIndex)
				{
					TS_bracket *Bracket = &State->Brackets[BracketIndex - 1];

					if(Bracket->Position >= BreakPosition)
					{
						Bracket->Direction = (uint8_t)Direction;
					}
					else if(Bracket->Position >= LastDirectionBreakPosition)
					{
						Bracket->Direction = LastDirectionBreakDirection;
					}
					else
					{
						break;
					}
				}

				State->LastDirectionBreakPosition = BreakPosition;
				State->LastDirectionBreakDirection = (uint8_t)Direction;
			}

			int Matched = 0;
			QOR_PP_TS__FOR(BreakIndex, 0, State->BreakCount)
			{
				TS_break *Existing = &State->Breaks[BreakIndex];

				if(Existing->Position == Break.Position)
				{
					Existing->Flags |= Break.Flags;

					if(Break.Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION)
					{
						Existing->Direction = Break.Direction;
					}

					if(Break.Flags & QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION)
					{
						Existing->ParagraphDirection = Break.ParagraphDirection;
					}

					if(Break.Flags & QOR_PP_TS_BREAK_FLAG_SCRIPT)
					{
						Existing->Script = Break.Script;
					}

					Matched = 1;

					break;
				}
				else if(Existing->Position < Break.Position)
				{
					// We order breaks in backwards order here, because we want to simply pop them off the top in Break().
					TS_break Swap = *Existing;
					*Existing = Break;
					Break = Swap;
				}
				else if((Break.Flags & QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION) &&
							(Existing->Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION) &&
								!Existing->Direction)
				{
					// Short-circuit coerce neutral blocks to the paragraph direction.
					Existing->Direction = Break.ParagraphDirection;
				}
			}

			State->Breaks[State->BreakCount] = Break;
			State->BreakCount += !Matched;
		}
	}

	void TSDoLineBreak(TS_break_state *State, int Position, uint64_t EffectiveLineBreaks)
	{
		if(EffectiveLineBreaks & QOR_PP_TS__LINE_BREAK_MASK)
		{
			uint8_t Flags = 0;

			if(EffectiveLineBreaks & QOR_PP_TS__LINE_BREAK_ALLOWED_MASK)
			{
				Flags |= QOR_PP_TS_BREAK_FLAG_LINE_SOFT;
			}

			if(EffectiveLineBreaks & QOR_PP_TS__LINE_BREAK_REQUIRED_MASK)
			{
				Flags |= QOR_PP_TS_BREAK_FLAG_LINE_HARD;
			}

			TSDoBreak(State, Position, Flags, 0, 0, 0);
		}
	}

	void TSBreakStateStartParagraph(TS_break_state *State)
	{
		TS_direction ParagraphDirection = State->UserParagraphDirection;
		// At the beginning of a paragraph, we want to pretend like start-of-text is an actual character
		// with bidirectional data that depends on its direction.
		uint32_t StartOfTextBidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI;
		uint32_t Flags = 0;

		if(ParagraphDirection == QOR_PP_TS_DIRECTION_LTR)
		{
			StartOfTextBidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L;
		}
		else if(ParagraphDirection == QOR_PP_TS_DIRECTION_RTL)
		{
			Flags = QOR_PP_TS_BREAK_STATE_FLAG_SAW_R_AFTER_L;
			StartOfTextBidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R;
		}

		State->ParagraphDirection = (uint8_t)ParagraphDirection;
		State->BidirectionalClass1 = (uint8_t)StartOfTextBidirectionalClass;
		State->Flags = Flags;
	}

	void TSFlushDirection(TS_break_state *State, TS_direction *LastDirection, TS_unicode_bidirectional_class BidirectionalClass, int16_t PositionOffset)
	{
		// @Incomplete: ET+ EN -> EN+ EN
		TS_break_flags BreakFlags = 0;
		TS_direction Direction = QOR_PP_TS_DIRECTION_DONT_KNOW;

		switch(BidirectionalClass)
		{
		// @Incomplete: Surely, there are other edge cases we could handle here.
		case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L:
			BreakFlags = QOR_PP_TS_BREAK_FLAG_DIRECTION | QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION;
			Direction = QOR_PP_TS_DIRECTION_LTR;
		break;

		case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R:
			BreakFlags = QOR_PP_TS_BREAK_FLAG_DIRECTION | QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION;
			Direction = QOR_PP_TS_DIRECTION_RTL;
		break;

		case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN:
		case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN:
			// Digits are weak LTR, i.e. they do not influence the paragraph direction.
			BreakFlags = QOR_PP_TS_BREAK_FLAG_DIRECTION;
			Direction = QOR_PP_TS_DIRECTION_LTR;
		break;

		case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI:
			// We've already checked the ParagraphDirection earlier, when coercing neutrals to L or R.
			// If a neutral shows up here, it means that we did not find any way to resolve it to either direction.
			// In this case, neutrals get the unresolved embedding direction.
			BreakFlags = QOR_PP_TS_BREAK_FLAG_DIRECTION;
		break;
		}

		if((BreakFlags & QOR_PP_TS_BREAK_FLAG_DIRECTION) &&
			(Direction != *LastDirection))
		{
			*LastDirection = Direction;
			TSDoBreak(State, PositionOffset, QOR_PP_TS_BREAK_FLAG_DIRECTION, Direction, 0, 0);
		}

		if((BreakFlags & QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION) &&
			!State->ParagraphDirection)
		{
			int32_t StartOfParagraphOffset = (int16_t)(State->ParagraphStartPosition - State->CurrentPosition);
			TSDoBreak(State, StartOfParagraphOffset, QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION, 0, Direction, 0);
			State->ParagraphDirection = (uint8_t)Direction;
		}
	}

	// UAX #29 sentence-boundary machine (A14 / decision D-4, qor_text_plan_6). Runs only
	// when the caller set QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION. It emits
	// QOR_PP_TS_BREAK_FLAG_SENTENCE at the junction before the current codepoint, applying
	// the SB rules in tr29-46 §5.1.1 order (SB1..SB11 then SB998; first match wins).
	// Verified against test/data/SentenceBreakTest-18.0.0.txt (UCD 18.0.0).
	void TSBreakSentence(TS_break_state *State, uint32_t Codepoint, int StartOfText, int EndOfText)
	{
		const uint8_t ATerm = QOR_PP_TS_SENTENCE_BREAK_CLASS_ATerm;
		const uint8_t CR = QOR_PP_TS_SENTENCE_BREAK_CLASS_CR;
		const uint8_t Close = QOR_PP_TS_SENTENCE_BREAK_CLASS_Close;
		const uint8_t Extend = QOR_PP_TS_SENTENCE_BREAK_CLASS_Extend;
		const uint8_t Format = QOR_PP_TS_SENTENCE_BREAK_CLASS_Format;
		const uint8_t LF = QOR_PP_TS_SENTENCE_BREAK_CLASS_LF;
		const uint8_t Lower = QOR_PP_TS_SENTENCE_BREAK_CLASS_Lower;
		const uint8_t Numeric = QOR_PP_TS_SENTENCE_BREAK_CLASS_Numeric;
		const uint8_t Other = QOR_PP_TS_SENTENCE_BREAK_CLASS_Other;
		const uint8_t SContinue = QOR_PP_TS_SENTENCE_BREAK_CLASS_SContinue;
		const uint8_t STerm = QOR_PP_TS_SENTENCE_BREAK_CLASS_STerm;
		const uint8_t Sep = QOR_PP_TS_SENTENCE_BREAK_CLASS_Sep;
		const uint8_t Sp = QOR_PP_TS_SENTENCE_BREAK_CLASS_Sp;
		const uint8_t Upper = QOR_PP_TS_SENTENCE_BREAK_CLASS_Upper;
		const uint8_t SOT = QOR_PP_TS_SENTENCE_BREAK_CLASS_SOT;

		const uint8_t SBC = TSGetUnicodeSentenceBreakClass(Codepoint);

		// ParaSep = (Sep | CR | LF); SATerm = (STerm | ATerm).
		const auto IsParaSep = [&](uint8_t C) { return C == CR || C == LF || C == Sep; };
		const auto IsSATerm = [&](uint8_t C) { return C == ATerm || C == STerm; };
		// SB8's run set is the negation ¬(OLetter|Upper|Lower|ParaSep|SATerm). Extend/Format
		// are transparent via SB5 and never reach here; Close/Sp extend the chain in most
		// states, so the genuine lookahead cases are Numeric and Other (and Close after Sp).
		const auto IsSB8Run = [&](uint8_t C) {
			return C == Close || C == Numeric || C == Other || C == SContinue || C == Sp;
		};

		if(EndOfText)
		{
			// eot is neither Lower nor a run char, so any pending SB8 lookahead failed:
			// SB11 breaks at the pending junction (a past position) before SB2 fires.
			if(State->SentenceBreakSB8Pending)
			{
				int32_t Offset = (int32_t)State->SentenceBreakSB8Position - (int32_t)State->CurrentPosition;
				TSDoBreak(State, Offset, QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0);
				State->SentenceBreakSB8Pending = 0;
			}
			// SB2: Any ÷ eot. Empty text (StartOfText still set) yields nothing.
			if(!StartOfText)
			{
				TSDoBreak(State, 0, QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0);
			}
			return;
		}

		if(StartOfText)
		{
			// SB1: sot ÷ Any.
			TSDoBreak(State, 0, QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0);
			State->LastSentenceBreakClass2 = SOT;
			State->LastSentenceBreakClass = SBC;
			State->SentenceBreakChain = (uint8_t)(IsSATerm(SBC) ? QOR_PP_TS_SENTENCE_BREAK_CHAIN_TERM : QOR_PP_TS_SENTENCE_BREAK_CHAIN_NONE);
			State->SentenceBreakChainIsATerm = (SBC == ATerm) ? 1 : 0;
			return;
		}

		const uint8_t Last = State->LastSentenceBreakClass;
		const uint8_t Last2 = State->LastSentenceBreakClass2;
		const uint8_t Chain = State->SentenceBreakChain;
		const uint8_t ChainIsATerm = State->SentenceBreakChainIsATerm;

		// SB5: Extend/Format are transparent (ignored) unless after sot or ParaSep.
		if((SBC == Extend || SBC == Format) && Last != SOT && !IsParaSep(Last))
		{
			return;
		}

		// Resolve a pending SB8 lookahead. The pending junction is behind us — it is the
		// junction right after the ATerm chain — and SBC is the first codepoint that decides
		// whether a Lower is reachable through the run.
		if(State->SentenceBreakSB8Pending)
		{
			if(SBC == Lower)
			{
				// SB8 matched: the pending junction is a no-break.
				State->SentenceBreakSB8Pending = 0;
			}
			else if(IsSB8Run(SBC))
			{
				// Keep scanning; the pending junction stays undecided.
			}
			else
			{
				// SB8 failed (OLetter/Upper/ParaSep/SATerm/eot): SB11 breaks at the pending
				// junction, which is now a past position.
				int32_t Offset = (int32_t)State->SentenceBreakSB8Position - (int32_t)State->CurrentPosition;
				TSDoBreak(State, Offset, QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0);
				State->SentenceBreakSB8Pending = 0;
			}
		}

		// Decide the junction before SBC. SB1/SB2/SB5 are handled above; SB3..SB11/SB998 here.
		bool DeferSB8 = false;

		if(Last == CR && SBC == LF)
		{
			// SB3: no break within CRLF.
		}
		else if(IsParaSep(Last))
		{
			// SB4: break after paragraph separators.
			TSDoBreak(State, 0, QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0);
		}
		else if(Chain != QOR_PP_TS_SENTENCE_BREAK_CHAIN_NONE)
		{
			// An SATerm chain is active: SB6/SB7/SB8/SB8a/SB9/SB10/SB11.
			if(Last == ATerm && SBC == Numeric)
			{
				// SB6: no break before a number.
			}
			else if(Last == ATerm && (Last2 == Upper || Last2 == Lower) && SBC == Upper)
			{
				// SB7: no break between an uppercase/lowercase initial and a capital.
			}
			else if(SBC == SContinue || IsSATerm(SBC))
			{
				// SB8a: no break before continuation punctuation or another terminator.
			}
			else if(ChainIsATerm && SBC == Lower)
			{
				// SB8 matched directly: no break before a lowercase letter.
			}
			else if(SBC == Sp)
			{
				// Sp extends the chain (SB9/SB10): no break.
			}
			else if(SBC == Close && Chain != QOR_PP_TS_SENTENCE_BREAK_CHAIN_SP)
			{
				// Close extends the chain (SB9): no break. A Close after Sp is a run char.
			}
			else if(ChainIsATerm && IsSB8Run(SBC))
			{
				// SB8 needs lookahead (Numeric/Other, or Close after Sp): defer. The junction
				// is a no-break now; if no Lower is reachable, SB11 breaks here later.
				DeferSB8 = true;
			}
			else if(IsParaSep(SBC))
			{
				// SB9/SB10: no break before a paragraph separator within the chain.
			}
			else
			{
				// SB11: break after the completed terminator chain.
				TSDoBreak(State, 0, QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0);
			}
		}
		else
		{
			// SB998: no break.
		}

		if(DeferSB8)
		{
			State->SentenceBreakSB8Pending = 1;
			State->SentenceBreakSB8Position = State->CurrentPosition;
		}

		// Update the SB5-collapsed previous class and the chain for SBC.
		State->LastSentenceBreakClass2 = Last;
		State->LastSentenceBreakClass = SBC;

		if(IsSATerm(SBC))
		{
			State->SentenceBreakChain = (uint8_t)QOR_PP_TS_SENTENCE_BREAK_CHAIN_TERM;
			State->SentenceBreakChainIsATerm = (SBC == ATerm) ? 1 : 0;
		}
		else if(SBC == Close && (Chain == QOR_PP_TS_SENTENCE_BREAK_CHAIN_TERM || Chain == QOR_PP_TS_SENTENCE_BREAK_CHAIN_CLOSE))
		{
			State->SentenceBreakChain = (uint8_t)QOR_PP_TS_SENTENCE_BREAK_CHAIN_CLOSE;
		}
		else if(SBC == Sp && Chain != QOR_PP_TS_SENTENCE_BREAK_CHAIN_NONE)
		{
			State->SentenceBreakChain = (uint8_t)QOR_PP_TS_SENTENCE_BREAK_CHAIN_SP;
		}
		else
		{
			State->SentenceBreakChain = (uint8_t)QOR_PP_TS_SENTENCE_BREAK_CHAIN_NONE;
		}
	}

	void TSBreakAddCodepoint(TS_break_state *State, uint32_t Codepoint, uint32_t PositionIncrement, int MaybeEndOfText)
	{
		// In these macros, and in FlagState, and in the way we buffer our state in general,
		// index 0 means _after_ the codepoint currently being added,
		// index 1 means _before_ the codepoint currently being added.
	#define QOR_PP_TS_BREAK(Flags, Position) do {FlagState |= ((Flags) << (8 * (Position)));} while(0)
	#define QOR_PP_TS_BREAK2(Flags, Position0, Position1) do {FlagState |= ((Flags) << (8 * (Position0))) | ((Flags) << (8 * (Position1)));} while(0)

		TS_unicode_bidirectional_class BidirectionalClass = TSGetUnicodeBidirectionalClass(Codepoint);
		uint8_t UnicodeFlags = TSGetUnicodeFlags(Codepoint);
		uint32_t MatchingBracket = TSGetUnicodeMirrorCodepoint(Codepoint);
		uint8_t GraphemeBreakClass = TSGetUnicodeGraphemeBreakClass(Codepoint);
		uint8_t LineBreakClass = TSGetUnicodeLineBreakClass(Codepoint);
		uint8_t WordBreakClass = TSGetUnicodeWordBreakClass(Codepoint);
		uint16_t CodepointScriptExtension = TSGetUnicodeScriptExtension(Codepoint);
		uint32_t CodepointScriptCount = (uint32_t)TSScriptExtensionCount(CodepointScriptExtension);
		uint32_t CodepointScriptOffset = (uint32_t)TSScriptExtensionOffset(CodepointScriptExtension);
		uint8_t *CodepointScripts = TSGetScriptExtensions() + CodepointScriptOffset;
		uint32_t FlagState = State->FlagState << 8;
		uint8_t LastLineBreakClass = State->LastLineBreakClass;
		// Super secret cheat code for signaling end-of-text
		int EndOfText = (Codepoint == 3) && MaybeEndOfText;
		int StartOfText = !(State->Flags & QOR_PP_TS_BREAK_STATE_FLAG_STARTED);
		uint32_t LineBreakHistory = State->LineBreakHistory;
		uint32_t WordBreakHistory = State->WordBreakHistory;
		uint8_t LastWordBreakClass = State->LastWordBreakClass;
		int16_t WordBreak2PositionOffset = State->WordBreak2PositionOffset;
		uint8_t LastWordBreakClassIncludingIgnored = State->LastWordBreakClassIncludingIgnored;
		int16_t PositionOffset2 = State->PositionOffset2;
		int16_t PositionOffset3 = State->PositionOffset3;
		uint32_t Flags = State->Flags;
		TS_direction LastDirection = State->LastDirection;
		uint8_t *ScriptSet = State->ScriptSet;
		int16_t ScriptPositionOffset = State->ScriptPositionOffset;
		uint32_t ScriptCount = State->ScriptCount;
		uint32_t ScriptCountAtBeginningOfUpdate = ScriptCount;
		uint8_t BreakScript = ScriptSet[0];
		TSbreak_flush_flags FlushFlags = 0;
		int16_t Bidirectional1PositionOffset = State->Bidirectional1PositionOffset;
		uint8_t Bidirectional2 = State->BidirectionalClass2;
		uint8_t Bidirectional1 = State->BidirectionalClass1;

		if(StartOfText)
		{
			LineBreakHistory = LastLineBreakClass = QOR_PP_TS_LINE_BREAK_CLASS_SOT;
			WordBreakHistory = LastWordBreakClass = QOR_PP_TS_WORD_BREAK_CLASS_SOT;
		}

		// Sentence segmentation (A14): opt-in via the config flag, so existing callers and
		// the goldens are unaffected. Runs beside the grapheme/word/line machines.
		if(State->ConfigFlags & QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION)
		{
			TSBreakSentence(State, Codepoint, StartOfText, EndOfText);
		}

		// Bracket pairing overrides default directions/scripts.
		if((UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_MIRRORED) == QOR_PP_TS_UNICODE_FLAG_OPEN_BRACKET)
		{
			if(State->BracketCount < QOR_PP_TS__ARRAY_LENGTH(State->Brackets))
			{
				TS_bracket *Bracket = &State->Brackets[State->BracketCount++];

				// @Incomplete: Canonicalize the bracket.
				Bracket->Codepoint = Codepoint;
				Bracket->Position = State->CurrentPosition;

				// Unfortunately, because our script/direction breaks are arbitrary lookback now,
				// we have to wait until DoBreak() to resolve these.
				Bracket->Direction = QOR_PP_TS_DIRECTION_DONT_KNOW;
				Bracket->Script = QOR_PP_TS_SCRIPT_DONT_KNOW;

				State->Flags |= QOR_PP_TS_BREAK_STATE_FLAG_LAST_WAS_BRACKET;
			}
		}
		else if((UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_MIRRORED) == QOR_PP_TS_UNICODE_FLAG_CLOSE_BRACKET)
		{
			if(State->BracketCount)
			{
				size_t FoundBracketIndex = 0;
				TS_bracket *FoundBracket = 0;

				// @Incomplete: Canonicalize the bracket.
				QOR_PP_TS__FOR(BracketIndex, 0, State->BracketCount)
				{
					TS_bracket *Bracket = &State->Brackets[State->BracketCount - 1 - BracketIndex];

					if(Bracket->Codepoint == MatchingBracket)
					{
						FoundBracket = Bracket;
						FoundBracketIndex = State->BracketCount - 1 - BracketIndex;

						break;
					}
				}

				if(FoundBracket)
				{
					// In case the bracket hasn't been resolved yet, take the current values.
					uint8_t BracketScript = FoundBracket->Script;
					uint8_t BracketDirection = FoundBracket->Direction;

					if(!BracketScript && ScriptCount)
					{
						BracketScript = ScriptSet[0];
					}

					if(!BracketDirection)
					{
						BracketDirection = (uint8_t)LastDirection;
					}

					if(BracketDirection == QOR_PP_TS_DIRECTION_LTR)
					{
						BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L;
					}
					else if(BracketDirection == QOR_PP_TS_DIRECTION_RTL)
					{
						BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R;
					}

					BidirectionalClass = FoundBracket->Direction;
					CodepointScriptCount = 1;
					CodepointScriptOffset = BracketScript;

					State->BracketCount = (uint32_t)FoundBracketIndex;
				}
			}
		}

		int16_t LineBreak3PositionOffset = State->LineBreak3PositionOffset;
		int16_t LineBreak2PositionOffset = State->LineBreak2PositionOffset;
		int HardLineBreak = 0;
		{ // Line breaking.
			uint64_t LineBreaks = State->LineBreaks << 16;
			uint64_t LineUnbreaks = State->LineUnbreaks << 16;
			uint64_t LineUnbreaksAsync = State->LineUnbreaksAsync << 16;

			#define QOR_PP_TS_C1(A) case QOR_PP_TS_LINE_BREAK_CLASS_##A
			#define QOR_PP_TS_C2(A, B) case (QOR_PP_TS_LINE_BREAK_CLASS_##A << 8) | (QOR_PP_TS_LINE_BREAK_CLASS_##B)
			#define QOR_PP_TS_C3(A, B, C) case (QOR_PP_TS_LINE_BREAK_CLASS_##A << 16) | (QOR_PP_TS_LINE_BREAK_CLASS_##B << 8) | QOR_PP_TS_LINE_BREAK_CLASS_##C
			#define QOR_PP_TS_C4(A, B, C, D) case (QOR_PP_TS_LINE_BREAK_CLASS_##A << 24) | (QOR_PP_TS_LINE_BREAK_CLASS_##B << 16) | (QOR_PP_TS_LINE_BREAK_CLASS_##C << 8) | QOR_PP_TS_LINE_BREAK_CLASS_##D
			#define QOR_PP_TS_REQUIRED_LINE_BREAK(Priority, Position) do {LineBreaks        |= (uint64_t)QOR_PP_TS__LINE_BREAK_REQUIRED##Priority << ((Position) * 16);} while(0)
			#define QOR_PP_TS_LINE_BREAK(Priority, Position)          do {LineBreaks        |= (uint64_t)QOR_PP_TS__LINE_BREAK_ALLOWED##Priority  << ((Position) * 16);} while(0)
			#define QOR_PP_TS_LINE_UNBREAK(Priority, Position)        do {LineUnbreaks      |= (uint64_t)QOR_PP_TS__LINE_BREAK_REQUIRED##Priority << ((Position) * 16);} while(0)
			#define QOR_PP_TS_LINE_UNBREAK_ASYNC(Priority, Position)  do {LineUnbreaksAsync |= (uint64_t)QOR_PP_TS__LINE_BREAK_REQUIRED##Priority << ((Position) * 16);} while(0)

			if(EndOfText)
			{
				// Depending on the current line break state, we might need very different breaks.
				// For now, we copy the transitions from the first row of the transition table, but
				// we might want to special-case these.
				LineBreakClass = QOR_PP_TS_LINE_BREAK_CLASS_Onea;
			}
			else if(LineBreakClass > QOR_PP_TS_LINE_BREAK_CLASS_COUNT)
			{
				// These guys have special rules.
				if((LineBreakClass == QOR_PP_TS_LINE_BREAK_CLASS_CM) || (LineBreakClass == QOR_PP_TS_LINE_BREAK_CLASS_ZWJ))
				{
					if(LineBreakClass == QOR_PP_TS_LINE_BREAK_CLASS_ZWJ)
					{
						QOR_PP_TS_LINE_UNBREAK_ASYNC(3, 0);
					}

					switch(LastLineBreakClass)
					{
					case QOR_PP_TS_LINE_BREAK_CLASS_SOT:
					case QOR_PP_TS_LINE_BREAK_CLASS_BK:
					case QOR_PP_TS_LINE_BREAK_CLASS_CR:
					case QOR_PP_TS_LINE_BREAK_CLASS_LF:
					case QOR_PP_TS_LINE_BREAK_CLASS_NL:
					case QOR_PP_TS_LINE_BREAK_CLASS_SP:
					case QOR_PP_TS_LINE_BREAK_CLASS_ZW:
						LineBreakClass = QOR_PP_TS_LINE_BREAK_CLASS_ALnea;
						break;

					default:
						// The standard says to treat X [CM ZWJ]* as X.
						// This means that we need to hoist [CM ZWJ] completely out of the line breaking logic.
						// However, we give our results in index offsets relative to the current glyph, so we
						// do have to acknowledge that we are skipping glyphs.
						goto LineBreakAbsorbCharacter;
					}
				}
				else if(LineBreakClass == QOR_PP_TS_LINE_BREAK_CLASS_CJ)
				{
					LineBreakClass = (uint8_t)((State->JapaneseLineBreakStyle == QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_STRICT) ? QOR_PP_TS_LINE_BREAK_CLASS_NSea : QOR_PP_TS_LINE_BREAK_CLASS_IDea);
				}
			}

			if(LastLineBreakClass == LineBreakClass)
			{
				// @Incomplete: Handle repeats that aren't SP*.
				if(LineBreakClass == QOR_PP_TS_LINE_BREAK_CLASS_SP)
				{
					goto LineBreakAbsorbCharacter;
				}
			}

			LineBreakHistory = (LineBreakHistory << 8) | LineBreakClass;

			if(EndOfText)
			{
				// x QUPf _eot_
				if((LineBreakHistory & 0xFF00) == (QOR_PP_TS_LINE_BREAK_CLASS_QUPf << 8))
				{
					QOR_PP_TS_LINE_UNBREAK(3, 2);
				}

				if(State->ConfigFlags & QOR_PP_TS_BREAK_CONFIG_FLAG_END_OF_TEXT_GENERATES_HARD_LINE_BREAK)
				{
					// Always break at the end of text.
					QOR_PP_TS_REQUIRED_LINE_BREAK(5, 1);
				}
			}

			QOR_PP_TS_LINE_BREAK(0, 0);
			QOR_PP_TS_LINE_BREAK(0, 1);

			switch(LineBreakClass)
			{
			QOR_PP_TS_C1(BK):
			QOR_PP_TS_C1(CR):
			QOR_PP_TS_C1(LF):
			QOR_PP_TS_C1(NL):
			{
				QOR_PP_TS_LINE_UNBREAK(4, 1);

				// This is the only place that's not the end of text where we generate hard line breaks.
				// When we see a hard line break, we want to reset the direction/script state, so that
				// we generate new direction/script breaks for the new paragraph.
				FlushFlags |= (QOR_PP_TS__BREAK_FLUSH_FLAG_SCRIPT |
											QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_2 |
											QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_1 |
											QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH);
				ScriptCount = 0;
				HardLineBreak = 1;

				QOR_PP_TS_REQUIRED_LINE_BREAK(5, 0);
			} break;

			QOR_PP_TS_C1(ZW): QOR_PP_TS_LINE_BREAK(4, 0); QOR_PP_TS_LINE_UNBREAK(4, 1); break;
			QOR_PP_TS_C1(BB): QOR_PP_TS_LINE_UNBREAK(0, 0); break;

			QOR_PP_TS_C1(GLea):
			QOR_PP_TS_C1(GLnea):
			QOR_PP_TS_C1(OPea):
			QOR_PP_TS_C1(OPnea): QOR_PP_TS_LINE_UNBREAK(3, 0); break;

			QOR_PP_TS_C1(WJ): QOR_PP_TS_LINE_UNBREAK(3, 0); QOR_PP_TS_LINE_UNBREAK(3, 1); break;

			QOR_PP_TS_C1(CLea):
			QOR_PP_TS_C1(CLnea):
			QOR_PP_TS_C1(CPea):
			QOR_PP_TS_C1(CPnea):
			QOR_PP_TS_C1(EXea):
			QOR_PP_TS_C1(EXnea):
			QOR_PP_TS_C1(SY): QOR_PP_TS_LINE_UNBREAK(3, 1); break;

			QOR_PP_TS_C1(IS): QOR_PP_TS_LINE_UNBREAK(2, 1); break;

			QOR_PP_TS_C1(SP): QOR_PP_TS_LINE_UNBREAK(4, 1); QOR_PP_TS_LINE_BREAK(2, 0); break;

			QOR_PP_TS_C1(QU):   QOR_PP_TS_LINE_UNBREAK(1, 1); QOR_PP_TS_LINE_UNBREAK(1, 0); break;
			QOR_PP_TS_C1(QUPi): QOR_PP_TS_LINE_UNBREAK(1, 0); break;
			QOR_PP_TS_C1(QUPf): QOR_PP_TS_LINE_UNBREAK(1, 1); break;
			QOR_PP_TS_C1(CB): QOR_PP_TS_LINE_BREAK(1, 0); QOR_PP_TS_LINE_BREAK(1, 1); break;

			QOR_PP_TS_C1(BAnea):
			QOR_PP_TS_C1(BAea):
			QOR_PP_TS_C1(HH):
			QOR_PP_TS_C1(HY):
			QOR_PP_TS_C1(NSnea):
			QOR_PP_TS_C1(NSea):
			QOR_PP_TS_C1(INnea):
			QOR_PP_TS_C1(INea):
			QOR_PP_TS_LINE_UNBREAK(0, 1); break;
			}

			switch(LineBreakHistory & 0xFFFF)
			{
			QOR_PP_TS_C2(CR, LF):   QOR_PP_TS_LINE_UNBREAK(5, 1); break;
			QOR_PP_TS_C2(ZW, SP):   QOR_PP_TS_LINE_BREAK(4, 0); break;


			QOR_PP_TS_C2(OPea, QUPi):
			QOR_PP_TS_C2(GLea, QUPi):
			QOR_PP_TS_C2(OPea, SP):
			QOR_PP_TS_C2(OPnea,SP):
				QOR_PP_TS_LINE_UNBREAK(3, 0);
				break;

			QOR_PP_TS_C2(SOT, QUPi):
			QOR_PP_TS_C2(BK, QUPi):
			QOR_PP_TS_C2(CR, QUPi):
			QOR_PP_TS_C2(LF, QUPi):
			QOR_PP_TS_C2(NL, QUPi):
			QOR_PP_TS_C2(SP, QUPi):
			QOR_PP_TS_C2(ZW, QUPi):
			QOR_PP_TS_C2(GLnea, QUPi):
			QOR_PP_TS_C2(QU, QUPi):
			QOR_PP_TS_C2(OPnea, QUPi):
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				QOR_PP_TS_LINE_UNBREAK(3, 0);
				break;

			QOR_PP_TS_C2(QUPi, QUPi):
				QOR_PP_TS_LINE_UNBREAK(3, 0);
				QOR_PP_TS_LINE_UNBREAK(1, 2);
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				break;

			QOR_PP_TS_C2(QUPf, QUPi):
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				QOR_PP_TS_LINE_UNBREAK(3, 0);
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				break;

			QOR_PP_TS_C2(QUPf, GLnea):
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				QOR_PP_TS_LINE_UNBREAK(3, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				break;

			QOR_PP_TS_C2(QUPf, BK):
			QOR_PP_TS_C2(QUPf, CR):
			QOR_PP_TS_C2(QUPf, LF):
			QOR_PP_TS_C2(QUPf, NL):
			QOR_PP_TS_C2(QUPf, ZW):
			QOR_PP_TS_C2(QUPf, WJ):
			QOR_PP_TS_C2(QUPf, CLnea):
			QOR_PP_TS_C2(QUPf, CPnea):
			QOR_PP_TS_C2(QUPf, EXnea):
			QOR_PP_TS_C2(QUPf, SY):
			QOR_PP_TS_C2(QUPf, IS):
			QOR_PP_TS_C2(QUPf, SP):
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				break;

			QOR_PP_TS_C2(QUPf, QUPf):
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				break;

			QOR_PP_TS_C2(QUPf, QU):
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				break;

			QOR_PP_TS_C2(QUPf, GLea):
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				QOR_PP_TS_LINE_UNBREAK(3, 1);
				break;

			QOR_PP_TS_C2(QUPf, CPea):
			QOR_PP_TS_C2(QUPf, CLea):
			QOR_PP_TS_C2(QUPf, EXea):
				QOR_PP_TS_LINE_UNBREAK(3, 2);
				break;

			QOR_PP_TS_C2(QUPi, QU):
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				QOR_PP_TS_LINE_UNBREAK(1, 2);
				break;

			QOR_PP_TS_C2(QUPi, QUPf):
				QOR_PP_TS_LINE_UNBREAK(1, 1);
				QOR_PP_TS_LINE_UNBREAK(1, 0);
				QOR_PP_TS_LINE_UNBREAK(1, 2);
				break;

			QOR_PP_TS_C2(QUPi, GLnea):
				QOR_PP_TS_LINE_UNBREAK(1, 2);
				QOR_PP_TS_LINE_UNBREAK(3, 1);
				break;

			QOR_PP_TS_C2(QUPi, Onea): QOR_PP_TS_C2(QUPi, Ope): QOR_PP_TS_C2(QUPi, BK): QOR_PP_TS_C2(QUPi, CR): QOR_PP_TS_C2(QUPi, LF): QOR_PP_TS_C2(QUPi, NL): QOR_PP_TS_C2(QUPi, SP): QOR_PP_TS_C2(QUPi, ZW):
			QOR_PP_TS_C2(QUPi, WJ): QOR_PP_TS_C2(QUPi, CLnea): QOR_PP_TS_C2(QUPi, CPnea): QOR_PP_TS_C2(QUPi, EXnea): QOR_PP_TS_C2(QUPi, SY): QOR_PP_TS_C2(QUPi, BAnea):
			QOR_PP_TS_C2(QUPi, OPnea): QOR_PP_TS_C2(QUPi, IS): QOR_PP_TS_C2(QUPi, NSnea): QOR_PP_TS_C2(QUPi, B2): QOR_PP_TS_C2(QUPi, CB):
			QOR_PP_TS_C2(QUPi, HY): QOR_PP_TS_C2(QUPi, HH): QOR_PP_TS_C2(QUPi, INnea): QOR_PP_TS_C2(QUPi, BB): QOR_PP_TS_C2(QUPi, HL): QOR_PP_TS_C2(QUPi, ALnea): QOR_PP_TS_C2(QUPi, ALpe): QOR_PP_TS_C2(QUPi, NU): QOR_PP_TS_C2(QUPi, PRnea):
			QOR_PP_TS_C2(QUPi, IDnea): QOR_PP_TS_C2(QUPi, IDpe): QOR_PP_TS_C2(QUPi, EBnea): QOR_PP_TS_C2(QUPi, POnea): QOR_PP_TS_C2(QUPi, JV): QOR_PP_TS_C2(QUPi, JT): QOR_PP_TS_C2(QUPi, AP): QOR_PP_TS_C2(QUPi, AK):
			QOR_PP_TS_C2(QUPi, DOTTED_CIRCLE): QOR_PP_TS_C2(QUPi, AS): QOR_PP_TS_C2(QUPi, VF): QOR_PP_TS_C2(QUPi, VI): QOR_PP_TS_C2(QUPi, RI):
				QOR_PP_TS_LINE_UNBREAK(1, 2); break;


			QOR_PP_TS_C2(QUPf, Onea): QOR_PP_TS_C2(QUPf, Ope):
			QOR_PP_TS_C2(QUPf, BAnea):
			QOR_PP_TS_C2(QUPf, OPnea): QOR_PP_TS_C2(QUPf, NSnea): QOR_PP_TS_C2(QUPf, B2): QOR_PP_TS_C2(QUPf, CB):
			QOR_PP_TS_C2(QUPf, HY): QOR_PP_TS_C2(QUPf, HH): QOR_PP_TS_C2(QUPf, INnea): QOR_PP_TS_C2(QUPf, BB): QOR_PP_TS_C2(QUPf, HL): QOR_PP_TS_C2(QUPf, ALnea): QOR_PP_TS_C2(QUPf, ALpe): QOR_PP_TS_C2(QUPf, NU): QOR_PP_TS_C2(QUPf, PRnea):
			QOR_PP_TS_C2(QUPf, IDnea): QOR_PP_TS_C2(QUPf, IDpe): QOR_PP_TS_C2(QUPf, EBnea): QOR_PP_TS_C2(QUPf, POnea): QOR_PP_TS_C2(QUPf, JV): QOR_PP_TS_C2(QUPf, JT): QOR_PP_TS_C2(QUPf, AP): QOR_PP_TS_C2(QUPf, AK):
			QOR_PP_TS_C2(QUPf, DOTTED_CIRCLE): QOR_PP_TS_C2(QUPf, AS): QOR_PP_TS_C2(QUPf, VF): QOR_PP_TS_C2(QUPf, VI): QOR_PP_TS_C2(QUPf, RI):
				QOR_PP_TS_LINE_UNBREAK(1, 1); break;

			QOR_PP_TS_C2(SOT, QU): QOR_PP_TS_C2(SOT, QUPf):
			QOR_PP_TS_C2(Onea, QU): QOR_PP_TS_C2(Ope, QU): QOR_PP_TS_C2(BK, QU): QOR_PP_TS_C2(CR, QU): QOR_PP_TS_C2(LF, QU): QOR_PP_TS_C2(NL, QU): QOR_PP_TS_C2(SP, QU): QOR_PP_TS_C2(ZW, QU):
			QOR_PP_TS_C2(WJ, QU): QOR_PP_TS_C2(GLnea, QU): QOR_PP_TS_C2(CLnea, QU): QOR_PP_TS_C2(CPnea, QU): QOR_PP_TS_C2(EXnea, QU): QOR_PP_TS_C2(SY, QU): QOR_PP_TS_C2(BAnea, QU):
			QOR_PP_TS_C2(OPnea, QU): QOR_PP_TS_C2(QU, QU): QOR_PP_TS_C2(IS, QU): QOR_PP_TS_C2(NSnea, QU): QOR_PP_TS_C2(B2, QU): QOR_PP_TS_C2(CB, QU):
			QOR_PP_TS_C2(HY, QU): QOR_PP_TS_C2(HH, QU): QOR_PP_TS_C2(INnea, QU): QOR_PP_TS_C2(BB, QU): QOR_PP_TS_C2(HL, QU): QOR_PP_TS_C2(ALnea, QU): QOR_PP_TS_C2(ALpe, QU): QOR_PP_TS_C2(NU, QU): QOR_PP_TS_C2(PRnea, QU):
			QOR_PP_TS_C2(IDnea, QU): QOR_PP_TS_C2(IDpe, QU): QOR_PP_TS_C2(EBnea, QU): QOR_PP_TS_C2(POnea, QU): QOR_PP_TS_C2(JV, QU): QOR_PP_TS_C2(JT, QU): QOR_PP_TS_C2(AP, QU): QOR_PP_TS_C2(AK, QU):
			QOR_PP_TS_C2(DOTTED_CIRCLE, QU): QOR_PP_TS_C2(AS, QU): QOR_PP_TS_C2(VF, QU): QOR_PP_TS_C2(VI, QU): QOR_PP_TS_C2(RI, QU):
			QOR_PP_TS_C2(Onea, QUPi): QOR_PP_TS_C2(Ope, QUPi):
			QOR_PP_TS_C2(WJ, QUPi): QOR_PP_TS_C2(CLnea, QUPi): QOR_PP_TS_C2(CPnea, QUPi): QOR_PP_TS_C2(EXnea, QUPi): QOR_PP_TS_C2(SY, QUPi): QOR_PP_TS_C2(BAnea, QUPi):
			QOR_PP_TS_C2(IS, QUPi):
			QOR_PP_TS_C2(NSnea, QUPi):
			QOR_PP_TS_C2(B2, QUPi):
			QOR_PP_TS_C2(CB, QUPi):
			QOR_PP_TS_C2(HY, QUPi): QOR_PP_TS_C2(HH, QUPi): QOR_PP_TS_C2(INnea, QUPi): QOR_PP_TS_C2(BB, QUPi): QOR_PP_TS_C2(HL, QUPi): QOR_PP_TS_C2(ALnea, QUPi): QOR_PP_TS_C2(ALpe, QUPi): QOR_PP_TS_C2(NU, QUPi): QOR_PP_TS_C2(PRnea, QUPi):
			QOR_PP_TS_C2(IDnea, QUPi): QOR_PP_TS_C2(IDpe, QUPi): QOR_PP_TS_C2(EBnea, QUPi): QOR_PP_TS_C2(POnea, QUPi): QOR_PP_TS_C2(JV, QUPi): QOR_PP_TS_C2(JT, QUPi): QOR_PP_TS_C2(AP, QUPi): QOR_PP_TS_C2(AK, QUPi):
			QOR_PP_TS_C2(DOTTED_CIRCLE, QUPi): QOR_PP_TS_C2(AS, QUPi): QOR_PP_TS_C2(VF, QUPi): QOR_PP_TS_C2(VI, QUPi): QOR_PP_TS_C2(RI, QUPi):
			QOR_PP_TS_C2(Onea, QUPf): QOR_PP_TS_C2(Ope, QUPf): QOR_PP_TS_C2(BK, QUPf): QOR_PP_TS_C2(CR, QUPf): QOR_PP_TS_C2(LF, QUPf): QOR_PP_TS_C2(NL, QUPf): QOR_PP_TS_C2(SP, QUPf): QOR_PP_TS_C2(ZW, QUPf):
			QOR_PP_TS_C2(WJ, QUPf): QOR_PP_TS_C2(GLnea, QUPf): QOR_PP_TS_C2(CLnea, QUPf): QOR_PP_TS_C2(CPnea, QUPf): QOR_PP_TS_C2(EXnea, QUPf): QOR_PP_TS_C2(SY, QUPf): QOR_PP_TS_C2(BAnea, QUPf):
			QOR_PP_TS_C2(OPnea, QUPf): QOR_PP_TS_C2(QU, QUPf): QOR_PP_TS_C2(IS, QUPf): QOR_PP_TS_C2(NSnea, QUPf): QOR_PP_TS_C2(B2, QUPf): QOR_PP_TS_C2(CB, QUPf):
			QOR_PP_TS_C2(HY, QUPf): QOR_PP_TS_C2(HH, QUPf): QOR_PP_TS_C2(INnea, QUPf): QOR_PP_TS_C2(BB, QUPf): QOR_PP_TS_C2(HL, QUPf): QOR_PP_TS_C2(ALnea, QUPf): QOR_PP_TS_C2(ALpe, QUPf): QOR_PP_TS_C2(NU, QUPf): QOR_PP_TS_C2(PRnea, QUPf):
			QOR_PP_TS_C2(IDnea, QUPf): QOR_PP_TS_C2(IDpe, QUPf): QOR_PP_TS_C2(EBnea, QUPf): QOR_PP_TS_C2(POnea, QUPf): QOR_PP_TS_C2(JV, QUPf): QOR_PP_TS_C2(JT, QUPf): QOR_PP_TS_C2(AP, QUPf): QOR_PP_TS_C2(AK, QUPf):
			QOR_PP_TS_C2(DOTTED_CIRCLE, QUPf): QOR_PP_TS_C2(AS, QUPf): QOR_PP_TS_C2(VF, QUPf): QOR_PP_TS_C2(VI, QUPf): QOR_PP_TS_C2(RI, QUPf):
				QOR_PP_TS_LINE_UNBREAK(1, 1); QOR_PP_TS_LINE_UNBREAK(1, 0); break;

			QOR_PP_TS_C2(HL, NU): QOR_PP_TS_C2(ALnea, NU): QOR_PP_TS_C2(ALpe, NU): QOR_PP_TS_C2(ALea, NU): QOR_PP_TS_C2(DOTTED_CIRCLE, NU):
			QOR_PP_TS_C2(NU, ALnea): QOR_PP_TS_C2(NU, ALpe): QOR_PP_TS_C2(NU, ALea): QOR_PP_TS_C2(NU, DOTTED_CIRCLE): QOR_PP_TS_C2(NU, HL):
			QOR_PP_TS_C2(PRnea, IDnea): QOR_PP_TS_C2(PRnea, IDea): QOR_PP_TS_C2(PRnea, IDpe): QOR_PP_TS_C2(PRnea, EBea): QOR_PP_TS_C2(PRnea, EBnea): QOR_PP_TS_C2(PRnea, EM):
			QOR_PP_TS_C2(PRea, IDnea): QOR_PP_TS_C2(PRea, IDea): QOR_PP_TS_C2(PRea, IDpe): QOR_PP_TS_C2(PRea, EBea): QOR_PP_TS_C2(PRea, EBnea): QOR_PP_TS_C2(PRea, EM):
			QOR_PP_TS_C2(IDnea, POea): QOR_PP_TS_C2(IDnea, POnea): QOR_PP_TS_C2(IDea, POea): QOR_PP_TS_C2(IDea, POnea): QOR_PP_TS_C2(IDpe, POea): QOR_PP_TS_C2(IDpe, POnea):
			QOR_PP_TS_C2(EBnea, POea): QOR_PP_TS_C2(EBnea, POnea): QOR_PP_TS_C2(EBea, POea): QOR_PP_TS_C2(EBea, POnea): QOR_PP_TS_C2(EM, POea): QOR_PP_TS_C2(EM, POnea):
			QOR_PP_TS_C2(PRea, ALea): QOR_PP_TS_C2(PRea, ALnea): QOR_PP_TS_C2(PRea, ALpe): QOR_PP_TS_C2(PRea, DOTTED_CIRCLE): QOR_PP_TS_C2(PRea, HL):
			QOR_PP_TS_C2(PRnea, ALea): QOR_PP_TS_C2(PRnea, ALnea): QOR_PP_TS_C2(PRnea, ALpe): QOR_PP_TS_C2(PRnea, DOTTED_CIRCLE): QOR_PP_TS_C2(PRnea, HL):
			QOR_PP_TS_C2(POea, ALea): QOR_PP_TS_C2(POea, ALnea): QOR_PP_TS_C2(POea, ALpe): QOR_PP_TS_C2(POea, DOTTED_CIRCLE): QOR_PP_TS_C2(POea, HL):
			QOR_PP_TS_C2(POnea, ALea): QOR_PP_TS_C2(POnea, ALnea): QOR_PP_TS_C2(POnea, ALpe): QOR_PP_TS_C2(POnea, DOTTED_CIRCLE): QOR_PP_TS_C2(POnea, HL):
			QOR_PP_TS_C2(ALea, PRea): QOR_PP_TS_C2(ALea, PRnea): QOR_PP_TS_C2(ALea, POea): QOR_PP_TS_C2(ALea, POnea):
			QOR_PP_TS_C2(ALnea, PRea): QOR_PP_TS_C2(ALpe, PRea): QOR_PP_TS_C2(ALnea, PRnea): QOR_PP_TS_C2(ALpe, PRnea): QOR_PP_TS_C2(ALnea, POea): QOR_PP_TS_C2(ALpe, POea): QOR_PP_TS_C2(ALnea, POnea): QOR_PP_TS_C2(ALpe, POnea):
			QOR_PP_TS_C2(DOTTED_CIRCLE, PRea): QOR_PP_TS_C2(DOTTED_CIRCLE, PRnea): QOR_PP_TS_C2(DOTTED_CIRCLE, POea): QOR_PP_TS_C2(DOTTED_CIRCLE, POnea):
			QOR_PP_TS_C2(HL, PRea): QOR_PP_TS_C2(HL, PRnea): QOR_PP_TS_C2(HL, POea): QOR_PP_TS_C2(HL, POnea):
			QOR_PP_TS_C2(NU, POea): QOR_PP_TS_C2(NU, POnea): QOR_PP_TS_C2(NU, PRea): QOR_PP_TS_C2(NU, PRnea): QOR_PP_TS_C2(NU, NU):
			QOR_PP_TS_C2(POea, NU): QOR_PP_TS_C2(POnea, NU): QOR_PP_TS_C2(PRea, NU): QOR_PP_TS_C2(PRnea, NU):
			QOR_PP_TS_C2(SY, HL):
			QOR_PP_TS_C2(JL, JL): QOR_PP_TS_C2(JL, JV): QOR_PP_TS_C2(JL, H2): QOR_PP_TS_C2(JL, H3):
			QOR_PP_TS_C2(JV, JV): QOR_PP_TS_C2(JV, JT): QOR_PP_TS_C2(H2, JV): QOR_PP_TS_C2(H2, JT):
			QOR_PP_TS_C2(JT, JT): QOR_PP_TS_C2(H3, JT):
			QOR_PP_TS_C2(JL, POea): QOR_PP_TS_C2(JL, POnea): QOR_PP_TS_C2(JV, POea): QOR_PP_TS_C2(JV, POnea): QOR_PP_TS_C2(JT, POea): QOR_PP_TS_C2(JT, POnea):
			QOR_PP_TS_C2(H2, POea): QOR_PP_TS_C2(H2, POnea): QOR_PP_TS_C2(H3, POea): QOR_PP_TS_C2(H3, POnea):
			QOR_PP_TS_C2(PRea, JL): QOR_PP_TS_C2(PRea, JV): QOR_PP_TS_C2(PRea, JT): QOR_PP_TS_C2(PRea, H2): QOR_PP_TS_C2(PRea, H3):
			QOR_PP_TS_C2(PRnea, JL): QOR_PP_TS_C2(PRnea, JV): QOR_PP_TS_C2(PRnea, JT): QOR_PP_TS_C2(PRnea, H2): QOR_PP_TS_C2(PRnea, H3):
			QOR_PP_TS_C2(ALea, ALea): QOR_PP_TS_C2(ALea, ALnea): QOR_PP_TS_C2(ALea, ALpe): QOR_PP_TS_C2(ALea, DOTTED_CIRCLE): QOR_PP_TS_C2(ALea, HL):
			QOR_PP_TS_C2(ALnea, ALea): QOR_PP_TS_C2(ALpe, ALea): QOR_PP_TS_C2(ALnea, ALnea): QOR_PP_TS_C2(ALpe, ALnea): QOR_PP_TS_C2(ALnea, ALpe): QOR_PP_TS_C2(ALpe, ALpe): QOR_PP_TS_C2(ALnea, DOTTED_CIRCLE): QOR_PP_TS_C2(ALpe, DOTTED_CIRCLE): QOR_PP_TS_C2(ALnea, HL): QOR_PP_TS_C2(ALpe, HL):
			QOR_PP_TS_C2(DOTTED_CIRCLE, ALea): QOR_PP_TS_C2(DOTTED_CIRCLE, ALnea): QOR_PP_TS_C2(DOTTED_CIRCLE, ALpe): QOR_PP_TS_C2(DOTTED_CIRCLE, DOTTED_CIRCLE): QOR_PP_TS_C2(DOTTED_CIRCLE, HL):
			QOR_PP_TS_C2(HL, ALea): QOR_PP_TS_C2(HL, ALnea): QOR_PP_TS_C2(HL, ALpe): QOR_PP_TS_C2(HL, DOTTED_CIRCLE): QOR_PP_TS_C2(HL, HL):
			QOR_PP_TS_C2(AP, AK): QOR_PP_TS_C2(AP, DOTTED_CIRCLE): QOR_PP_TS_C2(AP, AS):
			QOR_PP_TS_C2(AK, VF): QOR_PP_TS_C2(AK, VI): QOR_PP_TS_C2(DOTTED_CIRCLE, VF): QOR_PP_TS_C2(DOTTED_CIRCLE, VI): QOR_PP_TS_C2(AS, VF): QOR_PP_TS_C2(AS, VI):
			QOR_PP_TS_C2(IS, ALea): QOR_PP_TS_C2(IS, ALnea): QOR_PP_TS_C2(IS, ALpe): QOR_PP_TS_C2(IS, DOTTED_CIRCLE): QOR_PP_TS_C2(IS, HL):
			QOR_PP_TS_C2(ALea, OPnea): QOR_PP_TS_C2(ALnea, OPnea): QOR_PP_TS_C2(ALpe, OPnea): QOR_PP_TS_C2(DOTTED_CIRCLE, OPnea): QOR_PP_TS_C2(HL, OPnea): QOR_PP_TS_C2(NU, OPnea):
			QOR_PP_TS_C2(CPnea, ALea): QOR_PP_TS_C2(CPnea, ALnea): QOR_PP_TS_C2(CPnea, ALpe): QOR_PP_TS_C2(CPnea, DOTTED_CIRCLE): QOR_PP_TS_C2(CPnea, HL): QOR_PP_TS_C2(CPnea, NU):
			QOR_PP_TS_C2(EBea, EM): QOR_PP_TS_C2(EBnea, EM): QOR_PP_TS_C2(Ope, EM): QOR_PP_TS_C2(IDpe, EM): QOR_PP_TS_C2(ALpe, EM):
			QOR_PP_TS_C2(HY, NU): QOR_PP_TS_C2(IS, NU):
				QOR_PP_TS_LINE_UNBREAK(0, 1); break;

			QOR_PP_TS_C2(Oea, GLea):QOR_PP_TS_C2(Oea, GLnea):
			QOR_PP_TS_C2(Onea, GLea):QOR_PP_TS_C2(Onea, GLnea):
			QOR_PP_TS_C2(Ope, GLea):QOR_PP_TS_C2(Ope, GLnea):
			QOR_PP_TS_C2(BK, GLea):QOR_PP_TS_C2(BK, GLnea):
			QOR_PP_TS_C2(CR, GLea):QOR_PP_TS_C2(CR, GLnea):
			QOR_PP_TS_C2(LF, GLea):QOR_PP_TS_C2(LF, GLnea):
			QOR_PP_TS_C2(NL, GLea):QOR_PP_TS_C2(NL, GLnea):
			QOR_PP_TS_C2(ZW, GLea):QOR_PP_TS_C2(ZW, GLnea):
			QOR_PP_TS_C2(WJ, GLea):QOR_PP_TS_C2(WJ, GLnea):
			QOR_PP_TS_C2(GLea, GLea):QOR_PP_TS_C2(GLea, GLnea):
			QOR_PP_TS_C2(GLnea, GLea):QOR_PP_TS_C2(GLnea, GLnea):
			QOR_PP_TS_C2(CLea, GLea):QOR_PP_TS_C2(CLea, GLnea):
			QOR_PP_TS_C2(CLnea, GLea):QOR_PP_TS_C2(CLnea, GLnea):
			QOR_PP_TS_C2(CPea, GLea):QOR_PP_TS_C2(CPea, GLnea):
			QOR_PP_TS_C2(CPnea, GLea):QOR_PP_TS_C2(CPnea, GLnea):
			QOR_PP_TS_C2(EXea, GLea):QOR_PP_TS_C2(EXea, GLnea):
			QOR_PP_TS_C2(EXnea, GLea):QOR_PP_TS_C2(EXnea, GLnea):
			QOR_PP_TS_C2(SY, GLea):QOR_PP_TS_C2(SY, GLnea):
			QOR_PP_TS_C2(BAea, GLea):QOR_PP_TS_C2(BAea, GLnea):
			QOR_PP_TS_C2(BAnea, GLea):QOR_PP_TS_C2(BAnea, GLnea):
			QOR_PP_TS_C2(OPea, GLea):QOR_PP_TS_C2(OPea, GLnea):
			QOR_PP_TS_C2(OPnea, GLea):QOR_PP_TS_C2(OPnea, GLnea):
			QOR_PP_TS_C2(QU, GLea):QOR_PP_TS_C2(QU, GLnea):
			QOR_PP_TS_C2(QUPi, GLea):
			QOR_PP_TS_C2(IS, GLea):QOR_PP_TS_C2(IS, GLnea):
			QOR_PP_TS_C2(NSea, GLea):QOR_PP_TS_C2(NSea, GLnea):
			QOR_PP_TS_C2(NSnea, GLea):QOR_PP_TS_C2(NSnea, GLnea):
			QOR_PP_TS_C2(B2, GLea):QOR_PP_TS_C2(B2, GLnea):
			QOR_PP_TS_C2(CB, GLea):QOR_PP_TS_C2(CB, GLnea):
			QOR_PP_TS_C2(INea, GLea):QOR_PP_TS_C2(INea, GLnea):
			QOR_PP_TS_C2(INnea, GLea):QOR_PP_TS_C2(INnea, GLnea):
			QOR_PP_TS_C2(BB, GLea):QOR_PP_TS_C2(BB, GLnea):
			QOR_PP_TS_C2(HL, GLea):QOR_PP_TS_C2(HL, GLnea):
			QOR_PP_TS_C2(ALea, GLea):QOR_PP_TS_C2(ALea, GLnea):
			QOR_PP_TS_C2(ALnea, GLea):QOR_PP_TS_C2(ALnea, GLnea):
			QOR_PP_TS_C2(ALpe, GLea):QOR_PP_TS_C2(ALpe, GLnea):
			QOR_PP_TS_C2(NU, GLea):QOR_PP_TS_C2(NU, GLnea):
			QOR_PP_TS_C2(PRea, GLea):QOR_PP_TS_C2(PRea, GLnea):
			QOR_PP_TS_C2(PRnea, GLea):QOR_PP_TS_C2(PRnea, GLnea):
			QOR_PP_TS_C2(IDea, GLea):QOR_PP_TS_C2(IDea, GLnea):
			QOR_PP_TS_C2(IDnea, GLea):QOR_PP_TS_C2(IDnea, GLnea):
			QOR_PP_TS_C2(IDpe, GLea):QOR_PP_TS_C2(IDpe, GLnea):
			QOR_PP_TS_C2(EBea, GLea):QOR_PP_TS_C2(EBea, GLnea):
			QOR_PP_TS_C2(EBnea, GLea):QOR_PP_TS_C2(EBnea, GLnea):
			QOR_PP_TS_C2(EM, GLea):QOR_PP_TS_C2(EM, GLnea):
			QOR_PP_TS_C2(POea, GLea):QOR_PP_TS_C2(POea, GLnea):
			QOR_PP_TS_C2(POnea, GLea):QOR_PP_TS_C2(POnea, GLnea):
			QOR_PP_TS_C2(JL, GLea):QOR_PP_TS_C2(JL, GLnea):
			QOR_PP_TS_C2(JV, GLea):QOR_PP_TS_C2(JV, GLnea):
			QOR_PP_TS_C2(JT, GLea):QOR_PP_TS_C2(JT, GLnea):
			QOR_PP_TS_C2(H2, GLea):QOR_PP_TS_C2(H2, GLnea):
			QOR_PP_TS_C2(H3, GLea):QOR_PP_TS_C2(H3, GLnea):
			QOR_PP_TS_C2(AP, GLea):QOR_PP_TS_C2(AP, GLnea):
			QOR_PP_TS_C2(AK, GLea):QOR_PP_TS_C2(AK, GLnea):
			QOR_PP_TS_C2(DOTTED_CIRCLE, GLea):QOR_PP_TS_C2(DOTTED_CIRCLE, GLnea):
			QOR_PP_TS_C2(AS, GLea):QOR_PP_TS_C2(AS, GLnea):
			QOR_PP_TS_C2(VF, GLea):QOR_PP_TS_C2(VF, GLnea):
			QOR_PP_TS_C2(VI, GLea):QOR_PP_TS_C2(VI, GLnea):
			QOR_PP_TS_C2(RI, GLea):QOR_PP_TS_C2(RI, GLnea):
				QOR_PP_TS_LINE_UNBREAK(3, 1); break;


			QOR_PP_TS_C2(CLea, NSnea): QOR_PP_TS_C2(CLea, NSea): QOR_PP_TS_C2(CLnea, NSnea): QOR_PP_TS_C2(CLnea, NSea):
			QOR_PP_TS_C2(CPea, NSnea): QOR_PP_TS_C2(CPea, NSea): QOR_PP_TS_C2(CPnea, NSnea): QOR_PP_TS_C2(CPnea, NSea):
			QOR_PP_TS_C2(B2, B2):
				QOR_PP_TS_LINE_UNBREAK(2, 1); break;

			QOR_PP_TS_C2(RI, RI): // (RI RI)* RI x RI
				QOR_PP_TS_LINE_UNBREAK(0, 1);
				LineBreakHistory = 0;
				break;
			}

			switch(LineBreakHistory & 0xFFFFFF)
			{
			QOR_PP_TS_C3(SOT, QUPi, SP): QOR_PP_TS_C3(BK, QUPi, SP): QOR_PP_TS_C3(CR, QUPi, SP): QOR_PP_TS_C3(LF, QUPi, SP): QOR_PP_TS_C3(NL, QUPi, SP): QOR_PP_TS_C3(OPea, QUPi, SP): QOR_PP_TS_C3(OPnea, QUPi, SP):
			QOR_PP_TS_C3(SP, QUPi, SP): QOR_PP_TS_C3(ZW, QUPi, SP): QOR_PP_TS_C3(QU, QUPi, SP): QOR_PP_TS_C3(QUPi, QUPi, SP): QOR_PP_TS_C3(QUPf, QUPi, SP): QOR_PP_TS_C3(GLea, QUPi, SP): QOR_PP_TS_C3(GLnea, QUPi, SP):
				QOR_PP_TS_LINE_UNBREAK(3, 0); break;

			QOR_PP_TS_C3(SP, IS, NU):
				QOR_PP_TS_LINE_BREAK(3, 2); break;

			QOR_PP_TS_C3(CLea, SP, NSnea): QOR_PP_TS_C3(CLea, SP, NSea): QOR_PP_TS_C3(CLnea, SP, NSnea): QOR_PP_TS_C3(CLnea, SP, NSea):
			QOR_PP_TS_C3(CPea, SP, NSnea): QOR_PP_TS_C3(CPea, SP, NSea): QOR_PP_TS_C3(CPnea, SP, NSnea): QOR_PP_TS_C3(CPnea, SP, NSea):
			QOR_PP_TS_C3(B2, SP, B2):
				QOR_PP_TS_LINE_UNBREAK(2, 1); break;

			QOR_PP_TS_C3(SOT, HY, ALnea): QOR_PP_TS_C3(SOT, HY, ALpe): QOR_PP_TS_C3(SOT, HY, ALea): QOR_PP_TS_C3(SOT, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(SOT, HH, ALnea): QOR_PP_TS_C3(SOT, HH, ALpe): QOR_PP_TS_C3(SOT, HH, ALea): QOR_PP_TS_C3(SOT, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(SOT, HY, HL): QOR_PP_TS_C3(SOT, HH, HL):
			QOR_PP_TS_C3(BK, HY, ALnea): QOR_PP_TS_C3(BK, HY, ALpe): QOR_PP_TS_C3(BK, HY, ALea): QOR_PP_TS_C3(BK, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(BK, HH, ALnea): QOR_PP_TS_C3(BK, HH, ALpe): QOR_PP_TS_C3(BK, HH, ALea): QOR_PP_TS_C3(BK, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(BK, HY, HL): QOR_PP_TS_C3(BK, HH, HL):
			QOR_PP_TS_C3(LF, HY, ALnea): QOR_PP_TS_C3(LF, HY, ALpe): QOR_PP_TS_C3(LF, HY, ALea): QOR_PP_TS_C3(LF, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(LF, HH, ALnea): QOR_PP_TS_C3(LF, HH, ALpe): QOR_PP_TS_C3(LF, HH, ALea): QOR_PP_TS_C3(LF, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(LF, HY, HL): QOR_PP_TS_C3(LF, HH, HL):
			QOR_PP_TS_C3(NL, HY, ALnea): QOR_PP_TS_C3(NL, HY, ALpe): QOR_PP_TS_C3(NL, HY, ALea): QOR_PP_TS_C3(NL, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(NL, HH, ALnea): QOR_PP_TS_C3(NL, HH, ALpe): QOR_PP_TS_C3(NL, HH, ALea): QOR_PP_TS_C3(NL, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(NL, HY, HL): QOR_PP_TS_C3(NL, HH, HL):
			QOR_PP_TS_C3(CR, HY, ALnea): QOR_PP_TS_C3(CR, HY, ALpe): QOR_PP_TS_C3(CR, HY, ALea): QOR_PP_TS_C3(CR, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(CR, HH, ALnea): QOR_PP_TS_C3(CR, HH, ALpe): QOR_PP_TS_C3(CR, HH, ALea): QOR_PP_TS_C3(CR, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(CR, HY, HL): QOR_PP_TS_C3(CR, HH, HL):
			QOR_PP_TS_C3(SP, HY, ALnea): QOR_PP_TS_C3(SP, HY, ALpe): QOR_PP_TS_C3(SP, HY, ALea): QOR_PP_TS_C3(SP, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(SP, HH, ALnea): QOR_PP_TS_C3(SP, HH, ALpe): QOR_PP_TS_C3(SP, HH, ALea): QOR_PP_TS_C3(SP, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(SP, HY, HL): QOR_PP_TS_C3(SP, HH, HL):
			QOR_PP_TS_C3(ZW, HY, ALnea): QOR_PP_TS_C3(ZW, HY, ALpe): QOR_PP_TS_C3(ZW, HY, ALea): QOR_PP_TS_C3(ZW, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(ZW, HH, ALnea): QOR_PP_TS_C3(ZW, HH, ALpe): QOR_PP_TS_C3(ZW, HH, ALea): QOR_PP_TS_C3(ZW, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(ZW, HY, HL): QOR_PP_TS_C3(ZW, HH, HL):
			QOR_PP_TS_C3(CB, HY, ALnea): QOR_PP_TS_C3(CB, HY, ALpe): QOR_PP_TS_C3(CB, HY, ALea): QOR_PP_TS_C3(CB, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(CB, HH, ALnea): QOR_PP_TS_C3(CB, HH, ALpe): QOR_PP_TS_C3(CB, HH, ALea): QOR_PP_TS_C3(CB, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(CB, HY, HL): QOR_PP_TS_C3(CB, HH, HL):
			QOR_PP_TS_C3(GLnea, HY, ALnea): QOR_PP_TS_C3(GLnea, HY, ALpe): QOR_PP_TS_C3(GLnea, HY, ALea): QOR_PP_TS_C3(GLnea, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(GLnea, HH, ALnea): QOR_PP_TS_C3(GLnea, HH, ALpe): QOR_PP_TS_C3(GLnea, HH, ALea): QOR_PP_TS_C3(GLnea, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(GLnea, HY, HL): QOR_PP_TS_C3(GLnea, HH, HL):
			QOR_PP_TS_C3(GLea, HY, ALnea): QOR_PP_TS_C3(GLea, HY, ALpe): QOR_PP_TS_C3(GLea, HY, ALea): QOR_PP_TS_C3(GLea, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(GLea, HH, ALnea): QOR_PP_TS_C3(GLea, HH, ALpe): QOR_PP_TS_C3(GLea, HH, ALea): QOR_PP_TS_C3(GLea, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(GLea, HY, HL): QOR_PP_TS_C3(GLea, HH, HL):
			QOR_PP_TS_C3(NU, SY, POea): QOR_PP_TS_C3(NU, SY, POnea): QOR_PP_TS_C3(NU, SY, PRea): QOR_PP_TS_C3(NU, SY, PRnea): QOR_PP_TS_C3(NU, SY, NU):
			QOR_PP_TS_C3(NU, IS, POea): QOR_PP_TS_C3(NU, IS, POnea): QOR_PP_TS_C3(NU, IS, PRea): QOR_PP_TS_C3(NU, IS, PRnea): QOR_PP_TS_C3(NU, IS, NU):
			QOR_PP_TS_C3(NU, CLea, POea): QOR_PP_TS_C3(NU, CLea, POnea): QOR_PP_TS_C3(NU, CLea, PRea): QOR_PP_TS_C3(NU, CLea, PRnea):
			QOR_PP_TS_C3(NU, CLnea, POea): QOR_PP_TS_C3(NU, CLnea, POnea): QOR_PP_TS_C3(NU, CLnea, PRea): QOR_PP_TS_C3(NU, CLnea, PRnea):
			QOR_PP_TS_C3(NU, CPea, POea): QOR_PP_TS_C3(NU, CPea, POnea): QOR_PP_TS_C3(NU, CPea, PRea): QOR_PP_TS_C3(NU, CPea, PRnea):
			QOR_PP_TS_C3(NU, CPnea, POea): QOR_PP_TS_C3(NU, CPnea, POnea): QOR_PP_TS_C3(NU, CPnea, PRea): QOR_PP_TS_C3(NU, CPnea, PRnea):
			QOR_PP_TS_C3(AK, VI, AK): QOR_PP_TS_C3(AK, VI, DOTTED_CIRCLE): QOR_PP_TS_C3(DOTTED_CIRCLE, VI, AK): QOR_PP_TS_C3(DOTTED_CIRCLE, VI, DOTTED_CIRCLE): QOR_PP_TS_C3(AS, VI, AK): QOR_PP_TS_C3(AS, VI, DOTTED_CIRCLE):
				QOR_PP_TS_LINE_UNBREAK(0, 1); break;

			QOR_PP_TS_C3(POea, OPea, NU): QOR_PP_TS_C3(POea, OPnea, NU): QOR_PP_TS_C3(POnea, OPea, NU): QOR_PP_TS_C3(POnea, OPnea, NU):
			QOR_PP_TS_C3(PRea, OPea, NU): QOR_PP_TS_C3(PRea, OPnea, NU): QOR_PP_TS_C3(PRnea, OPea, NU): QOR_PP_TS_C3(PRnea, OPnea, NU):
				QOR_PP_TS_LINE_UNBREAK(0, 2); break;

			QOR_PP_TS_C3(AK, AK, VF): QOR_PP_TS_C3(AK, DOTTED_CIRCLE, VF): QOR_PP_TS_C3(AK, AS, VF):
			QOR_PP_TS_C3(DOTTED_CIRCLE, AK, VF): QOR_PP_TS_C3(DOTTED_CIRCLE, DOTTED_CIRCLE, VF): QOR_PP_TS_C3(DOTTED_CIRCLE, AS, VF):
			QOR_PP_TS_C3(AS, AK, VF): QOR_PP_TS_C3(AS, DOTTED_CIRCLE, VF): QOR_PP_TS_C3(AS, AS, VF):
				QOR_PP_TS_LINE_UNBREAK(0, 2); break;

			QOR_PP_TS_C3(HL, HH, Oea): QOR_PP_TS_C3(HL, HH, Onea): QOR_PP_TS_C3(HL, HH, Ope): QOR_PP_TS_C3(HL, HH, BK): QOR_PP_TS_C3(HL, HH, CR): QOR_PP_TS_C3(HL, HH, LF):
			QOR_PP_TS_C3(HL, HH, NL): QOR_PP_TS_C3(HL, HH, SP): QOR_PP_TS_C3(HL, HH, ZW): QOR_PP_TS_C3(HL, HH, WJ): QOR_PP_TS_C3(HL, HH, GLea): QOR_PP_TS_C3(HL, HH, GLnea):
			QOR_PP_TS_C3(HL, HH, CLea): QOR_PP_TS_C3(HL, HH, CLnea): QOR_PP_TS_C3(HL, HH, CPea): QOR_PP_TS_C3(HL, HH, CPnea): QOR_PP_TS_C3(HL, HH, EXea): QOR_PP_TS_C3(HL, HH, EXnea):
			QOR_PP_TS_C3(HL, HH, SY): QOR_PP_TS_C3(HL, HH, BAea): QOR_PP_TS_C3(HL, HH, BAnea): QOR_PP_TS_C3(HL, HH, OPea): QOR_PP_TS_C3(HL, HH, OPnea): QOR_PP_TS_C3(HL, HH, QU):
			QOR_PP_TS_C3(HL, HH, QUPi): QOR_PP_TS_C3(HL, HH, QUPf): QOR_PP_TS_C3(HL, HH, IS): QOR_PP_TS_C3(HL, HH, NSea): QOR_PP_TS_C3(HL, HH, NSnea): QOR_PP_TS_C3(HL, HH, B2):
			QOR_PP_TS_C3(HL, HH, CB): QOR_PP_TS_C3(HL, HH, HY): QOR_PP_TS_C3(HL, HH, HH): QOR_PP_TS_C3(HL, HH, INea): QOR_PP_TS_C3(HL, HH, INnea): QOR_PP_TS_C3(HL, HH, BB):
			QOR_PP_TS_C3(HL, HH, ALea): QOR_PP_TS_C3(HL, HH, ALnea): QOR_PP_TS_C3(HL, HH, ALpe): QOR_PP_TS_C3(HL, HH, NU): QOR_PP_TS_C3(HL, HH, PRea): QOR_PP_TS_C3(HL, HH, PRnea): QOR_PP_TS_C3(HL, HH, IDea):
			QOR_PP_TS_C3(HL, HH, IDnea): QOR_PP_TS_C3(HL, HH, IDpe): QOR_PP_TS_C3(HL, HH, EBea): QOR_PP_TS_C3(HL, HH, EBnea): QOR_PP_TS_C3(HL, HH, EM): QOR_PP_TS_C3(HL, HH, POea):
			QOR_PP_TS_C3(HL, HH, POnea): QOR_PP_TS_C3(HL, HH, JL): QOR_PP_TS_C3(HL, HH, JV): QOR_PP_TS_C3(HL, HH, JT): QOR_PP_TS_C3(HL, HH, H2): QOR_PP_TS_C3(HL, HH, H3):
			QOR_PP_TS_C3(HL, HH, AP): QOR_PP_TS_C3(HL, HH, AK): QOR_PP_TS_C3(HL, HH, DOTTED_CIRCLE): QOR_PP_TS_C3(HL, HH, AS): QOR_PP_TS_C3(HL, HH, VF): QOR_PP_TS_C3(HL, HH, VI): QOR_PP_TS_C3(HL, HH, RI):
			QOR_PP_TS_C3(HL, HY, Oea): QOR_PP_TS_C3(HL, HY, Onea): QOR_PP_TS_C3(HL, HY, Ope): QOR_PP_TS_C3(HL, HY, BK): QOR_PP_TS_C3(HL, HY, CR): QOR_PP_TS_C3(HL, HY, LF):
			QOR_PP_TS_C3(HL, HY, NL): QOR_PP_TS_C3(HL, HY, SP): QOR_PP_TS_C3(HL, HY, ZW): QOR_PP_TS_C3(HL, HY, WJ): QOR_PP_TS_C3(HL, HY, GLea): QOR_PP_TS_C3(HL, HY, GLnea):
			QOR_PP_TS_C3(HL, HY, CLea): QOR_PP_TS_C3(HL, HY, CLnea): QOR_PP_TS_C3(HL, HY, CPea): QOR_PP_TS_C3(HL, HY, CPnea): QOR_PP_TS_C3(HL, HY, EXea): QOR_PP_TS_C3(HL, HY, EXnea):
			QOR_PP_TS_C3(HL, HY, SY): QOR_PP_TS_C3(HL, HY, BAea): QOR_PP_TS_C3(HL, HY, BAnea): QOR_PP_TS_C3(HL, HY, OPea): QOR_PP_TS_C3(HL, HY, OPnea): QOR_PP_TS_C3(HL, HY, QU):
			QOR_PP_TS_C3(HL, HY, QUPi): QOR_PP_TS_C3(HL, HY, QUPf): QOR_PP_TS_C3(HL, HY, IS): QOR_PP_TS_C3(HL, HY, NSea): QOR_PP_TS_C3(HL, HY, NSnea): QOR_PP_TS_C3(HL, HY, B2):
			QOR_PP_TS_C3(HL, HY, CB): QOR_PP_TS_C3(HL, HY, HY): QOR_PP_TS_C3(HL, HY, HH): QOR_PP_TS_C3(HL, HY, INea): QOR_PP_TS_C3(HL, HY, INnea): QOR_PP_TS_C3(HL, HY, BB):
			QOR_PP_TS_C3(HL, HY, ALea): QOR_PP_TS_C3(HL, HY, ALnea): QOR_PP_TS_C3(HL, HY, ALpe): QOR_PP_TS_C3(HL, HY, NU): QOR_PP_TS_C3(HL, HY, PRea): QOR_PP_TS_C3(HL, HY, PRnea): QOR_PP_TS_C3(HL, HY, IDea):
			QOR_PP_TS_C3(HL, HY, IDnea): QOR_PP_TS_C3(HL, HY, IDpe): QOR_PP_TS_C3(HL, HY, EBea): QOR_PP_TS_C3(HL, HY, EBnea): QOR_PP_TS_C3(HL, HY, EM): QOR_PP_TS_C3(HL, HY, POea):
			QOR_PP_TS_C3(HL, HY, POnea): QOR_PP_TS_C3(HL, HY, JL): QOR_PP_TS_C3(HL, HY, JV): QOR_PP_TS_C3(HL, HY, JT): QOR_PP_TS_C3(HL, HY, H2): QOR_PP_TS_C3(HL, HY, H3):
			QOR_PP_TS_C3(HL, HY, AP): QOR_PP_TS_C3(HL, HY, AK): QOR_PP_TS_C3(HL, HY, DOTTED_CIRCLE): QOR_PP_TS_C3(HL, HY, AS): QOR_PP_TS_C3(HL, HY, VF): QOR_PP_TS_C3(HL, HY, VI): QOR_PP_TS_C3(HL, HY, RI):
				QOR_PP_TS_LINE_UNBREAK(0, 1); break;
			}

			switch(LineBreakHistory)
			{
			QOR_PP_TS_C4(NU, SY, CLnea, POnea): QOR_PP_TS_C4(NU, SY, CLnea, POea): QOR_PP_TS_C4(NU, SY, CLnea, PRnea): QOR_PP_TS_C4(NU, SY, CLnea, PRea):
			QOR_PP_TS_C4(NU, SY, CLea, POnea): QOR_PP_TS_C4(NU, SY, CLea, POea): QOR_PP_TS_C4(NU, SY, CLea, PRnea): QOR_PP_TS_C4(NU, SY, CLea, PRea):
			QOR_PP_TS_C4(NU, SY, CPnea, POnea): QOR_PP_TS_C4(NU, SY, CPnea, POea): QOR_PP_TS_C4(NU, SY, CPnea, PRnea): QOR_PP_TS_C4(NU, SY, CPnea, PRea):
			QOR_PP_TS_C4(NU, SY, CPea, POnea): QOR_PP_TS_C4(NU, SY, CPea, POea): QOR_PP_TS_C4(NU, SY, CPea, PRnea): QOR_PP_TS_C4(NU, SY, CPea, PRea):
			QOR_PP_TS_C4(NU, IS, CLnea, POnea): QOR_PP_TS_C4(NU, IS, CLnea, POea): QOR_PP_TS_C4(NU, IS, CLnea, PRnea): QOR_PP_TS_C4(NU, IS, CLnea, PRea):
			QOR_PP_TS_C4(NU, IS, CLea, POnea): QOR_PP_TS_C4(NU, IS, CLea, POea): QOR_PP_TS_C4(NU, IS, CLea, PRnea): QOR_PP_TS_C4(NU, IS, CLea, PRea):
			QOR_PP_TS_C4(NU, IS, CPnea, POnea): QOR_PP_TS_C4(NU, IS, CPnea, POea): QOR_PP_TS_C4(NU, IS, CPnea, PRnea): QOR_PP_TS_C4(NU, IS, CPnea, PRea):
			QOR_PP_TS_C4(NU, IS, CPea, POnea): QOR_PP_TS_C4(NU, IS, CPea, POea): QOR_PP_TS_C4(NU, IS, CPea, PRnea): QOR_PP_TS_C4(NU, IS, CPea, PRea):
				QOR_PP_TS_LINE_UNBREAK(0, 1); break;

			QOR_PP_TS_C4(POea, OPea, IS, NU): QOR_PP_TS_C4(POea, OPnea, IS, NU): QOR_PP_TS_C4(POnea, OPea, IS, NU): QOR_PP_TS_C4(POnea, OPnea, IS, NU):
			QOR_PP_TS_C4(PRea, OPea, IS, NU): QOR_PP_TS_C4(PRea, OPnea, IS, NU): QOR_PP_TS_C4(PRnea, OPea, IS, NU): QOR_PP_TS_C4(PRnea, OPnea, IS, NU):
				QOR_PP_TS_LINE_UNBREAK(0, 3); break;
			}

			if(StartOfText)
			{
				// Never break lines.
				QOR_PP_TS_LINE_UNBREAK(5, 1);
				// Always break graphemes.
				QOR_PP_TS_BREAK(QOR_PP_TS_BREAK_FLAG_GRAPHEME, 1);
			}

			#undef QOR_PP_TS_C1
			#undef QOR_PP_TS_C2
			#undef QOR_PP_TS_C3
			#undef QOR_PP_TS_C4
			#undef QOR_PP_TS_REQUIRED_LINE_BREAK
			#undef QOR_PP_TS_LINE_BREAK
			#undef QOR_PP_TS_LINE_UNBREAK

			{
				uint64_t EffectiveLineBreaks = LineBreaks & ~(LineUnbreaks | LineUnbreaksAsync);

				TSDoLineBreak(State, PositionOffset3 + LineBreak3PositionOffset, EffectiveLineBreaks >> 48);
				if(EndOfText)
				{
					TSDoLineBreak(State, PositionOffset2 + LineBreak2PositionOffset, EffectiveLineBreaks >> 32);
					{ // @Cleanup: This is the same flag code as DoLineBreak, but we want to use FlagState buffering for this.
						// The only places where we want to manually call DoBreak is for asynchronous/buffered guys.
						uint8_t FlushedLineFlags = 0;
						if((EffectiveLineBreaks >> 16) & QOR_PP_TS__LINE_BREAK_ALLOWED_MASK) FlushedLineFlags |= QOR_PP_TS_BREAK_FLAG_LINE_SOFT;
						if((EffectiveLineBreaks >> 16) & QOR_PP_TS__LINE_BREAK_REQUIRED_MASK) FlushedLineFlags |= QOR_PP_TS_BREAK_FLAG_LINE_HARD;

						QOR_PP_TS_BREAK(FlushedLineFlags, 1);
					}
					// Lines are never broken after the end of text.
				}
			}

			State->LineBreaks = LineBreaks;
			State->LineUnbreaks = LineUnbreaks;
			State->LineBreak2PositionOffset = 0;
			State->LineBreak3PositionOffset = LineBreak2PositionOffset;
			State->LastLineBreakClass = LineBreakClass;
			State->LineBreakHistory = LineBreakHistory;

			if(0)
			{
				LineBreakAbsorbCharacter:;
				// The buffered positions lag behind the current codepoint, so we have to step them
				// by the increments of the codepoints they lag by, not by PositionIncrement.
				// Increments do not have to be uniform, so these can differ.
				State->LineBreak2PositionOffset += PositionOffset2;
				State->LineBreak3PositionOffset += (int16_t)(PositionOffset3 - PositionOffset2);
			}

			// This always gets updated.
			State->LineUnbreaksAsync = LineUnbreaksAsync;
		}

		// Script breaking.
		if(EndOfText)
		{
			FlushFlags |= QOR_PP_TS__BREAK_FLUSH_FLAG_SCRIPT;
		}

		if(CodepointScriptCount < 2)
		{
			// We special case this entire path because, supposedly, this is the common case.
			uint8_t CodepointScript = (uint8_t)CodepointScriptOffset;

			if((CodepointScript == QOR_PP_TS_SCRIPT_DONT_KNOW) ||
				(CodepointScript == QOR_PP_TS_SCRIPT_DEFAULT) ||
				(CodepointScript == QOR_PP_TS_SCRIPT_DEFAULT2))
			{
				// Nothing to do.
			}
			else
			{
				uint32_t ScriptSetMatch = 0;
				QOR_PP_TS__FOR(ScriptIndex, 0, ScriptCount)
				{
					ScriptSetMatch |= (ScriptSet[ScriptIndex] == CodepointScript);
				}

				if(!ScriptSetMatch)
				{
					FlushFlags |= QOR_PP_TS__BREAK_FLUSH_FLAG_SCRIPT;
				}

				ScriptCount = 1;
				ScriptSet[0] = CodepointScript;
			}
		}
		else
		{
			// Refine the script set.
			size_t NewScriptCount = 0;

			{
				size_t CodepointScriptIndex = 0;
				size_t ScriptIndex = 0;

				while((ScriptIndex < ScriptCount) &&
							(CodepointScriptIndex < CodepointScriptCount))
				{
					uint8_t CodepointScript = CodepointScripts[CodepointScriptIndex];
					uint8_t Script = ScriptSet[ScriptIndex];

					if(CodepointScript < Script)
					{
						CodepointScriptIndex += 1;
					}
					else if(Script < CodepointScript)
					{
						ScriptIndex += 1;
					}
					else
					{
						ScriptSet[NewScriptCount++] = Script;

						CodepointScriptIndex += 1;
						ScriptIndex += 1;
					}
				}
			}

			if(!NewScriptCount)
			{
				FlushFlags |= QOR_PP_TS__BREAK_FLUSH_FLAG_SCRIPT;

				QOR_PP_TS__FOR(CodepointScriptIndex, 0, CodepointScriptCount)
				{
					ScriptSet[CodepointScriptIndex] = CodepointScripts[CodepointScriptIndex];
				}
				ScriptCount = (uint32_t)CodepointScriptCount;
			}
			else
			{
				ScriptCount = (uint32_t)NewScriptCount;
			}
		}

		// Direction breaking.
		if(EndOfText)
		{
			BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI;
		}

		if(BidirectionalClass != QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_BN) // Formatting characters should be ignored.
		{
			switch(BidirectionalClass)
			{
			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NSM: BidirectionalClass = Bidirectional1; break;

			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L:
				Flags &= ~(QOR_PP_TS_BREAK_STATE_FLAG_SAW_R_AFTER_L | QOR_PP_TS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR);
				break;

			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R:
				Flags |= QOR_PP_TS_BREAK_STATE_FLAG_SAW_R_AFTER_L;
				Flags &= ~QOR_PP_TS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR;
				break;

			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AL:
				// Rule W3 occurs before W7, so we treat AL as R for the purposes of rule W7.
				Flags |= (QOR_PP_TS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR | QOR_PP_TS_BREAK_STATE_FLAG_SAW_R_AFTER_L);
				BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R;
				break;

			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN:
				if(Flags & QOR_PP_TS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR)
				{
					BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN;
					goto CaseAn;
				}
				if((Bidirectional2 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN) &&
					((Bidirectional1 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ES) ||
						(Bidirectional1 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_CS)))
				{
					Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN;
				}

				// We test State->ParagraphDirection here because we do not want
				// digits to coerce to L when the paragrpah direction is unknown.
				// It might be cleaner to explicitly store the last strong direction seen,
				// with DONT_KNOW as an option.
				// @Cleanup
				if(State->ParagraphDirection &&
					!(Flags & QOR_PP_TS_BREAK_STATE_FLAG_SAW_R_AFTER_L))
				{
					BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L;
				}
				break;
			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN:
				CaseAn:;
				if((Bidirectional2 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN) &&
					(Bidirectional1 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_CS))
				{
					Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN;
				}
				break;
			case QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ET:
				if(Bidirectional1 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN)
				{
					BidirectionalClass = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN;
				}
				break;
			}

			// This rule has a lower priority than AN CS AN -> AN AN AN, so we have to wait until slot 1 to apply it.
			if(QOR_PP_TS__IN_SET(Bidirectional1, QOR_PP_TS__SET32((QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ET)
																									(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ES)
																									(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_CS))))
			{
				Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI;
			}

			if(Bidirectional1 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI)
			{
				if(!HardLineBreak &&
					QOR_PP_TS__IN_SET(BidirectionalClass, QOR_PP_TS__SET32((QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI)
																												(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ET)
																												(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ES)
																												(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_CS))))
				{
					// All of these input classes end up resolving to NI later on anyway if they are preceded by NI.
					// We are in a situation where:
					// - We have an NI in slot 1
					// - The direction in slot 0 will eventually resolve to NI due to the NI in slot 1
					// - Storing multiple NIs in our shift buffer is redundant, because no rule necessitates multiple NIs
					// - NIs don't interact with anything, except that they resolve when surrounded by strong characters
					// - NIs are resolved in groups. As per the Unicode specification:
					//     N1. A sequence of NIs takes the direction of the surrounding strong text if the text on both
					//         sides has the same direction.
					// This means we can merge the current bidirectional class with the preceding NI, bump the offset,
					// and it just works.
					goto SkipDirectionBreak;
				}
				else if(((Bidirectional2 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R) ||
								(BidirectionalClass == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R)) &&
								QOR_PP_TS__IN_SET(Bidirectional2, QOR_PP_TS__SET32((QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R)
																												(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN)
																												(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN))) &&
								QOR_PP_TS__IN_SET(BidirectionalClass, QOR_PP_TS__SET32((QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R)
																														(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN)
																														(QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN))))
				{
					// From the Unicode Bidirectional Algorithm:
					//   European and Arabic numbers act as if they were R in terms of their influence on NIs.
					//
					// Note that the way we resolve digits is different from the way the Unicode standard specifies it.
					// This is because the standard assumes the paragraph direction is always known, whereas in our case it isn't.
					// We want neutral surrounded by uncoerced digits to resolve to the paragraph direction, which may be DONT_KNOW.
					Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R;
				}
				else if((Bidirectional2 == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L) &&
								(BidirectionalClass == QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L))
				{
					Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L;
				}
				else
				{
					if     (State->ParagraphDirection == QOR_PP_TS_DIRECTION_LTR) Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L;
					else if(State->ParagraphDirection == QOR_PP_TS_DIRECTION_RTL) Bidirectional1 = QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R;
					// Otherwise, don't coerce to anything.
				}
			}

			FlushFlags |= QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_2 |
										QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_1;
			if(EndOfText)
			{
				FlushFlags |= QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_1;
			}
		}
		else
		{
			SkipDirectionBreak:;
			State->Bidirectional1PositionOffset -= (int16_t)PositionIncrement;
		}

		{ // Grapheme breaking.
			if(EndOfText && !StartOfText)
			{
				QOR_PP_TS_BREAK(QOR_PP_TS_BREAK_FLAG_GRAPHEME, 1);
				State->GraphemeBreakState = QOR_PP_TS_GRAPHEME_BREAK_STATE_START;
			}
			else
			{
				uint8_t GraphemeBreakState = TS_GraphemeBreakTransition[GraphemeBreakClass][State->GraphemeBreakState];
				switch(GraphemeBreakState)
				{
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b01: QOR_PP_TS_BREAK2(QOR_PP_TS_BREAK_FLAG_GRAPHEME, 1, 0); GraphemeBreakState = QOR_PP_TS_GRAPHEME_BREAK_STATE_START; break;
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b0: QOR_PP_TS_BREAK(QOR_PP_TS_BREAK_FLAG_GRAPHEME, 0); GraphemeBreakState = QOR_PP_TS_GRAPHEME_BREAK_STATE_START; break;

				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toCR:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toL:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toLVxV:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toLVTxT:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toIndicLinker:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toExtendedPictographic:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_PADDING0: // Padding values are just here to help the compiler.
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_PADDING1:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toRI:
				case QOR_PP_TS_GRAPHEME_BREAK_STATE_b1toSKIP:
					QOR_PP_TS_BREAK(QOR_PP_TS_BREAK_FLAG_GRAPHEME, 1);
					GraphemeBreakState -= QOR_PP_TS_GRAPHEME_BREAK_STATE_b1;
				}

				State->GraphemeBreakState = GraphemeBreakState;
			}
		}

		// Word breaks.
		// We buffer 3 characters for word breaks.
		// Each character gets 3 bits (padded to 4) representing 3 levels of priority.
		#define QOR_PP_TS_WORD_BREAK_BITS(Priority, Position) (((1u << ((Priority) + 1)) - 1) << ((Position) * 4))
		#define QOR_PP_TS_C2(A, B) case (QOR_PP_TS_WORD_BREAK_CLASS_##A << 8) | (QOR_PP_TS_WORD_BREAK_CLASS_##B)
		#define QOR_PP_TS_C3(A, B, C) case (QOR_PP_TS_WORD_BREAK_CLASS_##A << 16) | (QOR_PP_TS_WORD_BREAK_CLASS_##B << 8) | (QOR_PP_TS_WORD_BREAK_CLASS_##C)

		// Ignore [EX FO ZWJ] after ^[_sot_ CR LF NL].
		// @Cleanup: This is the only time we explicitly use EX and FO. They can be merged.
		if(QOR_PP_TS__IN_SET(WordBreakClass, QOR_PP_TS__SET32((QOR_PP_TS_WORD_BREAK_CLASS_EX)(QOR_PP_TS_WORD_BREAK_CLASS_FO)(QOR_PP_TS_WORD_BREAK_CLASS_ZWJ))) &&
			!QOR_PP_TS__IN_SET(LastWordBreakClass, QOR_PP_TS__SET32((QOR_PP_TS_WORD_BREAK_CLASS_SOT)(QOR_PP_TS_WORD_BREAK_CLASS_CR)(QOR_PP_TS_WORD_BREAK_CLASS_LF)(QOR_PP_TS_WORD_BREAK_CLASS_NL))))
		{
			// The buffered position lags behind the current codepoint, so we have to step it
			// by the increment of the codepoint it lags by, not by PositionIncrement.
			// Increments do not have to be uniform, so these can differ.
			WordBreak2PositionOffset += PositionOffset2;
			State->WordBreak2PositionOffset = WordBreak2PositionOffset;
		}
		else
		{
			uint32_t WordBreaks = State->WordBreaks << 4;
			uint32_t WordUnbreaks = State->WordUnbreaks << 4;
			WordBreakHistory = (WordBreakHistory << 8) | WordBreakClass;

			WordBreaks |= QOR_PP_TS_WORD_BREAK_BITS(0, 1) | QOR_PP_TS_WORD_BREAK_BITS(0, 0);
			if(StartOfText)
			{
				WordBreaks |= QOR_PP_TS_WORD_BREAK_BITS(2, 1);
			}

			if(QOR_PP_TS__IN_SET(WordBreakClass, QOR_PP_TS__SET32((QOR_PP_TS_WORD_BREAK_CLASS_CR)(QOR_PP_TS_WORD_BREAK_CLASS_LF)(QOR_PP_TS_WORD_BREAK_CLASS_NL))))
			{
				WordBreaks |= QOR_PP_TS_WORD_BREAK_BITS(1, 1) | QOR_PP_TS_WORD_BREAK_BITS(1, 0);
			}
			else if(QOR_PP_TS__IN_SET(WordBreakClass, QOR_PP_TS__SET32((QOR_PP_TS_WORD_BREAK_CLASS_Oep)(QOR_PP_TS_WORD_BREAK_CLASS_ALep))))
			{
				// ZWJ x {Extended_Pictographic}
				if(LastWordBreakClassIncludingIgnored == QOR_PP_TS_WORD_BREAK_CLASS_ZWJ)
				{
					WordUnbreaks |= QOR_PP_TS_WORD_BREAK_BITS(0, 1);
				}
			}

			switch(WordBreakHistory & 0xFFFF)
			{
				QOR_PP_TS_C2(CR, LF): WordUnbreaks |= QOR_PP_TS_WORD_BREAK_BITS(1, 1); break;

				QOR_PP_TS_C2(WSS, WSS):
					// WSS x WSS is a special rule, because it is supposed to happen _before_ ignores.
					if(WordBreak2PositionOffset >= 0) WordUnbreaks |= QOR_PP_TS_WORD_BREAK_BITS(0, 1);
					break;

				// (RI RI)* RI x RI
				QOR_PP_TS_C2(RI, RI):
					WordBreakHistory = 0;
					[[fallthrough]];
				QOR_PP_TS_C2(HL, SQ):
				QOR_PP_TS_C2(ALnep, ALnep): QOR_PP_TS_C2(ALnep, ALep): QOR_PP_TS_C2(ALnep, HL): QOR_PP_TS_C2(ALnep, NM): QOR_PP_TS_C2(ALnep, ENL):
				QOR_PP_TS_C2(ALep, ALnep): QOR_PP_TS_C2(ALep, ALep): QOR_PP_TS_C2(ALep, HL): QOR_PP_TS_C2(ALep, NM): QOR_PP_TS_C2(ALep, ENL):
				QOR_PP_TS_C2(HL, ALnep): QOR_PP_TS_C2(HL, ALep): QOR_PP_TS_C2(HL, HL): QOR_PP_TS_C2(HL, NM): QOR_PP_TS_C2(HL, ENL):
				QOR_PP_TS_C2(NM, ALnep): QOR_PP_TS_C2(NM, ALep): QOR_PP_TS_C2(NM, HL): QOR_PP_TS_C2(NM, NM): QOR_PP_TS_C2(NM, ENL):
				QOR_PP_TS_C2(KA, KA): QOR_PP_TS_C2(KA, ENL):
				QOR_PP_TS_C2(ENL, ALnep): QOR_PP_TS_C2(ENL, ALep): QOR_PP_TS_C2(ENL, HL): QOR_PP_TS_C2(ENL, NM): QOR_PP_TS_C2(ENL, KA): QOR_PP_TS_C2(ENL, ENL):
					WordUnbreaks |= QOR_PP_TS_WORD_BREAK_BITS(0, 1); break;
			}

			switch(WordBreakHistory & 0xFFFFFF)
			{
				QOR_PP_TS_C3(ALnep, ML, ALnep): QOR_PP_TS_C3(ALnep, ML, ALep): QOR_PP_TS_C3(ALnep, ML, HL):
				QOR_PP_TS_C3(ALnep, MNL, ALnep): QOR_PP_TS_C3(ALnep, MNL, ALep): QOR_PP_TS_C3(ALnep, MNL, HL):
				QOR_PP_TS_C3(ALnep, SQ, ALnep): QOR_PP_TS_C3(ALnep, SQ, ALep): QOR_PP_TS_C3(ALnep, SQ, HL):
				QOR_PP_TS_C3(ALep, ML, ALnep): QOR_PP_TS_C3(ALep, ML, ALep): QOR_PP_TS_C3(ALep, ML, HL):
				QOR_PP_TS_C3(ALep, MNL, ALnep): QOR_PP_TS_C3(ALep, MNL, ALep): QOR_PP_TS_C3(ALep, MNL, HL):
				QOR_PP_TS_C3(ALep, SQ, ALnep): QOR_PP_TS_C3(ALep, SQ, ALep): QOR_PP_TS_C3(ALep, SQ, HL):
				QOR_PP_TS_C3(HL, ML, ALnep): QOR_PP_TS_C3(HL, ML, ALep): QOR_PP_TS_C3(HL, ML, HL):
				QOR_PP_TS_C3(HL, MNL, ALnep): QOR_PP_TS_C3(HL, MNL, ALep): QOR_PP_TS_C3(HL, MNL, HL):
				QOR_PP_TS_C3(HL, SQ, ALnep): QOR_PP_TS_C3(HL, SQ, ALep): QOR_PP_TS_C3(HL, SQ, HL):
				QOR_PP_TS_C3(HL, DQ, HL):
				QOR_PP_TS_C3(NM, MN, NM): QOR_PP_TS_C3(NM, MNL, NM): QOR_PP_TS_C3(NM, SQ, NM):
					WordUnbreaks |= QOR_PP_TS_WORD_BREAK_BITS(0, 1) | QOR_PP_TS_WORD_BREAK_BITS(0, 2); break;
			}

			uint32_t EffectiveWordBreaks = WordBreaks & ~WordUnbreaks;
			if(EffectiveWordBreaks & QOR_PP_TS_WORD_BREAK_BITS(2, 2))
			{
				TSDoBreak(State, PositionOffset2 + WordBreak2PositionOffset, QOR_PP_TS_BREAK_FLAG_WORD, 0, 0, 0);
			}
			if(EndOfText)
			{
				// Always break at the end of the text.
				QOR_PP_TS_BREAK(QOR_PP_TS_BREAK_FLAG_WORD, 1);
				// Do not break after the end of the text.
			}

			State->WordBreaks = (uint16_t)WordBreaks;
			State->WordUnbreaks = (uint16_t)WordUnbreaks;
			State->LastWordBreakClass = WordBreakClass;
			State->WordBreak2PositionOffset = 0;
			State->WordBreakHistory = WordBreakHistory;
		}
		State->LastWordBreakClassIncludingIgnored = WordBreakClass;
		#undef QOR_PP_TS_WORD_BREAK_BITS
		#undef QOR_PP_TS_C2
		#undef QOR_PP_TS_C3

		// We flush scripts late because hard line breaks also want to flush scripts.
		//
		// If we have no active script at all, then either we are at the very beginning of the text,
		// or we have only seen common/inherited scripts so far.
		// Either way, we want everything before us to coerce to our type, so don't actually break,
		// and do not update the script break position.
		if(FlushFlags & QOR_PP_TS__BREAK_FLUSH_FLAG_SCRIPT)
		{
			if(ScriptCountAtBeginningOfUpdate)
			{
				TSDoBreak(State, ScriptPositionOffset, QOR_PP_TS_BREAK_FLAG_SCRIPT, 0, 0, BreakScript);
				ScriptPositionOffset = 0;
			}

			if(HardLineBreak)
			{
				// Put the next script break after the newline.
				ScriptPositionOffset = (int16_t)PositionIncrement;
			}
		}

		if(FlushFlags & QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_1)
		{
			TSFlushDirection(State, &LastDirection, Bidirectional1, Bidirectional1PositionOffset);
		}

		if(FlushFlags & QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH)
		{
			// Reset direction state for the new paragraph.
			Bidirectional1 = 0;

			// Clear direction history.
			// This is necessary to uphold the invariant that the first direction break is always
			// on the first character of a paragraph.
			LastDirection = 0;

			// CAUTION: This needs to be updated _after_ calling TSFlushDirection!
			// Alternatively, we could load ParagraphStartPosition into a variable at the start of this function.
			State->ParagraphStartPosition = State->CurrentPosition + 1;

			TSBreakStateStartParagraph(State);

			if(State->UserParagraphDirection == QOR_PP_TS_DIRECTION_DONT_KNOW)
			{
				TSDoBreak(State, 1, QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION, 0, QOR_PP_TS_DIRECTION_DONT_KNOW, 0);
			}
		}

		ScriptPositionOffset -= (int16_t)PositionIncrement;

		// This is where we flush the normal breaks that don't need any special position adjustment.
		TSDoBreak(State, PositionOffset3, (FlagState >> 24) & 0xFF, 0, 0, 0);
		if(EndOfText)
		{
			TSDoBreak(State, PositionOffset2, (FlagState >> 16) & 0xFF, 0, 0, 0);
			TSDoBreak(State, 0, (FlagState >> 8) & 0xFF, 0, 0, 0);
			TSDoBreak(State, (int)PositionIncrement, FlagState & 0xFF, 0, 0, 0);
		}

		State->FlagState = FlagState;
		Flags |= QOR_PP_TS_BREAK_STATE_FLAG_STARTED;
		if(EndOfText) Flags |= QOR_PP_TS_BREAK_STATE_FLAG_END;
		State->Flags = Flags;
		State->PositionOffset2 = (int16_t)-(int)PositionIncrement;
		State->PositionOffset3 = (int16_t)(PositionOffset2 - (int)PositionIncrement);
		State->CurrentPosition += PositionIncrement;

		if(FlushFlags & QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_2)
		{
			// Only update the buffer if we've actually flushed something.
			State->BidirectionalClass2 = Bidirectional1;
			State->BidirectionalClass1 = BidirectionalClass;
			State->Bidirectional1PositionOffset = (int16_t)-(int)PositionIncrement;
		}
		State->LastDirection = (uint8_t)LastDirection;

		State->ScriptPositionOffset = ScriptPositionOffset;
		State->ScriptCount = ScriptCount;
	#undef QOR_PP_TS_BREAK
	#undef QOR_PP_TS_BREAK2
	}

	void TS_BreakEnd(TS_break_state *State)
	{
		// We pass 3, aka. ASCII end-of-text, at the end of text.
		TSBreakAddCodepoint(State, 3, 0, 1);
	}

	void TS_BreakAddCodepoint(TS_break_state *State, int Codepoint, int PositionIncrement, int EndOfText)
	{
		TSBreakAddCodepoint(State, Codepoint, (uint32_t)PositionIncrement, 0);

		if(EndOfText)
		{
			TS_BreakEnd(State);
		}
	}

	int TS_Break(TS_break_state *State, TS_break *Break)
	{
		int Result = 0;

		if(State->BreakCount)
		{
			TS_break *ToFlush = &State->Breaks[--State->BreakCount];

			*Break = *ToFlush;
			Result = 1;
		}

		return Result;
	}

}}//qor::textsegment
