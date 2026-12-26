// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/qor_extracodecs.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "codepages.h"
#include "../codec/codepageregentry.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Extra Codecs Module", qor_pp_module_ver_string );

	static qor::IBM437CodePage sIBM437CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM437 > regIBM437CodePage(&sIBM437CodePage);

	static qor::IBM850CodePage sIBM850CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM850 > regIBM850CodePage(&sIBM850CodePage);

	static qor::IBM852CodePage sIBM852CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM852 > regIBM852CodePage(&sIBM852CodePage);

	static qor::IBM855CodePage sIBM855CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM855 > regIBM855CodePage(&sIBM855CodePage);

	static qor::IBM862CodePage sIBM862CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM862 > regIBM862CodePage(&sIBM862CodePage);

	static qor::IBM866CodePage sIBM866CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM866 > regIBM866CodePage(&sIBM866CodePage);

	static qor::IBM857CodePage sIBM857CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM857 > regIBM857CodePage(&sIBM857CodePage);

	static qor::PC8TurkishCodePage sPC8TurkishCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::PC8Turkish > regPC8TurkishCodePage(&sPC8TurkishCodePage);

	static qor::IBM860CodePage sIBM860CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM860 > regIBM860CodePage(&sIBM860CodePage);

	static qor::IBM861CodePage sIBM861CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM861 > regIBM861CodePage(&sIBM861CodePage);

	static qor::IBM863CodePage sIBM863CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM863 > regIBM863CodePage(&sIBM863CodePage);

	static qor::IBM864CodePage sIBM864CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM864 > regIBM864CodePage(&sIBM864CodePage);

	static qor::IBM865CodePage sIBM865CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM865 > regIBM865CodePage(&sIBM865CodePage);

	static qor::PC8DanishNorwegianCodePage sPC8DanishNorwegianCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::PC8DanishNorwegian > regPC8DanishNorwegianCodePage(&sPC8DanishNorwegianCodePage);

	static qor::IBM869CodePage sIBM869CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM869 > regIBM869CodePage(&sIBM869CodePage);

	static qor::IBM775CodePage sIBM775CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM775 > regIBM775CodePage(&sIBM775CodePage);

	static qor::IBM037CodePage sIBM037CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM037 > regIBM037CodePage(&sIBM037CodePage);

	static qor::IBM424CodePage sIBM424CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM424 > regIBM424CodePage(&sIBM424CodePage);

	static qor::IBM500CodePage sIBM500CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM500 > regIBM500CodePage(&sIBM500CodePage);

	static qor::IBM1026CodePage sIBM1026CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM1026 > regIBM1026CodePage(&sIBM1026CodePage);

	static qor::AdobeStandardEncodingCodePage sAdobeStandardEncodingCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::AdobeStandardEncoding > regAdobeStandardEncodingCodePage(&sAdobeStandardEncodingCodePage);

	static qor::AdobeSymbolEncodingCodePage sAdobeSymbolEncodingCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::AdobeSymbolEncoding > regAdobeSymbolEncodingCodePage(&sAdobeSymbolEncodingCodePage);

	static qor::IBM038CodePage sIBM038CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM038 > regIBM038CodePage(&sIBM038CodePage);

	static qor::IBM273CodePage sIBM273CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM273 > regIBM273CodePage(&sIBM273CodePage);

	static qor::IBM274CodePage sIBM274CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM274 > regIBM274CodePage(&sIBM274CodePage);

	static qor::IBM275CodePage sIBM275CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM275 > regIBM275CodePage(&sIBM275CodePage);

	static qor::IBM277CodePage sIBM277CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM277 > regIBM277CodePage(&sIBM277CodePage);

	static qor::IBM278CodePage sIBM278CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM278 > regIBM278CodePage(&sIBM278CodePage);

	static qor::IBM280CodePage sIBM280CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM280 > regIBM280CodePage(&sIBM280CodePage);

	static qor::IBM281CodePage sIBM281CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM281 > regIBM281CodePage(&sIBM281CodePage);

	static qor::IBM284CodePage sIBM284CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM284 > regIBM284CodePage(&sIBM284CodePage);

	static qor::IBM285CodePage sIBM285CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM285 > regIBM285CodePage(&sIBM285CodePage);

	static qor::IBM290CodePage sIBM290CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM290 > regIBM290CodePage(&sIBM290CodePage);

	static qor::IBM297CodePage sIBM297CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM297 > regIBM297CodePage(&sIBM297CodePage);

	static qor::IBM420CodePage sIBM420CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM420 > regIBM420CodePage(&sIBM420CodePage);

	static qor::IBM423CodePage sIBM423CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM423 > regIBM423CodePage(&sIBM423CodePage);

	static qor::IBM851CodePage sIBM851CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM851 > regIBM851CodePage(&sIBM851CodePage);

	static qor::IBM868CodePage sIBM868CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM868 > regIBM868CodePage(&sIBM868CodePage);

	static qor::IBM870CodePage sIBM870CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM870 > regIBM870CodePage(&sIBM870CodePage);

	static qor::IBM871CodePage sIBM871CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM871 > regIBM871CodePage(&sIBM871CodePage);

	static qor::IBM880CodePage sIBM880CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM880 > regIBM880CodePage(&sIBM880CodePage);

	static qor::IBM891CodePage sIBM891CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM891 > regIBM891CodePage(&sIBM891CodePage);

	static qor::IBM903CodePage sIBM903CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM903 > regIBM903CodePage(&sIBM903CodePage);

	static qor::IBM904CodePage sIBM904CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM904 > regIBM904CodePage(&sIBM904CodePage);

	static qor::IBM905CodePage sIBM905CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM905 > regIBM905CodePage(&sIBM905CodePage);

	static qor::IBM918CodePage sIBM918CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM918 > regIBM918CodePage(&sIBM918CodePage);

	static qor::EBCDICATDECodePage sEBCDICATDECodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICATDE > regEBCDICATDECodePage(&sEBCDICATDECodePage);

	static qor::EBCDICATDEACodePage sEBCDICATDEACodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICATDEA > regEBCDICATDEACodePage(&sEBCDICATDEACodePage);

	static qor::EBCDICCAFRCodePage sEBCDICCAFRCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICCAFR > regEBCDICCAFRCodePage(&sEBCDICCAFRCodePage);

	static qor::EBCDICDKNOCodePage sEBCDICDKNOCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICDKNO > regEBCDICDKNOCodePage(&sEBCDICDKNOCodePage);

	static qor::EBCDICDKNOACodePage sEBCDICDKNOACodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICDKNOA > regEBCDICDKNOACodePage(&sEBCDICDKNOACodePage);

	static qor::EBCDICFISECodePage sEBCDICFISECodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICFISE > regEBCDICFISECodePage(&sEBCDICFISECodePage);

	static qor::EBCDICFISEACodePage sEBCDICFISEACodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICFISEA > regEBCDICFISEACodePage(&sEBCDICFISEACodePage);

	static qor::EBCDICFRCodePage sEBCDICFRCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICFR > regEBCDICFRCodePage(&sEBCDICFRCodePage);

	static qor::EBCDICITCodePage sEBCDICITCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICIT > regEBCDICITCodePage(&sEBCDICITCodePage);

	static qor::EBCDICPTCodePage sEBCDICPTCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICPT > regEBCDICPTCodePage(&sEBCDICPTCodePage);

	static qor::EBCDICESCodePage sEBCDICESCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICES > regEBCDICESCodePage(&sEBCDICESCodePage);

	static qor::EBCDICESACodePage sEBCDICESACodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICESA > regEBCDICESACodePage(&sEBCDICESACodePage);

	static qor::EBCDICESSCodePage sEBCDICESSCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICESS > regEBCDICESSCodePage(&sEBCDICESSCodePage);

	static qor::EBCDICUKCodePage sEBCDICUKCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICUK > regEBCDICUKCodePage(&sEBCDICUKCodePage);

	static qor::EBCDICUSCodePage sEBCDICUSCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::EBCDICUS > regEBCDICUSCodePage(&sEBCDICUSCodePage);

	static qor::IBM00924CodePage sIBM00924CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM00924 > regIBM00924CodePage(&sIBM00924CodePage);

	static qor::IBM01140CodePage sIBM01140CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01140 > regIBM01140CodePage(&sIBM01140CodePage);

	static qor::IBM01141CodePage sIBM01141CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01141 > regIBM01141CodePage(&sIBM01141CodePage);

	static qor::IBM01142CodePage sIBM01142CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01142 > regIBM01142CodePage(&sIBM01142CodePage);

	static qor::IBM01143CodePage sIBM01143CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01143 > regIBM01143CodePage(&sIBM01143CodePage);

	static qor::IBM01144CodePage sIBM01144CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01144 > regIBM01144CodePage(&sIBM01144CodePage);

	static qor::IBM01145CodePage sIBM01145CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01145 > regIBM01145CodePage(&sIBM01145CodePage);

	static qor::IBM01146CodePage sIBM01146CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01146 > regIBM01146CodePage(&sIBM01146CodePage);

	static qor::IBM01147CodePage sIBM01147CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01147 > regIBM01147CodePage(&sIBM01147CodePage);

	static qor::IBM01148CodePage sIBM01148CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01148 > regIBM01148CodePage(&sIBM01148CodePage);

	static qor::IBM01149CodePage sIBM01149CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM01149 > regIBM01149CodePage(&sIBM01149CodePage);

	static qor::IBM1047CodePage sIBM1047CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM1047 > regIBM1047CodePage(&sIBM1047CodePage);

	static qor::IBM00858CodePage sIBM00858CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::IBM00858 > regIBM00858CodePage(&sIBM00858CodePage);

	static qor::HPRoman8CodePage sHPRoman8CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::HPRoman8 > regHPRoman8CodePage(&sHPRoman8CodePage);

	static qor::ISOTextCommCodePage sISOTextCommCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISOTextComm > regISOTextCommCodePage(&sISOTextCommCodePage);

	static qor::ISO4UnitedKingdomCodePage sISO4UnitedKingdomCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO4UnitedKingdom > regISO4UnitedKingdomCodePage(&sISO4UnitedKingdomCodePage);

	static qor::ISO11SwedishForNamesCodePage sISO11SwedishForNamesCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO11SwedishForNames > regISO11SwedishForNamesCodePage(&sISO11SwedishForNamesCodePage);

	static qor::ISO15ItalianCodePage sISO15ItalianCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO15Italian > regISO15ItalianCodePage(&sISO15ItalianCodePage);

	static qor::ISO17SpanishCodePage sISO17SpanishCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO17Spanish > regISO17SpanishCodePage(&sISO17SpanishCodePage);

	static qor::ISO21GermanCodePage sISO21GermanCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO21German > regISO21GermanCodePage(&sISO21GermanCodePage);

	static qor::ISO60Norwegian1CodePage sISO60Norwegian1CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO60Norwegian1 > regISO60Norwegian1CodePage(&sISO60Norwegian1CodePage);

	static qor::ISO69FrenchCodePage sISO69FrenchCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO69French > regISO69FrenchCodePage(&sISO69FrenchCodePage);

	static qor::ISO646basic1983CodePage sISO646basic1983CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO646basic1983 > regISO646basic1983CodePage(&sISO646basic1983CodePage);

	static qor::ISO2IntlRefVersionCodePage sISO2IntlRefVersionCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO2IntlRefVersion > regISO2IntlRefVersionCodePage(&sISO2IntlRefVersionCodePage);

	static qor::NATSSEFICodePage sNATSSEFICodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::NATSSEFI > regNATSSEFICodePage(&sNATSSEFICodePage);

	static qor::NATSDANOCodePage sNATSDANOCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::NATSDANO > regNATSDANOCodePage(&sNATSDANOCodePage);

	static qor::ISO10SwedishCodePage sISO10SwedishCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO10Swedish > regISO10SwedishCodePage(&sISO10SwedishCodePage);

	static qor::ISO14JISC6220roCodePage sISO14JISC6220roCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO14JISC6220ro > regISO14JISC6220roCodePage(&sISO14JISC6220roCodePage);

	static qor::ISO16PortugueseCodePage sISO16PortugueseCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO16Portuguese > regISO16PortugueseCodePage(&sISO16PortugueseCodePage);

	static qor::ISO18Greek7OldCodePage sISO18Greek7OldCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO18Greek7Old > regISO18Greek7OldCodePage(&sISO18Greek7OldCodePage);

	static qor::ISO19LatinGreekCodePage sISO19LatinGreekCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO19LatinGreek > regISO19LatinGreekCodePage(&sISO19LatinGreekCodePage);

	static qor::ISO25FrenchCodePage sISO25FrenchCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO25French > regISO25FrenchCodePage(&sISO25FrenchCodePage);

	static qor::ISO27LatinGreek1CodePage sISO27LatinGreek1CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO27LatinGreek1 > regISO27LatinGreek1CodePage(&sISO27LatinGreek1CodePage);

	static qor::ISO5427CyrillicCodePage sISO5427CyrillicCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO5427Cyrillic > regISO5427CyrillicCodePage(&sISO5427CyrillicCodePage);

	static qor::ISO49INISCodePage sISO49INISCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO49INIS > regISO49INISCodePage(&sISO49INISCodePage);

	static qor::ISO50INIS8CodePage sISO50INIS8CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO50INIS8 > regISO50INIS8CodePage(&sISO50INIS8CodePage);

	static qor::ISO51INISCyrillicCodePage sISO51INISCyrillicCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO51INISCyrillic > regISO51INISCyrillicCodePage(&sISO51INISCyrillicCodePage);

	static qor::ISO54271981CodePage sISO54271981CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO54271981 > regISO54271981CodePage(&sISO54271981CodePage);

	static qor::ISO5428GreekCodePage sISO5428GreekCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO5428Greek > regISO5428GreekCodePage(&sISO5428GreekCodePage);

	static qor::ISO57GB1988CodePage sISO57GB1988CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO57GB1988 > regISO57GB1988CodePage(&sISO57GB1988CodePage);

	static qor::ISO61Norwegian2CodePage sISO61Norwegian2CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO61Norwegian2 > regISO61Norwegian2CodePage(&sISO61Norwegian2CodePage);

	static qor::ISO84Portuguese2CodePage sISO84Portuguese2CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO84Portuguese2 > regISO84Portuguese2CodePage(&sISO84Portuguese2CodePage);

	static qor::ISO85Spanish2CodePage sISO85Spanish2CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO85Spanish2 > regISO85Spanish2CodePage(&sISO85Spanish2CodePage);

	static qor::ISO86HungarianCodePage sISO86HungarianCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO86Hungarian > regISO86HungarianCodePage(&sISO86HungarianCodePage);

	static qor::ISO88Greek7CodePage sISO88Greek7CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO88Greek7 > regISO88Greek7CodePage(&sISO88Greek7CodePage);

	static qor::ISO89ASMO449CodePage sISO89ASMO449CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO89ASMO449 > regISO89ASMO449CodePage(&sISO89ASMO449CodePage);

	static qor::ISO90CodePage sISO90CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO90 > regISO90CodePage(&sISO90CodePage);

	static qor::ISO111ECMACyrillicCodePage sISO111ECMACyrillicCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO111ECMACyrillic > regISO111ECMACyrillicCodePage(&sISO111ECMACyrillicCodePage);

	static qor::ISO121Canadian1CodePage sISO121Canadian1CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO121Canadian1 > 	regISO121Canadian1CodePage(&sISO121Canadian1CodePage);

	static qor::ISO122Canadian2CodePage sISO122Canadian2CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO122Canadian2 > 	regISO122Canadian2CodePage(&sISO122Canadian2CodePage);

	static qor::ISO123CSAZ24341985grCodePage sISO123CSAZ24341985grCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO123CSAZ24341985gr > 	regISO123CSAZ24341985grCodePage(&sISO123CSAZ24341985grCodePage);

	static qor::ISO128T101G2CodePage sISO128T101G2CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO128T101G2 > 	regISO128T101G2CodePage(&sISO128T101G2CodePage);

	static qor::ISO139CSN369103CodePage sISO139CSN369103CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO139CSN369103 > 	regISO139CSN369103CodePage(&sISO139CSN369103CodePage);

	static qor::ISO141JUSIB1002CodePage sISO141JUSIB1002CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO141JUSIB1002 > 	regISO141JUSIB1002CodePage(&sISO141JUSIB1002CodePage);

	static qor::ISO143IECP271CodePage sISO143IECP271CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO143IECP271 > 	regISO143IECP271CodePage(&sISO143IECP271CodePage);

	static qor::ISO146SerbianCodePage sISO146SerbianCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO146Serbian > 	regISO146SerbianCodePage(&sISO146SerbianCodePage);

	static qor::ISO147MacedonianCodePage sISO147MacedonianCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO147Macedonian > regISO147MacedonianCodePage(&sISO147MacedonianCodePage);

	static qor::ISO150GreekCCITTCodePage sISO150GreekCCITTCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO150GreekCCITT > regISO150GreekCCITTCodePage(&sISO150GreekCCITTCodePage);

	static qor::ISO151CubaCodePage sISO151CubaCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO151Cuba > regISO151CubaCodePage(&sISO151CubaCodePage);

	static qor::ISO6937AddCodePage sISO6937AddCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO6937Add > regISO6937AddCodePage(&sISO6937AddCodePage);

	static qor::ISO153GOST1976874CodePage sISO153GOST1976874CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO153GOST1976874 > regISO153GOST1976874CodePage(&sISO153GOST1976874CodePage);

	static qor::ISO8859SuppCodePage sISO8859SuppCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO8859Supp > regISO8859SuppCodePage(&sISO8859SuppCodePage);

	static qor::ISO158LapCodePage sISO158LapCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO158Lap > regISO158LapCodePage(&sISO158LapCodePage);

	static qor::ISO646DanishCodePage sISO646DanishCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::ISO646Danish > regISO646DanishCodePage(&sISO646DanishCodePage);

	static qor::USDKCodePage sUSDKCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::USDK > regUSDKCodePage(&sUSDKCodePage);

	static qor::DKUSCodePage sDKUSCodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::DKUS > regDKUSCodePage(&sDKUSCodePage);

	static qor::KSC5636CodePage sKSC5636CodePage;

	static qor::CodePageRegEntry< char8_t, qor::Mib::KSC5636 > regKSC5636CodePage(&sKSC5636CodePage);

	return QORModule;
}
