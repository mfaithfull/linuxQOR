// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/entities/contentexpand.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_CONTENTEXPAND
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_CONTENTEXPAND

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/entities/entitymodel.h"
#include "src/components/data/formats/sgml/entities/external.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"

namespace qor { namespace data { namespace sgml {

    enum class ExpandStatus
    {
        Spliced, Text, Pi, Notation, Error
    };

    struct ExpandOutcome
    {
        ExpandStatus Status{ ExpandStatus::Spliced };
        std::u32string Text;
        std::string Message;
        const EntityRecord* Record{ nullptr };
    };

    class ContentExpander
    {
    public:
        ContentExpander(const ConcreteSyntax& config, const GeneralEntityTable& entities,
            const UseMapTable* useMaps = nullptr, const ShortrefMapSet* shortrefMaps = nullptr,
            ExternalSourceProvider* provider = nullptr)
        : d_config(config), d_entities(entities), d_useMaps(useMaps),
          d_shortrefMaps(shortrefMaps), d_provider(provider)
        {
        }

        static void SeedPredefinedEntities(GeneralEntityTable& table)
        {
            static const struct { const char32_t* Name; char32_t Value; } predefined[] = {
                { U"amp", U'&' }, { U"lt", U'<' }, { U"gt", U'>' }, { U"quot", U'"' }, { U"apos", U'\'' }
            };
            for(const auto& entry : predefined)
            {
                EntityRecord record;
                record.Name = entry.Name;
                record.Kind = EntityKind::General;
                record.Form = EntityForm::NoExpand;
                record.Text.push_back(entry.Value);
                table.Add(record);
            }
        }

        ExpandOutcome Expand(Scanner& scanner, const Token& ref, const std::u32string* currentElement)
        {
            if(ref.RefType == RefKind::CharacterReference) return ExpandCharacterReference(ref);
            if(ref.RefType == RefKind::GeneralEntity) return ExpandGeneralEntity(scanner, ref);
            if(ref.RefType == RefKind::ShortRef) return ExpandShortRef(scanner, ref, currentElement);
            ExpandOutcome outcome;
            outcome.Status = ExpandStatus::Error;
            outcome.Message = "unexpected reference kind";
            return outcome;
        }

        bool NormalizeAttributeValue(const std::u32string& raw, std::u32string& out) const
        {
            std::size_t i = 0;
            while(i < raw.size())
            {
                const char32_t ch = raw[i];
                if(ch == U'\r')
                {
                    if(i + 1 < raw.size() && raw[i + 1] == U'\n') ++i;
                    out.push_back(U'\n');
                    ++i;
                    continue;
                }
                if(ch != U'&')
                {
                    out.push_back(ch);
                    ++i;
                    continue;
                }
                std::size_t j = i + 1;
                std::u32string name;
                while(j < raw.size() && raw[j] != U';')
                {
                    name.push_back(raw[j]);
                    ++j;
                }
                if(j >= raw.size()) return false;
                Token ref;
                ref.Kind = TokenKind::Ref;
                if(!name.empty() && name[0] == U'#')
                {
                    const bool hex = name.size() > 1 && (name[1] == U'x' || name[1] == U'X');
                    std::uint32_t number = 0;
                    bool any = false;
                    for(std::size_t k = hex ? 2 : 1; k < name.size(); ++k)
                    {
                        std::uint32_t digit = 0xFFFFFFFFu;
                        const char32_t c = name[k];
                        if(c >= U'0' && c <= U'9') digit = static_cast<std::uint32_t>(c - U'0');
                        else if(hex && c >= U'a' && c <= U'f') digit = static_cast<std::uint32_t>(c - U'a') + 10;
                        else if(hex && c >= U'A' && c <= U'F') digit = static_cast<std::uint32_t>(c - U'A') + 10;
                        if(digit == 0xFFFFFFFFu) return false;
                        number = number * (hex ? 16u : 10u) + digit;
                        any = true;
                    }
                    if(!any) return false;
                    ref.RefType = RefKind::CharacterReference;
                    ref.RefSyntax = hex ? CharRefSyntax::Hexadecimal : CharRefSyntax::Decimal;
                    ref.CharNumber = number;
                }
                else
                {
                    ref.RefType = RefKind::GeneralEntity;
                    ref.Text = name;
                }
                if(!ResolveInAttribute(ref, out)) return false;
                i = j + 1;
            }
            return true;
        }

    private:
        static ExpandOutcome Error(const char* message)
        {
            ExpandOutcome outcome;
            outcome.Status = ExpandStatus::Error;
            outcome.Message = message;
            return outcome;
        }

        bool ResolveCharacterCode(std::uint32_t code, std::u32string& out) const
        {
            if(code == 0 || code > 0x10FFFF) return false;
            if(code >= 0xD800 && code <= 0xDFFF) return false;
            if(d_config.Shunned.IsShunned(code)) return false;
            if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::UNUSED)) return false;
            out.push_back(static_cast<char32_t>(code));
            return true;
        }

        bool ResolveFunctionName(const std::u32string& name, std::u32string& out) const
        {
            CharClass member = CharClass::None;
            if(name == U"RE") member = CharClass::RE;
            else if(name == U"RS") member = CharClass::RS;
            else if(name == U"SPACE") member = CharClass::SPACE;
            else if(name == U"SEP") member = CharClass::SEPCHAR;
            else return false;
            for(std::uint32_t code = 0; code < CharacterSetMap::TableSize; ++code)
            {
                if(HasClass(d_config.SyntaxReference.ClassOf(code), member))
                {
                    out.push_back(static_cast<char32_t>(code));
                    return true;
                }
            }
            return false;
        }

        ExpandOutcome ExpandCharacterReference(const Token& ref) const
        {
            ExpandOutcome outcome;
            if(ref.RefSyntax == CharRefSyntax::Function)
            {
                if(!ResolveFunctionName(ref.Text, outcome.Text)) return Error("unknown function name in character reference");
                outcome.Status = ExpandStatus::Text;
                return outcome;
            }
            if(!ResolveCharacterCode(ref.CharNumber, outcome.Text)) return Error("invalid character reference");
            outcome.Status = ExpandStatus::Text;
            return outcome;
        }

        ExpandOutcome SpliceEntity(Scanner& scanner, const EntityRecord& record, bool disableShortRefs) const
        {
            ExpandOutcome outcome;
            switch(record.Form)
            {
            case EntityForm::NoExpand:
                outcome.Status = ExpandStatus::Text;
                outcome.Text = record.Text;
                return outcome;
            case EntityForm::LiteralText:
            case EntityForm::CData:
                scanner.PushSource(record.Text, true, false, disableShortRefs);
                outcome.Status = ExpandStatus::Spliced;
                return outcome;
            case EntityForm::SData:
                scanner.PushSource(record.Text, true, true, disableShortRefs);
                outcome.Status = ExpandStatus::Spliced;
                return outcome;
            case EntityForm::Pi:
                outcome.Status = ExpandStatus::Pi;
                outcome.Text = record.Text;
                return outcome;
            case EntityForm::External:
                break;
            default:
                return Error("unknown entity form");
            }
            if(record.Type == EntityType::NData)
            {
                outcome.Status = ExpandStatus::Notation;
                outcome.Record = &record;
                return outcome;
            }
            if(record.Type == EntityType::Subdoc) return Error("subdocument entity expansion not supported");
            if(d_provider == nullptr) return Error("unresolved external entity");
            std::u32string text;
            if(!d_provider->Resolve(record, std::u32string(), text)) return Error("unresolved external entity");
            scanner.PushSource(std::move(text), true, false, disableShortRefs);
            outcome.Status = ExpandStatus::Spliced;
            return outcome;
        }

        ExpandOutcome ExpandGeneralEntity(Scanner& scanner, const Token& ref) const
        {
            const std::size_t limit = static_cast<std::size_t>(d_config.Quantities.Get(Quantity::ENTLVL));
            if(scanner.EntityDepth() >= limit) return Error("entity nesting limit exceeded");
            const std::u32string name = ref.Text.empty() ? std::u32string(U"#DEFAULT") : ref.Text;
            const EntityRecord* record = d_entities.Find(name);
            if(record == nullptr) return Error("undefined entity reference");
            return SpliceEntity(scanner, *record, false);
        }

        ExpandOutcome ExpandShortRef(Scanner& scanner, const Token& ref, const std::u32string* currentElement) const
        {
            const std::size_t limit = static_cast<std::size_t>(d_config.Quantities.Get(Quantity::ENTLVL));
            if(scanner.EntityDepth() >= limit) return Error("entity nesting limit exceeded");
            if(d_useMaps == nullptr || d_shortrefMaps == nullptr || currentElement == nullptr)
            {
                return Error("undefined shortref mapping");
            }
            const std::u32string* mapName = d_useMaps->Find(*currentElement);
            if(mapName == nullptr) return Error("undefined shortref mapping");
            const ShortrefMap* map = d_shortrefMaps->Find(*mapName);
            if(map == nullptr) return Error("undefined shortref mapping");
            const ShortrefMapping* mapping = map->Find(ref.Text);
            if(mapping == nullptr) return Error("undefined shortref mapping");
            const EntityRecord* record = d_entities.Find(mapping->EntityName);
            if(record == nullptr) return Error("undefined entity reference");
            return SpliceEntity(scanner, *record, true);
        }

        bool ResolveInAttribute(const Token& ref, std::u32string& out) const
        {
            if(ref.RefType == RefKind::CharacterReference)
            {
                if(ref.RefSyntax == CharRefSyntax::Function) return ResolveFunctionName(ref.Text, out);
                return ResolveCharacterCode(ref.CharNumber, out);
            }
            const EntityRecord* record = d_entities.Find(ref.Text);
            if(record == nullptr) return false;
            if(record->Form == EntityForm::NoExpand)
            {
                out += record->Text;
                return true;
            }
            if(record->Form != EntityForm::LiteralText) return false;
            if(record->Text.find(U'&') != std::u32string::npos) return false;
            if(record->Text.find(U'<') != std::u32string::npos) return false;
            out += record->Text;
            return true;
        }

        const ConcreteSyntax& d_config;
        const GeneralEntityTable& d_entities;
        const UseMapTable* d_useMaps;
        const ShortrefMapSet* d_shortrefMaps;
        ExternalSourceProvider* d_provider;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_CONTENTEXPAND
