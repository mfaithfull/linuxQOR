// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_componentvalue.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/data/formats/css/model/componentvalue.h"
#include "_componentvalue.h"
#include "_text.h"

namespace qor { namespace data { namespace generator { namespace css {

    using ComponentValue = qor::data::model::css::ComponentValue;
    using ComponentValueKind = qor::data::model::css::ComponentValueKind;
    using ComponentValueBlockKind = qor::data::model::css::ComponentValueBlockKind;

    void _componentvalue::AppendText(const std::u32string& text, TextMode mode)
    {
        PlanItem item;
        item.m_kind = PlanItem::Kind::Text;
        item.m_text = text;
        item.m_mode = mode;
        m_plan.push_back(std::move(item));
    }

    void _componentvalue::AppendChar(byte ch)
    {
        PlanItem item;
        item.m_kind = PlanItem::Kind::Char;
        item.m_char = ch;
        m_plan.push_back(item);
    }

    //shortest decimal form that re-parses to the same double, so the
    //parse -> serialize -> parse round trip compares equal on m_number.
    void _componentvalue::AppendNumber(double value)
    {
        char buffer[64];
        for(int precision = 1; precision <= 17; ++precision)
        {
            std::snprintf(buffer, sizeof(buffer), "%.*g", precision, value);
            if(std::strtod(buffer, nullptr) == value)
            {
                break;
            }
        }
        for(const char* p = buffer; *p != '\0'; ++p)
        {
            AppendChar(static_cast<byte>(*p));
        }
    }

    //the whole stored url(...) span verbatim (D132/D140); non-ASCII code
    //points fall back to the section 5.4 hex escape form.
    void _componentvalue::AppendUrl(const std::u32string& text)
    {
        for(char32_t ch : text)
        {
            if(ch < 0x80)
            {
                AppendChar(static_cast<byte>(ch));
            }
            else
            {
                char digits[6];
                size_t count = 0;
                char32_t value = ch;
                while(value != 0 && count < 6)
                {
                    byte nibble(static_cast<byte>(value & 0xf));
                    digits[count++] = static_cast<char>(nibble < 0xa
                        ? static_cast<char>('0' + nibble)
                        : static_cast<char>('a' + (nibble - 0xa)));
                    value >>= 4;
                }
                AppendChar(static_cast<byte>('\\'));
                for(size_t index = count; index > 0; --index)
                {
                    AppendChar(static_cast<byte>(digits[index - 1]));
                }
                AppendChar(static_cast<byte>(' '));
            }
        }
    }

    void _componentvalue::AppendChildren(const std::vector<ComponentValue>& children)
    {
        for(const ComponentValue& child : children)
        {
            PlanItem item;
            item.m_kind = PlanItem::Kind::Child;
            item.m_component = &child;
            m_plan.push_back(item);
        }
    }

    void _componentvalue::BuildPlan(const ComponentValue& component)
    {
        switch(component.m_kind)
        {
            case ComponentValueKind::Whitespace:
            {
                AppendText(component.m_text, TextMode::run);
                break;
            }
            case ComponentValueKind::Ident:
            {
                AppendText(component.m_text, TextMode::ident);
                break;
            }
            case ComponentValueKind::String:
            {
                AppendChar(static_cast<byte>('"'));
                AppendText(component.m_text, TextMode::value);
                AppendChar(static_cast<byte>('"'));
                break;
            }
            case ComponentValueKind::Delim:
            {
                AppendText(component.m_text, TextMode::run);
                break;
            }
            case ComponentValueKind::Number:
            {
                AppendNumber(component.m_number);
                break;
            }
            case ComponentValueKind::Percentage:
            {
                AppendNumber(component.m_number);
                AppendChar(static_cast<byte>('%'));
                break;
            }
            case ComponentValueKind::Dimension:
            {
                //m_text holds the unit for number-ish kinds (D140 model shape).
                AppendNumber(component.m_number);
                AppendText(component.m_text, TextMode::ident);
                break;
            }
            case ComponentValueKind::Hash:
            {
                AppendText(component.m_text, TextMode::run);
                break;
            }
            case ComponentValueKind::Url:
            {
                AppendUrl(component.m_text);
                break;
            }
            case ComponentValueKind::Function:
            {
                AppendText(component.m_text, TextMode::ident);
                AppendChar(static_cast<byte>('('));
                AppendChildren(component.m_children);
                AppendChar(static_cast<byte>(')'));
                break;
            }
            case ComponentValueKind::SimpleBlock:
            default:
            {
                byte open = static_cast<byte>('[');
                byte close = static_cast<byte>(']');
                switch(component.m_blockKind)
                {
                    case ComponentValueBlockKind::Parenthesis:
                    {
                        open = static_cast<byte>('(');
                        close = static_cast<byte>(')');
                        break;
                    }
                    case ComponentValueBlockKind::CurlyBrace:
                    {
                        open = static_cast<byte>('{');
                        close = static_cast<byte>('}');
                        break;
                    }
                    case ComponentValueBlockKind::SquareBracket:
                    default:
                    {
                        break;
                    }
                }
                AppendChar(open);
                AppendChildren(component.m_children);
                AppendChar(close);
                break;
            }
        }
    }

    void _componentvalue::Advance()
    {
        if(m_index < m_plan.size())
        {
            const PlanItem& item = m_plan[m_index];
            if(item.m_kind == PlanItem::Kind::Text)
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), item.m_text, item.m_mode));
            }
            else if(item.m_kind == PlanItem::Kind::Char)
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), item.m_char));
            }
            else
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_componentvalue>(GetGenerator(), item.m_component));
            }
        }
        else
        {
            m_result.code = qor::components::generator::Result::SUCCESS;
            Workflow()->PopState();
        }
    }

    _componentvalue::_componentvalue(qor::components::generator::Generator* generator, const std::vector<ComponentValue>* values) :
        qor::components::generator::GeneratorState(generator),
        m_plan(),
        m_index(0)
    {
        AppendChildren(*values);

        Enter = [this]()->void
        {
            Advance();
        };

        Resume = [this]()->void
        {
            ++m_index;
        };
    }

    _componentvalue::_componentvalue(qor::components::generator::Generator* generator, const ComponentValue* component) :
        qor::components::generator::GeneratorState(generator),
        m_plan(),
        m_index(0)
    {
        BuildPlan(*component);

        Enter = [this]()->void
        {
            Advance();
        };

        Resume = [this]()->void
        {
            ++m_index;
        };
    }

    _componentvalue::~_componentvalue() noexcept = default;

}}}}//qor::data::generator::css
