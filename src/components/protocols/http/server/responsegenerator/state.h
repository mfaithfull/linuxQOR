// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/responsegenerator/state.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR_STATE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR_STATE

#include <iostream>
#include <string>
#include "src/platform/compiler/compiler.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/components/data/parser/context.h"
#include "../../protocol.h"

namespace qor { namespace components { namespace protocols { namespace http { namespace response {

    class qor_pp_module_interface(QOR_HTTP) Generator;

    class State : public workflow::State
    {
    public:

        inline State(Generator* generator) : workflow::State(generator)
        {}
        virtual inline ~State() = default;

    protected:

        inline data::AbstractDataContext* GetContext()
        {
            return dynamic_cast<Generator*>(m_Workflow)->GetContext();
        }

        inline class Workflow* Workflow()
        {
            return dynamic_cast<class Workflow*>(m_Workflow);
        }

        inline Generator* GetGenerator()
        {
            return dynamic_cast<Generator*>(m_Workflow);
        }
    };

    class Char : public State
    {
    public:

        inline Char(Generator* generator, byte character) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this, character]()
            {
                m_EnteredAtLeastOnce = true;
                std::cout << (char)character;
                GetContext()->PutOctet(character);
                Workflow()->PopState();
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual inline ~Char() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class CRLF : public State
    {
    public:

        inline CRLF(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                Workflow()->PushState(new_ref<Char>(GetGenerator(), 0x0A));//LF
                Workflow()->PushState(new_ref<Char>(GetGenerator(), 0x0D));//CR
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual inline ~CRLF() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    class String : public State
    {
    public:

        inline String(Generator* generator, std::string str) : State(generator), m_str(str)
        {
            m_it = m_str.begin();
            m_EnteredAtLeastOnce = false;

            Enter = [this, str]()
            {
                m_EnteredAtLeastOnce = true;
                if(m_it != m_str.end())
                {
                    Workflow()->PushState(new_ref<Char>(GetGenerator(), (byte)(*m_it)));
                }
                else
                {
                    Workflow()->PopState();
                }
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce == true)
                {
                    ++m_it;
                }
            };

        }

        virtual inline ~String() = default;

    private:

        std::string::iterator m_it;
        std::string m_str;
        bool m_EnteredAtLeastOnce;
    };

    class ReasonPhrase : public State
    {
    public:

        inline ReasonPhrase(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Reason Phrase");
                m_EnteredAtLeastOnce = true;
                auto gen = GetGenerator();
                auto response = gen->GetResponse();
                std::string phrase = response->GetReasonPhrase();
                if(phrase.empty())
                {
                    phrase = HTTPProtocol::GetReasonPhrase(response->GetStatus());
                }
                Workflow()->SetState(new_ref<String>(gen, phrase));
            };

            Resume = [this]()
            {
                note("Resumed Reason Phrase");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };

        }

        virtual inline ~ReasonPhrase() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class StatusCode : public State
    {
    public:

        inline StatusCode(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Status Code");
                m_EnteredAtLeastOnce = true;
                auto gen = GetGenerator();
                auto response = gen->GetResponse();
                unsigned int code = response->GetStatus();
                std::string status = std::format("{0}", code);
                Workflow()->SetState(new_ref<String>(gen, status));
            };

            Resume = [this]()
            {
                note("Resumed Status Code");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };

        }

        virtual inline ~StatusCode() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    //HTTP-Version   = "HTTP" "/" 1*DIGIT "." 1*DIGIT
    class Version : public State
    {
    public:

        inline Version(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Version");
                m_EnteredAtLeastOnce = true;
                auto gen = GetGenerator();
                auto response = gen->GetResponse();
                HTTPVersion version = response->GetVersion();

                std::string major = std::format("{0}", version.major);
                std::string minor = std::format("{0}", version.minor);

                Workflow()->PushState(new_ref<String>(gen, minor));
                Workflow()->PushState(new_ref<Char>(gen, '.'));
                Workflow()->PushState(new_ref<String>(gen, major));
                Workflow()->PushState(new_ref<String>(gen, "HTTP/"));
            };

            Resume = [this]()
            {
                note("Resumed Version");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };

        }

        virtual inline ~Version() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    //Status-Line = HTTP-Version SP Status-Code SP Reason-Phrase CRLF
    class StatusLine : public State
    {
    public:

        inline StatusLine(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Status Line");
                m_EnteredAtLeastOnce = true;
                Workflow()->PushState(new_ref<CRLF>(GetGenerator()));
                Workflow()->PushState(new_ref<ReasonPhrase>(GetGenerator()));
                Workflow()->PushState(new_ref<Char>(GetGenerator(), ' '));
                Workflow()->PushState(new_ref<StatusCode>(GetGenerator()));
                Workflow()->PushState(new_ref<Char>(GetGenerator(), ' '));
                Workflow()->PushState(new_ref<Version>(GetGenerator()));
            };

            Resume = [this]()
            {
                note("Resumed Status Line");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };

        }

        virtual inline ~StatusLine() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class Header : public State
    {
    public:
        inline Header(Generator* generator, std::pair<const std::string, std::string> header) : State(generator), m_key(header.first), m_value(header.second)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Header");
                m_EnteredAtLeastOnce = true;
                auto gen = GetGenerator();
                Workflow()->PushState(new_ref<CRLF>(gen));
                Workflow()->PushState(new_ref<String>(gen, m_value));
                Workflow()->PushState(new_ref<Char>(gen, ':'));
                Workflow()->PushState(new_ref<String>(gen, m_key));
            };

            Resume = [this]()
            {
                note("Resumed Header");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual inline ~Header() = default;

    private:

        bool m_EnteredAtLeastOnce;
        std::string m_key;
        std::string m_value;
    };

    class Headers : public State
    {
    public:

        inline Headers(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Headers");
                m_EnteredAtLeastOnce = true;
                auto gen = GetGenerator();
                auto response = gen->GetResponse();
                for(auto header : response->GetHeaders())
                {
                    Workflow()->PushState(new_ref<Header>(gen, header));
                }
                if(response->GetHeaders().size() == 0 )
                {
                    Workflow()->PopState();
                }
            };

            Resume = [this]()
            {
                note("Resumed Headers");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };

        }

        virtual inline ~Headers() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class Body : public State
    {
    public:

        inline Body(Generator* generator) : State(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                note("Entered Body");
                m_EnteredAtLeastOnce = true;
                auto gen = GetGenerator();
                auto response = gen->GetResponse();
                std::string body = response->GetBody();
                Workflow()->SetState(new_ref<String>(gen, body));
            };

            Resume = [this]()
            {
                note("Resumed Body");
                if(m_EnteredAtLeastOnce == true)
                {
                    Workflow()->PopState();
                }
            };

        }

        virtual inline ~Body() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class qor_pp_module_interface(QOR_HTTP) GenerateResponse : public State
    {
    public:

        inline GenerateResponse(Generator* generator) : State(generator)
        {
            Enter = [this]()
            {
                note("Entered Initial");
                auto gen = GetGenerator();
                Workflow()->PushState(new_ref<Body>(gen));
                Workflow()->PushState(new_ref<CRLF>(gen));
                Workflow()->PushState(new_ref<Headers>(gen));
                Workflow()->PushState(new_ref<StatusLine>(gen));
            };

            Resume = [this]()
            {
                note("Resumed Initial");
                Workflow()->PopState();
            };
        }

        virtual ~GenerateResponse() = default;
    };

//RFC 9110 section 6.1
//http-response  = HTTP-version SP status-code SP [ reason-phrase ] CRLF
//                 *( field-line CRLF )
//                 CRLF
//                 [ content ]

}}}}}//qor::components::protocols::http::response

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR_STATE