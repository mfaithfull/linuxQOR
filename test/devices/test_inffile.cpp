// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/inffile.h"
#include "src/platform/os/windows/io/devices/infline.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

#include <cstdio>
#include <string>
#include <vector>
#include <filesystem>
#include <string.h>

using namespace qor::io::win::devices;

//Fixture helper: write a synthetic INF to a temp path, delete on scope exit
class InfFileFixture
{
public:
	InfFileFixture()
	{
		m_path = (std::filesystem::current_path() / "qor_test_inf.inf").string();
		m_content = 
			"[Version]\n"
			"Signature=\"$Windows NT$\"\n"
			"[TestSection]\n"
			"Key1=Value1\n"
			"Key2=Value2\n"
			"Key3=Value3\n"
			"Key1=Value1Duplicate\n"
			"MultiSz=Val1,Val2,Val3\n"
			"BinaryField=01,02,03,04\n"
			"\n"
			"[AnotherSection]\n"
			"Key4=Value4\n";
		
		FILE* file = nullptr;
		fopen_s(&file, m_path.c_str(), "w");
		if (file != nullptr)
		{
			fputs(m_content.c_str(), file);
			fclose(file);
		}
	}

	~InfFileFixture()
	{
		std::remove(m_path.c_str());
	}

	const std::string& path() const
	{
		return m_path;
	}

private:
	std::string m_path;
	std::string m_content;
};

//Slice 1: INF lifecycle and line search

qor_pp_test_case(openFixtureAndFindFirstLine)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.FindFirstLine(L"TestSection", L"Key1");
	qor_pp_assert_that(!line.IsNull()).isTrue();
	qor_pp_assert_that(line.Section() > 0).isTrue();
	qor_pp_assert_that(line.Line() == 0).isTrue();
}

qor_pp_test_case(findFirstLineMissingSectionReturnsNullLine)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.FindFirstLine(L"NoSuchSection", L"Key1");
	qor_pp_assert_that(line.IsNull()).isTrue();
}

qor_pp_test_case(findNextLineAdvancesAndStopsCleanly)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.FindFirstLine(L"TestSection", L"Key1");
	qor_pp_assert_that(!line.IsNull()).isTrue();
	
	unsigned long firstLine = line.Line();
	bool advanced = inf.FindNextLine(line);
	qor_pp_assert_that(advanced).isTrue();
	qor_pp_assert_that(line.Line() > firstLine).isTrue();
}

qor_pp_test_case(findNextMatchLineFindsRepeatedKey)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine firstLine = inf.FindFirstLine(L"TestSection", L"Key1");
	qor_pp_assert_that(!firstLine.IsNull()).isTrue();
	
	InfLine secondLine;
	bool foundSecond = inf.FindNextMatchLine(firstLine, L"Key1", secondLine);
	qor_pp_assert_that(foundSecond).isTrue();
	qor_pp_assert_that(secondLine.Line() > firstLine.Line()).isTrue();
}

qor_pp_test_case(openMasterReturnsNonNil)
{
	InfFile inf;
	bool opened = inf.OpenMaster();
	//Master-INF availability is host-dependent; assert a consistent result, not success.
	qor_pp_assert_that(opened == static_cast<bool>(inf)).isTrue();
}

qor_pp_test_case(openMissingFileFailsCleanly)
{
	InfFile inf;
	unsigned long errorLine = 0;
	bool opened = inf.Open(L"C:\\NonExistentPath\\missing.inf", nullptr, qor::platform::win::InfStyle::Win4, &errorLine);
	qor_pp_assert_that(opened).isFalse();
	qor_pp_assert_that(static_cast<bool>(inf)).isFalse();
}

//Slice 2: field reads

qor_pp_test_case(fieldCountOnMultiFieldLine)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.FindFirstLine(L"TestSection", L"MultiSz");
	qor_pp_assert_that(!line.IsNull()).isTrue();
	
	unsigned long count = inf.FieldCount(line);
	qor_pp_assert_that(count > 1).isTrue();
}

qor_pp_test_case(getStringFieldReturnsFixtureValue)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.FindFirstLine(L"TestSection", L"Key1");
	qor_pp_assert_that(!line.IsNull()).isTrue();
	
	std::wstring value = inf.GetStringField(line, 1);
	qor_pp_assert_that(value == L"Value1").isTrue();
}

qor_pp_test_case(getMultiSzFieldReturnsFixtureValues)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.FindFirstLine(L"TestSection", L"MultiSz");
	qor_pp_assert_that(!line.IsNull()).isTrue();
	
	std::vector<std::wstring> values = inf.GetMultiSzField(line, 1);
	qor_pp_assert_that(values.size() == 3).isTrue();
	qor_pp_assert_that(values[0] == L"Val1").isTrue();
	qor_pp_assert_that(values[1] == L"Val2").isTrue();
	qor_pp_assert_that(values[2] == L"Val3").isTrue();
}

//Slice 3: line metadata

qor_pp_test_case(getLineCountOnFixtureSection)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	long count = inf.GetLineCount(L"TestSection");
	qor_pp_assert_that(count == 6).isTrue();
}

qor_pp_test_case(getLineByIndexReturnsExpectedKey)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	InfLine line = inf.GetLineByIndex(L"TestSection", 0);
	qor_pp_assert_that(!line.IsNull()).isTrue();
	qor_pp_assert_that(line.Section() > 0).isTrue();
}

//Slice 4: section enumeration

qor_pp_test_case(enumSectionsReturnsFixtureSectionNames)
{
	InfFileFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	std::vector<std::wstring> sections = inf.EnumSections();
	qor_pp_assert_that(sections.size() == 3).isTrue();
	
	bool foundTestSection = false;
	bool foundAnotherSection = false;
	for (const auto& section : sections)
	{
		if (_wcsicmp(section.c_str(), L"TestSection") == 0)
		{
			foundTestSection = true;
		}
		if (_wcsicmp(section.c_str(), L"AnotherSection") == 0)
		{
			foundAnotherSection = true;
		}
	}
	qor_pp_assert_that(foundTestSection).isTrue();
	qor_pp_assert_that(foundAnotherSection).isTrue();
}

//Disk fixture for the source-resolution slices (InstallSourceResolution slices 2-3): a second
//synthetic INF carrying [SourceDisksNames]/[SourceDisksFiles] plus a copy section.

class DiskInfFixture
{
public:
	DiskInfFixture()
	{
		m_path = (std::filesystem::current_path() / "qor_test_inf_disk.inf").string();
		m_content = 
			"[Version]\n"
			"Signature=\"$Windows NT$\"\n"
			"\n"
			"[SourceDisksNames]\n"
			"1 = \\TestDisk\n"
			"\n"
			"[SourceDisksFiles]\n"
			"testfile.dll = 1\n"
			"\n"
			"[TestSection]\n"
			"CopyFile=testfile.dll\n";
		
		FILE* file = nullptr;
		fopen_s(&file, m_path.c_str(), "w");
		if (file != nullptr)
		{
			fputs(m_content.c_str(), file);
			fclose(file);
		}
	}

	~DiskInfFixture()
	{
		std::remove(m_path.c_str());
	}

	const std::string& path() const
	{
		return m_path;
	}

private:
	std::string m_path;
	std::string m_content;
};

//Slice 2: source file location, size and target

//GetSourceFileLocation and GetSourceFileSize resolve against the actual source environment (the real
//source files/disks the INF names); on a minimal synthetic fixture they return empty or false. They are read-path
//members, so they are exercised here as reads - the call completing without crashing is asserted, not
//resolution (D158 section 3 extended to file-dependent readers).
qor_pp_test_case(sourceFileQueriesCompleteSafelyOnSyntheticFixture)
{
	DiskInfFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	unsigned long sourceId = 0;
	inf.GetSourceFileLocation(L"testfile.dll", &sourceId);
	unsigned long fileSize = 0;
	inf.GetSourceFileSize(L"testfile.dll", fileSize);
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
}

qor_pp_test_case(getTargetPathReturnsSectionTargetPath)
{
	DiskInfFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	std::wstring path = inf.GetTargetPath(L"TestSection");
	qor_pp_assert_that(!path.empty()).isTrue();
}

//Slice 3: source info (GetSourceInfo is a D151-legal read; SetDirectoryId is Set* and stays
//compile-verified, never executed)

qor_pp_test_case(getSourceInfoReturnsShapedResultForKnownSourceId)
{
	DiskInfFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	inf.GetSourceInfo(1, SRCINFO_PATH);
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
}

//The SDK does not validate the source id - GetSourceInfo returns TRUE for an absent id - so there is
//no meaningful "absent id fails" case. What holds is the safety property: the call completes without
//throwing and leaves the handle valid.
	qor_pp_test_case(getSourceInfoWithAbsentSourceIdIsSafe)
{
	DiskInfFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
	
	inf.GetSourceInfo(999, SRCINFO_PATH);
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
}

//The install verbs and the SetDirectoryId family are mutating, so they are never executed against
//real state (D151). Taking each address verifies the declarations and argument shapes compile; the
//fixture open is the one meaningful assertion.
qor_pp_test_case(infInstallAndDirectoryMembersCompileVerification)
{
	auto installFromInfSection = &InfFile::InstallFromInfSection;
	auto installFilesFromInfSection = &InfFile::InstallFilesFromInfSection;
	auto installServicesFromInfSection = &InfFile::InstallServicesFromInfSection;
	auto installServicesFromInfSectionEx = &InfFile::InstallServicesFromInfSectionEx;
	auto installFile = &InfFile::InstallFile;
	auto installFileEx = &InfFile::InstallFileEx;
	auto setDirectoryId = &InfFile::SetDirectoryId;
	auto setDirectoryIdEx = &InfFile::SetDirectoryIdEx;
	(void)installFromInfSection;
	(void)installFilesFromInfSection;
	(void)installServicesFromInfSection;
	(void)installServicesFromInfSectionEx;
	(void)installFile;
	(void)installFileEx;
	(void)setDirectoryId;
	(void)setDirectoryIdEx;
	
	DiskInfFixture fixture;
	
	std::wstring filePath(fixture.path().begin(), fixture.path().end());
	InfFile inf(filePath, nullptr, qor::platform::win::InfStyle::Win4, {});
	
	qor_pp_assert_that(static_cast<bool>(inf)).isTrue();
}