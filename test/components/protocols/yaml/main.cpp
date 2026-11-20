// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

//YAML parsing example
//YAML equivalent of the JSON test app at test/components/formats/json: runs
//every yaml_*.yaml fixture in test/data through the
//FileConnector -> UnicodeTextFilter -> ParserSink pipeline and reports which
//documents the parser covers and which it does not (the yaml_gap_* fixtures
//deliberately probe grammar the parser has not implemented yet).

#include "src/configuration/configuration.h"
#include <string>
#include <cstddef>
#include <iostream>
#include <iomanip>
#include <vector>

#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/defaultloghandler.h"
#include "src/framework/app/application/builder.h"
#include "src/framework/app/role/role.h"
#include "src/components/qor/logaggregator/logaggregator.h"
#include "src/components/io/pipeline/connectors/fileconnector/fileconnector.h"
#include "src/platform/platform.h"
#include "yamlreader.h"

qor_pp_module_requires(ICurrentThread);
qor_pp_module_requires(IFileSystem);
qor_pp_module_requires(LogAggregatorService)

constexpr const char* appName = "YAML Read";
constexpr const char* logTag = "yamlread";

using namespace qor;
using namespace qor::log;
using namespace qor::io;
using namespace qor::io::filesystem;
using namespace qor::io::components;
using namespace qor::components;

qor_pp_implement_module(appName)

void SetupLogging(DefaultLogHandler& logHandler, LogAggregatorService::ref logAggregator)
{
    connect(
        logHandler, logHandler.GetForwardSignal(),
        logAggregator(qor_shared).Receiver(), &LogReceiver::ReceiveLog,
        ConnectionKind::QueuedConnection);

    auto fileSystem = ThePlatform(qor_shared)->GetSubsystem<FileSystem>();
    auto logPath = fileSystem(qor_shared).ApplicationLogPath() / logTag;

    //Configure the log aggregator to write to the file system and to standard output
    logAggregator(qor_shared).Receiver().WriteToFileSystem(logPath, logTag);
    logAggregator(qor_shared).Receiver().WriteToStandardOutput(false);
}

struct YamlFixture
{
    const char* m_file;
    const char* m_feature;
};

//Every yaml_*.yaml in test/data, grouped by the grammar area they probe.
constexpr YamlFixture fixtures[] = {
    //Flow-style core: expected to parse
    { "yaml_empty_mapping.yaml",     "flow mapping, empty" },
    { "yaml_empty_sequence.yaml",    "flow sequence, empty" },
    { "yaml_mapping_one.yaml",       "flow mapping, one double-quoted pair" },
    { "yaml_mapping_multi.yaml",     "flow mapping, multiple pairs" },
    { "yaml_mapping_scalars.yaml",   "flow mapping, true/false/null values" },
    { "yaml_nested.yaml",            "nested flow mapping and sequence" },
    { "yaml_sequence_scalars.yaml",  "flow sequence, true/false/null" },
    { "yaml_sequence_strings.yaml",  "flow sequence, double-quoted strings" },
    { "yaml_string_plain.yaml",      "double-quoted scalar at document root" },
    { "yaml_string_utf8.yaml",       "double-quoted scalar, non-ASCII UTF-8" },
    { "yaml_string_ws.yaml",         "double-quoted scalar containing spaces" },
    { "yaml_value_true.yaml",        "bare true at document root" },
    { "yaml_value_false.yaml",       "bare false at document root" },
    { "yaml_value_null.yaml",        "bare null at document root" },
    //Plain numbers: the number token exists but is not wired into value
    { "yaml_number_int.yaml",        "plain integer at document root" },
    { "yaml_number_decimal.yaml",    "plain decimal at document root" },
    { "yaml_number_exp.yaml",        "plain exponent notation at document root" },
    { "yaml_number_signed.yaml",     "signed integer at document root" },
    { "yaml_number_signed_exp.yaml", "signed exponent at document root" },
    { "yaml_number_sequence.yaml",   "plain numbers in a flow sequence" },
    { "yaml_number_mapping.yaml",    "plain numbers in a flow mapping" },
    { "yaml_number_nested.yaml",     "plain numbers nested in flow collections" },
    //Gap fixtures: grammar the parser is not expected to cover yet
    { "yaml_gap_block_mapping.yaml",   "block mapping (key: value)" },
    { "yaml_gap_block_sequence.yaml",  "block sequence (- item)" },
    { "yaml_gap_comment.yaml",         "# comment" },
    { "yaml_gap_multidoc.yaml",        "--- / ... document boundaries" },
    { "yaml_gap_plain_scalar.yaml",    "plain (unquoted) scalar at document root" },
    { "yaml_gap_plain_value.yaml",     "plain scalar as a flow mapping value" },
    { "yaml_gap_plain_key.yaml",       "plain scalar as a flow mapping key" },
    { "yaml_gap_single_quote.yaml",    "single-quoted scalar" },
    { "yaml_gap_escape.yaml",          "escape sequence in a double-quoted scalar" },
    { "yaml_gap_empty_value.yaml",     "empty value in a flow mapping" },
    { "yaml_gap_anchor.yaml",          "anchor (&name)" },
    { "yaml_gap_alias.yaml",           "alias (*name)" },
    { "yaml_gap_tag.yaml",             "tag (!!str)" },
    { "yaml_gap_folded.yaml",          "folded block scalar (>)" },
    { "yaml_gap_literal.yaml",         "literal block scalar (|)" },
    { "yaml_gap_number_flow.yaml",     "plain numbers in a flow sequence (gap fixture)" },
    { "yaml_gap_number_int.yaml",      "plain integer at document root (gap fixture)" },
    { "yaml_gap_number_mapping.yaml",  "plain numbers in a flow mapping (gap fixture)" },
};

const char* TypeName(const qor::protocols::model::yaml::ValueType& type)
{
    switch(type)
    {
    case qor::protocols::model::yaml::ValueType::_null:    return "null";
    case qor::protocols::model::yaml::ValueType::_true:    return "true";
    case qor::protocols::model::yaml::ValueType::_false:   return "false";
    case qor::protocols::model::yaml::ValueType::number:   return "number";
    case qor::protocols::model::yaml::ValueType::string:   return "string";
    case qor::protocols::model::yaml::ValueType::sequence: return "sequence";
    case qor::protocols::model::yaml::ValueType::mapping:  return "mapping";
    default:                                               return "unknown";
    }
}

int main(const int /*argc*/, const char** /*argv*/, char** /*env*/)
{
    ThePlatform(qor_shared)->AddSubsystem<FileSystem>();
    qor_pp_fcontext;
    DefaultLogHandler logHandler(log::Level::Informative);

    return AppBuilder().Build(appName)(qor_unlocked).SetRole<app::Role>(
        [&logHandler](ref_of<app::IRole>::type role)
        {
            role->AddFeature<thread::ThreadPool>(
                [](ref_of<thread::ThreadPool>::type threadPool)
                {
                    threadPool->SetThreadCount(2);
                    CurrentThread::GetCurrent().SetName("Main");
                }
            );

            role->AddFeature<LogAggregatorService>(
                [&logHandler](LogAggregatorService::ref logAggregator)->void
                {
                    SetupLogging(logHandler, logAggregator);
                }
            );
        }
    ).Run(
        [&logHandler]()->int
        {
            qor_pp_fcontext;

            Path testsPath("../../../../../../test/data");

            struct FailedFixture
            {
                const YamlFixture* m_fixture;
                const char* m_reason;
            };
            std::vector<FailedFixture> failures;

            std::cout << "YAML parser coverage run: " << std::size(fixtures) << " fixtures from test/data" << std::endl;
            std::cout << std::left;

            for(const auto& fixture : fixtures)
            {
                //A fresh reader per document: the parser's error latch is not
                //cleared between files, so instances are single use.
                YAMLDocumentReader reader;
                auto result = reader.TryParse(Index(testsPath, fixture.m_file));

                const char* status = "";
                const char* reason = "";
                std::string detail;
                switch(result.m_status)
                {
                case YAMLDocumentReader::Status::parsed:
                    status = "PASS";
                    detail = std::string("root=") + TypeName(result.m_model->GetType());
                    break;
                case YAMLDocumentReader::Status::error:
                    status = "FAIL";
                    reason = "parser error (input rejected mid-parse)";
                    break;
                case YAMLDocumentReader::Status::no_node:
                    status = "FAIL";
                    reason = "no document node (input rejected at first token)";
                    break;
                case YAMLDocumentReader::Status::wrong_node:
                    status = "FAIL";
                    reason = "partial parse (non-value node left on stack)";
                    break;
                case YAMLDocumentReader::Status::no_data:
                    status = "FAIL";
                    reason = "no data pumped (file missing or unreadable)";
                    break;
                }

                std::cout << "  " << std::setw(4) << status << "  "
                          << std::setw(32) << fixture.m_file
                          << "  " << fixture.m_feature;
                if(!detail.empty())
                {
                    std::cout << " [" << detail << "]";
                }
                std::cout << std::endl;

                if(result.m_status != YAMLDocumentReader::Status::parsed)
                {
                    failures.push_back({ &fixture, reason });
                }
            }

            std::cout << std::endl
                      << "Covered: " << (std::size(fixtures) - failures.size())
                      << "/" << std::size(fixtures) << std::endl;
            std::cout << "Not covered by the parser:" << std::endl;
            for(const auto& failure : failures)
            {
                std::cout << "  " << std::setw(32) << failure.m_fixture->m_file
                          << "  " << failure.m_fixture->m_feature
                          << "  (" << failure.m_reason << ")" << std::endl;
            }

            //The gap fixtures are expected to fail, so the run itself is a
            //success as long as every fixture was exercised without crashing.
            return EXIT_SUCCESS;
        });
}
