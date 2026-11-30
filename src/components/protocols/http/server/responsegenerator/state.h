// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/responsegenerator/state.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR_STATE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR_STATE

#include <algorithm>
#include <cctype>
#include <chrono>
#include <format>
#include <fstream>
#include <string>
#include <vector>
#include "src/platform/compiler/compiler.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/app/workflow/workflow.h"
#include "../../reasonphrase.h"
#include "context.h"
#include "responsegenerator.h"
#include "../../response/bodysource.h"

namespace qor { namespace components { namespace protocols { namespace http { namespace responsegenerator {

    class qor_pp_module_interface(QOR_HTTP) ResponseGenState : public qor::workflow::State
    {
    public:

        inline ResponseGenState(HTTPResponseGenerator* responseGenerator) : qor::workflow::State(responseGenerator)
        {
        }

        virtual inline ~ResponseGenState() = default;

    protected:

        inline class Context* GetContext()
        {
            return dynamic_cast<HTTPResponseGenerator*>(m_Workflow)->GetContext();
        }

        inline class Workflow* Workflow()
        {
            return dynamic_cast<class Workflow*>(m_Workflow);
        }

        inline HTTPResponseGenerator* GetResponseGenerator()
        {
            return dynamic_cast<HTTPResponseGenerator*>(m_Workflow);
        }

    };

    //RFC 9112 section 6.1: a Transfer-Encoding of chunked replaces Content-Length
    //as the message length and permits a trailer section.
    inline bool IsChunkedTransferEncoding(const HTTPResponse& response)
    {
        auto range = response.GetHeaders().equal_range("Transfer-Encoding");
        for(auto it = range.first; it != range.second; ++it)
        {
            std::string value = it->second;
            std::transform(value.begin(), value.end(), value.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            if(value.find("chunked") != std::string::npos)
            {
                return true;
            }
        }
        return false;
    }

    //RFC 9110 section 6.6.1: an origin server with a clock must date 2xx, 3xx
    //and 4xx responses, and may date the others.
    inline bool RequiresDate(unsigned int statusCode)
    {
        return statusCode >= 200 && statusCode < 500;
    }

    //RFC 9110 section 5.6.7: senders generate HTTP-date in IMF-fixdate form.
    inline std::string IMFFixDate()
    {
        static constexpr const char* dayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
        static constexpr const char* monthNames[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
        auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
        auto epochDays = std::chrono::floor<std::chrono::days>(now);
        std::chrono::year_month_day calendarDay{epochDays};
        auto secondsOfDay = std::chrono::duration_cast<std::chrono::seconds>(now - epochDays).count();
        return std::format("{}, {:02d} {} {:04d} {:02d}:{:02d}:{:02d} GMT",
            dayNames[std::chrono::weekday{epochDays}.c_encoding()],
            static_cast<unsigned int>(calendarDay.day()),
            monthNames[static_cast<unsigned int>(calendarDay.month()) - 1],
            static_cast<int>(calendarDay.year()),
            secondsOfDay / 3600, (secondsOfDay % 3600) / 60, secondsOfDay % 60);
    }

    class ResponseGenChar : public ResponseGenState
    {
    public:

        inline ResponseGenChar(HTTPResponseGenerator* generator, byte character) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this, character]()
            {
                m_EnteredAtLeastOnce = true;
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

        inline virtual ~ResponseGenChar() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class ResponseGenString : public ResponseGenState
    {
    public:

        inline ResponseGenString(HTTPResponseGenerator* generator, std::string str) : ResponseGenState(generator), m_str(str)
        {
            m_it = m_str.begin();
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                if(m_it != m_str.end())
                {
                    Workflow()->PushState(new_ref<ResponseGenChar>(GetResponseGenerator(), (byte)(*m_it)));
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

        inline virtual ~ResponseGenString() = default;

    private:

        std::string::iterator m_it;
        std::string m_str;
        bool m_EnteredAtLeastOnce;
    };

    class ResponseGenCRLF : public ResponseGenState
    {
    public:

        inline ResponseGenCRLF(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                Workflow()->PushState(new_ref<ResponseGenChar>(GetResponseGenerator(), 0x0A));//LF
                Workflow()->PushState(new_ref<ResponseGenChar>(GetResponseGenerator(), 0x0D));//CR
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        };

        inline virtual ~ResponseGenCRLF() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 5.2: field-line = field-name ":" OWS field-value OWS
    //The generator emits one SP as the OWS after the colon and ends the line
    //with CRLF as RFC 9112 requires.
    class ResponseGenHeader : public ResponseGenState
    {
    public:

        inline ResponseGenHeader(HTTPResponseGenerator* generator, const std::string& name, const std::string& value) : ResponseGenState(generator), m_name(name), m_value(value)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto gen = GetResponseGenerator();
                Workflow()->PushState(new_ref<ResponseGenCRLF>(gen));
                Workflow()->PushState(new_ref<ResponseGenString>(gen, m_value));
                Workflow()->PushState(new_ref<ResponseGenChar>(gen, ' '));
                Workflow()->PushState(new_ref<ResponseGenChar>(gen, ':'));
                Workflow()->PushState(new_ref<ResponseGenString>(gen, m_name));
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~ResponseGenHeader() = default;

    private:

        std::string m_name;
        std::string m_value;
        bool m_EnteredAtLeastOnce;
    };

    class ResponseGenGeneralHeaders : public ResponseGenState
    {
    public:

        inline ResponseGenGeneralHeaders(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();
                for(auto header : resp->GetHeaders())
                {
                    Workflow()->PushState(new_ref<ResponseGenHeader>(GetResponseGenerator(), header.first, header.second));
                }
                if(resp->GetHeaders().size() == 0)
                {
                    Workflow()->PopState();
                }
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~ResponseGenGeneralHeaders() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //Headers the RFCs require that the caller may have left out: a Date for the
    //status classes that must be dated, a message length for any content, and
    //the Connection field that announces the server's persistence decision.
    //A trailer section is only legal under chunked coding, and 1xx, 204 and 304
    //carry neither content nor trailers, so those classes get no framing here.
    class ResponseGenRequiredHeaders : public ResponseGenState
    {
    public:

        inline ResponseGenRequiredHeaders(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            Enter = [this]()
            {
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();
                bool pushed = false;
                bool chunked = resp->CanHaveBody() && (IsChunkedTransferEncoding(*resp) || resp->GetTrailers().size() > 0);

                if(chunked && !resp->HasHeader("Transfer-Encoding"))
                {
                    Workflow()->PushState(new_ref<ResponseGenHeader>(respGen, "Transfer-Encoding", "chunked"));
                    pushed = true;
                }
                else if(!chunked && resp->CanHaveBody() && (!resp->GetBody().empty() || resp->HasBodySource()) && !resp->HasHeader("Content-Length") && !resp->HasHeader("Transfer-Encoding"))
                {
                    Workflow()->PushState(new_ref<ResponseGenHeader>(respGen, "Content-Length", std::format("{}", resp->GetContentLength())));
                    pushed = true;
                }

                if(RequiresDate(resp->GetStatus()) && !resp->HasHeader("Date"))
                {
                    Workflow()->PushState(new_ref<ResponseGenHeader>(respGen, "Date", IMFFixDate()));
                    pushed = true;
                }

                //RFC 9112 section 9.6.1.1: close is announced whenever the
                //server will close, persistence is announced only to a 1.0
                //client (1.1 persists by default), and a caller-supplied
                //Connection field is left alone.
                if(!resp->HasHeader("Connection"))
                {
                    if(!resp->KeepAlive())
                    {
                        Workflow()->PushState(new_ref<ResponseGenHeader>(respGen, "Connection", "close"));
                        pushed = true;
                    }
                    else if(resp->GetVersion().major == 1 && resp->GetVersion().minor == 0)
                    {
                        Workflow()->PushState(new_ref<ResponseGenHeader>(respGen, "Connection", "keep-alive"));
                        pushed = true;
                    }
                }

                if(!pushed)
                {
                    Workflow()->PopState();
                }
            };

            Resume = [this]()
            {
                Workflow()->PopState();
            };
        }

        virtual ~ResponseGenRequiredHeaders() = default;
    };

    //header-section = *( field-line CRLF ) CRLF: the empty line closes it.
    class ResponseGenHeaders : public ResponseGenState
    {
    public:

        inline ResponseGenHeaders(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto gen = GetResponseGenerator();
                Workflow()->PushState(new_ref<ResponseGenCRLF>(gen));
                Workflow()->PushState(new_ref<ResponseGenGeneralHeaders>(gen));
                Workflow()->PushState(new_ref<ResponseGenRequiredHeaders>(gen));
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~ResponseGenHeaders() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 5.2: field-line = field-name ":" OWS field-value OWS
    class ResponseGenTrailer : public ResponseGenState
    {
    public:

        inline ResponseGenTrailer(HTTPResponseGenerator* generator, const std::string& name, const std::string& value) : ResponseGenState(generator), m_name(name), m_value(value)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto gen = GetResponseGenerator();
                Workflow()->PushState(new_ref<ResponseGenCRLF>(gen));
                Workflow()->PushState(new_ref<ResponseGenString>(gen, m_value));
                Workflow()->PushState(new_ref<ResponseGenChar>(gen, ' '));
                Workflow()->PushState(new_ref<ResponseGenChar>(gen, ':'));
                Workflow()->PushState(new_ref<ResponseGenString>(gen, m_name));
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~ResponseGenTrailer() = default;

    private:

        std::string m_name;
        std::string m_value;
        bool m_EnteredAtLeastOnce;
    };

    class ResponseGenGeneralTrailers : public ResponseGenState
    {
    public:

        inline ResponseGenGeneralTrailers(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();
                for(auto trailer : resp->GetTrailers())
                {
                    Workflow()->PushState(new_ref<ResponseGenTrailer>(GetResponseGenerator(), trailer.first, trailer.second));
                }
                if(resp->GetTrailers().size() == 0)
                {
                    Workflow()->PopState();
                }
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~ResponseGenGeneralTrailers() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //D76: a body that lives in a file is streamed through the context window
    //in window-sized chunks instead of being held in the response. The state
    //stays on the stack while bytes remain, so the generator's Run loop
    //refills the window across pumps. The declared size must match the file;
    //a short read ends the body early, leaving Content-Length overstated.
    class ResponseGenBodySource : public ResponseGenState
    {
    public:

        inline ResponseGenBodySource(HTTPResponseGenerator* generator, ref_of<HTTPBodySource>::type source) : ResponseGenState(generator), m_source(source), m_remaining(source->GetSize())
        {
            m_file.open(source->GetPath(), std::ios::in | std::ios::binary);

            Enter = [this]()
            {
                if(!m_file.is_open() || m_remaining == 0)
                {
                    Workflow()->PopState();
                    return;
                }
                size_t want = m_remaining < GetContext()->GetFreeSpace() ? m_remaining : GetContext()->GetFreeSpace();
                m_buffer.resize(want);
                m_file.read(reinterpret_cast<char*>(m_buffer.data()), static_cast<std::streamsize>(want));
                std::streamsize got = m_file.gcount();
                if(got <= 0)
                {
                    Workflow()->PopState();
                    return;
                }
                GetContext()->WriteSpace(m_buffer.data(), static_cast<size_t>(got));
                m_remaining -= static_cast<size_t>(got);
                if(m_remaining == 0 || !m_file)
                {
                    Workflow()->PopState();
                }
            };

            Resume = [this]()
            {
                Workflow()->PopState();
            };
        }

        virtual ~ResponseGenBodySource() = default;

    private:

        ref_of<HTTPBodySource>::type m_source;
        std::ifstream m_file;
        std::vector<byte> m_buffer;
        size_t m_remaining;
    };

    //RFC 9112 section 7.1: under chunked coding the content is written as one
    //chunk holding the whole message body, then the zero sized last chunk,
    //then the trailer section and its closing empty line when trailers are
    //present. Otherwise the body is written verbatim, its length already
    //declared by Content-Length from ResponseGenRequiredHeaders. Responses that
    //must not carry content write neither content nor a trailer section. A
    //body source (D76) streams from its file instead of the string body, and
    //is not chunked: chunked framing still emits the string body.
    class ResponseGenBody : public ResponseGenState
    {
    public:

        inline ResponseGenBody(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();

                if(!resp->CanHaveBody())
                {
                    Workflow()->PopState();
                }
                else if(IsChunkedTransferEncoding(*resp) || resp->GetTrailers().size() > 0)
                {
                    const std::string& body = resp->GetBody();
                    Workflow()->PushState(new_ref<ResponseGenCRLF>(respGen));
                    if(resp->GetTrailers().size() > 0)
                    {
                        Workflow()->PushState(new_ref<ResponseGenGeneralTrailers>(respGen));
                    }
                    Workflow()->PushState(new_ref<ResponseGenCRLF>(respGen));
                    Workflow()->PushState(new_ref<ResponseGenString>(respGen, "0"));
                    if(!body.empty())
                    {
                        Workflow()->PushState(new_ref<ResponseGenCRLF>(respGen));
                        Workflow()->PushState(new_ref<ResponseGenString>(respGen, body));
                        Workflow()->PushState(new_ref<ResponseGenCRLF>(respGen));
                        Workflow()->PushState(new_ref<ResponseGenString>(respGen, std::format("{:x}", body.size())));
                    }
                }
                else if(resp->HasBodySource())
                {
                    Workflow()->SetState(new_ref<ResponseGenBodySource>(respGen, resp->GetBodySource()));
                }
                else
                {
                    Workflow()->SetState(new_ref<ResponseGenString>(respGen, resp->GetBody()));
                }
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~ResponseGenBody() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 7.1: HTTP-version = "HTTP" "/" 1*DIGIT "." 1*DIGIT
    class ResponseGenVersion : public ResponseGenState
    {
    public:

        inline ResponseGenVersion(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();
                auto version = resp->GetVersion();
                std::string major = std::format("{0}", version.major);
                std::string minor = std::format("{0}", version.minor);

                Workflow()->PushState(new_ref<ResponseGenString>(GetResponseGenerator(), minor));
                Workflow()->PushState(new_ref<ResponseGenChar>(GetResponseGenerator(), '.'));
                Workflow()->PushState(new_ref<ResponseGenString>(GetResponseGenerator(), major));
                Workflow()->PushState(new_ref<ResponseGenChar>(GetResponseGenerator(), '/'));
                Workflow()->PushState(new_ref<ResponseGenString>(GetResponseGenerator(), "HTTP"));
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        inline virtual ~ResponseGenVersion() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    class ResponseGenStatusCode : public ResponseGenState
    {
    public:

        inline ResponseGenStatusCode(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            Enter = [this]()
            {
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();
                Workflow()->SetState(new_ref<ResponseGenString>(respGen, std::format("{0}", resp->GetStatus())));
            };
        }

        inline virtual ~ResponseGenStatusCode() = default;
    };

    //RFC 9112 section 4.1: the reason phrase is optional and the SP before it
    //may be omitted, so this state writes the SP with the phrase it emits. An
    //empty phrase emits nothing at all.
    class ResponseGenReasonPhrase : public ResponseGenState
    {
    public:

        inline ResponseGenReasonPhrase(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            Enter = [this]()
            {
                auto respGen = GetResponseGenerator();
                auto resp = respGen->GetResponse();
                std::string phrase = resp->GetReasonPhrase();
                if(phrase.empty())
                {
                    phrase = HTTPReasonPhrase(resp->GetStatus());
                }
                if(phrase.empty())
                {
                    Workflow()->PopState();
                }
                else
                {
                    Workflow()->SetState(new_ref<ResponseGenString>(respGen, " " + phrase));
                }
            };
        }

        inline virtual ~ResponseGenReasonPhrase() = default;
    };

    //RFC 9112 section 4.1: status-line = HTTP-version SP status-code [ SP reason-phrase ] CRLF
    class ResponseGenStatusLine : public ResponseGenState
    {
    public:

        inline ResponseGenStatusLine(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            Enter = [this]()
            {
                auto gen = GetResponseGenerator();
                Workflow()->PushState(new_ref<ResponseGenCRLF>(gen));
                Workflow()->PushState(new_ref<ResponseGenReasonPhrase>(gen));
                Workflow()->PushState(new_ref<ResponseGenStatusCode>(gen));
                Workflow()->PushState(new_ref<ResponseGenChar>(gen, ' '));
                Workflow()->PushState(new_ref<ResponseGenVersion>(gen));
            };

            Resume = [this]()
            {
                Workflow()->PopState();
            };
        }

        virtual ~ResponseGenStatusLine() = default;
    };

    class qor_pp_module_interface(QOR_HTTP) ResponseGenInitial : public ResponseGenState
    {
    public:

        inline ResponseGenInitial(HTTPResponseGenerator* generator) : ResponseGenState(generator)
        {
            Enter = [this]()
            {
                auto gen = GetResponseGenerator();
                Workflow()->PushState(new_ref<ResponseGenBody>(gen));
                Workflow()->PushState(new_ref<ResponseGenHeaders>(gen));
                Workflow()->PushState(new_ref<ResponseGenStatusLine>(gen));
            };

            Resume = [this]()
            {
                Workflow()->PopState();
            };
        }

        inline virtual ~ResponseGenInitial() = default;
    };

}}}}}//qor::components::protocols::http::responsegenerator

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR_STATE
