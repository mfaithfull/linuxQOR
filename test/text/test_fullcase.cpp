// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include <string_view>
#include <vector>
#include "src/qor/tdd/tdd.h"
#include "src/qor/essentials/text/unicode/fullcase.h"

using namespace qor;
using namespace qor::test;
using namespace qor::unicode;

qor_pp_test_case(canMapAnEmptySequence)
{
    // fullcase.md: empty input yields an empty result (totality).
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view());
    qor_pp_assert_that(out.empty()).isTrue();
    FullCaseMapping(out, in, case_direction_t::UPPER, std::string_view("tr"));
    qor_pp_assert_that(out.empty()).isTrue();
    FullCaseMapping(out, in, case_direction_t::TITLE, std::string_view());
    qor_pp_assert_that(out.empty()).isTrue();
}

qor_pp_test_case(canAppendCandidateSequence)
{
    // SpecialCasing.txt:77 U+00DF titlecases to S+s; the mapped sequence appends
    // to the pre-filled out (fullcase.md append contract).
    std::vector<codepoint_t> out;
    out.push_back(0x0041u);
    std::vector<codepoint_t> in;
    in.push_back(0x00DFu);
    FullCaseMapping(out, in, case_direction_t::TITLE, std::string_view());
    qor_pp_assert_that(out.size()).isEqualTo(3u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0041u);
    qor_pp_assert_that(out[1]).isEqualTo(0x0053u);
    qor_pp_assert_that(out[2]).isEqualTo(0x0073u);
}

qor_pp_test_case(canFallBackToSimpleCase)
{
    // U+0041 has no SpecialCasing row: it takes its simple lowercase mapping
    // (UnicodeData.txt:66). U+0020 has none either and maps to itself (UnicodeData.txt:33).
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0041u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view());
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0061u);

    out.clear();
    in.clear();
    in.push_back(0x0020u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view());
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0020u);
}

qor_pp_test_case(canLetMostSpecificRowWinTies)
{
    // SpecialCasing.txt:81 unconditional i + dot above; :270 tr and :271 az rows
    // lowercase to plain i. The conditioned row (1 condition) overrides it.
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0130u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view());
    qor_pp_assert_that(out.size()).isEqualTo(2u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
    qor_pp_assert_that(out[1]).isEqualTo(0x0307u);

    out.clear();
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("tr"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);

    out.clear();
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("az"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
}

qor_pp_test_case(canRejectUnknownContext)
{
    // U+0049 in tr with a dot above following: Not_Before_Dot fails, the row
    // (SpecialCasing.txt:281) is rejected and I takes its simple mapping i (UnicodeData.txt:74).
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0049u);
    in.push_back(0x0307u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("tr"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
}

qor_pp_test_case(canBoundContextScansAtEdges)
{
    // Lone sigma: the Final_Sigma backward scan stays in bounds and fails, so the
    // row (SpecialCasing.txt:224) is rejected; sigma takes its simple mapping (:923).
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x03A3u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view());
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x03C3u);

    // Capital I at sequence end in lt: the More_Above forward scan stays in bounds
    // and fails, so no row applies and I takes its simple mapping (UnicodeData.txt:74).
    out.clear();
    in.clear();
    in.push_back(0x0049u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("lt"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
}

qor_pp_test_case(canTreatUnderscoreLocaleSeparatorEquivalently)
{
    // PrimaryLanguageSubtag treats '-' and '_' equivalently: tr-Latn and tr_Latn
    // match the tr row (SpecialCasing.txt:270) exactly like tr.
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0130u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("tr-Latn"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);

    out.clear();
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("tr_Latn"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);

    // Contrast: a different primary subtag leaves the unconditional row (:81).
    out.clear();
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("en"));
    qor_pp_assert_that(out.size()).isEqualTo(2u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
    qor_pp_assert_that(out[1]).isEqualTo(0x0307u);
}

qor_pp_test_case(canMatchConditionsCaseInsensitively)
{
    // TagEquals: case distinctions in the condition list are not significant
    // (SpecialCasing.txt:44); TR and tR match the tr row (:270) like tr.
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0130u);
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("TR"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);

    out.clear();
    FullCaseMapping(out, in, case_direction_t::LOWER, std::string_view("tR"));
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
}

qor_pp_test_case(canCaseFoldCommonMapping)
{
    // CaseFolding.txt:63 U+0041 -> U+0061 (common fold, mode-independent)
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0041u);
    CaseFoldMapping(out, in, case_fold_mode_t::SIMPLE);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0061u);

    out.clear();
    CaseFoldMapping(out, in, case_fold_mode_t::FULL);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0061u);
}

qor_pp_test_case(canCaseFoldFullMapping)
{
    // CaseFolding.txt:121 U+00DF -> U+0073 U+0073 (full fold grows the string)
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x00DFu);
    CaseFoldMapping(out, in, case_fold_mode_t::FULL);
    qor_pp_assert_that(out.size()).isEqualTo(2u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0073u);
    qor_pp_assert_that(out[1]).isEqualTo(0x0073u);

    // U+00DF is identity in SIMPLE (no C/S row)
    out.clear();
    CaseFoldMapping(out, in, case_fold_mode_t::SIMPLE);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x00DFu);
}

qor_pp_test_case(canCaseFoldTurkicMapping)
{
    // CaseFolding.txt:71-72 U+0049 -> U+0069 by default, -> U+0131 in TURKIC
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0049u);
    CaseFoldMapping(out, in, case_fold_mode_t::SIMPLE);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);

    out.clear();
    CaseFoldMapping(out, in, case_fold_mode_t::TURKIC_SIMPLE);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0131u);
}

qor_pp_test_case(canCaseFoldTurkicBeatsFull)
{
    // CaseFolding.txt:146-147 U+0130 -> U+0069 U+0307 in FULL, -> U+0069 in TURKIC_FULL
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0130u);
    CaseFoldMapping(out, in, case_fold_mode_t::FULL);
    qor_pp_assert_that(out.size()).isEqualTo(2u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
    qor_pp_assert_that(out[1]).isEqualTo(0x0307u);

    out.clear();
    CaseFoldMapping(out, in, case_fold_mode_t::TURKIC_FULL);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0069u);
}

qor_pp_test_case(canCaseFoldIdentityAndEmpty)
{
    // U+0020 (space) is unlisted: identity
    std::vector<codepoint_t> out;
    std::vector<codepoint_t> in;
    in.push_back(0x0020u);
    CaseFoldMapping(out, in, case_fold_mode_t::SIMPLE);
    qor_pp_assert_that(out.size()).isEqualTo(1u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0020u);

    // Empty input yields empty output
    out.clear();
    std::vector<codepoint_t> empty;
    CaseFoldMapping(out, empty, case_fold_mode_t::FULL);
    qor_pp_assert_that(out.empty()).isTrue();

    // Append contract: pre-filled out
    out.clear();
    out.push_back(0x0058u);
    std::vector<codepoint_t> in2;
    in2.push_back(0x0061u);
    CaseFoldMapping(out, in2, case_fold_mode_t::SIMPLE);
    qor_pp_assert_that(out.size()).isEqualTo(2u);
    qor_pp_assert_that(out[0]).isEqualTo(0x0058u);
    qor_pp_assert_that(out[1]).isEqualTo(0x0061u);
}