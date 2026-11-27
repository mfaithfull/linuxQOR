// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/requestgenerator/state.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTGENERATOR_STATE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTGENERATOR_STATE

#include <algorithm>
#include <cctype>
#include <format>
#include <string>
#include "src/platform/compiler/compiler.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/app/workflow/workflow.h"
#include "src/platform/architecture/detectarchitecture.h"
#include "src/qor/memory/thread/smallobjectheap/smallobjectheap.h"
#include "src/qor/memory/sources/smallobjectsource.h"
#include "context.h"
#include "requestgenerator.h"

namespace qor { namespace components { namespace protocols { namespace http {

    class qor_pp_module_interface(QOR_HTTP) HTTPRequestGenerator;

    class qor_pp_module_interface(QOR_HTTP) RequestGenState : public qor::workflow::State
    {
    public:

        inline RequestGenState(HTTPRequestGenerator* requestGenerator) : qor::workflow::State(requestGenerator)
        {
        }

        virtual inline ~RequestGenState() = default;

    protected:

        inline class Context* GetContext()
        {
            return dynamic_cast<HTTPRequestGenerator*>(m_Workflow)->GetContext();
        }

        inline class Workflow* Workflow()
        {
            return dynamic_cast<class Workflow*>(m_Workflow);
        }

        inline HTTPRequestGenerator* GetRequestGenerator()
        {
            return dynamic_cast<HTTPRequestGenerator*>(m_Workflow);
        }

    };

    //RFC 9112 section 6.1: a Transfer-Encoding of chunked replaces Content-Length
    //as the message length and permits a trailer section.
    inline bool IsChunkedTransferEncoding(const HTTPRequest& request)
    {
        auto range = request.GetHeaders().equal_range("Transfer-Encoding");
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

    //RFC 9112 section 3.2: the Host field-value is the target URI authority
    //component without userinfo, and without a port equal to the scheme default.
    inline std::string HostFieldValue(const HTTPRequest& request)
    {
        const URI& uri = request.GetURI();
        if(!uri.HasAuthority())
        {
            return std::string();
        }
        std::string host(uri.GetHost());
        if(host.empty())
        {
            return std::string();
        }
        if(uri.GetPort() != -1 && !uri.IsDefaultPort())
        {
            host += std::format(":{}", uri.GetPort());
        }
        return host;
    }

    class RequestGenChar : public RequestGenState
    {
    public:

        inline RequestGenChar(HTTPRequestGenerator* generator, byte character) : RequestGenState(generator)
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

        inline virtual ~RequestGenChar() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    class RequestGenString : public RequestGenState
    {
    public:

        inline RequestGenString(HTTPRequestGenerator* generator, std::string str) : RequestGenState(generator), m_str(str)
        {
            m_it = m_str.begin();
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                if(m_it != m_str.end())
                {
                    Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), (byte)(*m_it)));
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

        inline virtual ~RequestGenString() = default;

    private:

        std::string::iterator m_it;
        std::string m_str;
        bool m_EnteredAtLeastOnce;
    };

    class RequestGenCRLF : public RequestGenState
    {
    public:

        inline RequestGenCRLF(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), 0x0A));//LF
                Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), 0x0D));//CR
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        };

        inline virtual ~RequestGenCRLF() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 5.2: field-line = field-name ":" OWS field-value OWS
    //The generator emits one SP as the OWS after the colon and ends the line
    //with CRLF as RFC 9112 requires.
    class RequestGenHeader : public RequestGenState
    {
    public:

        inline RequestGenHeader(HTTPRequestGenerator* generator, const std::string& name, const std::string& value) : RequestGenState(generator), m_name(name), m_value(value)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto gen = GetRequestGenerator();
                Workflow()->PushState(new_ref<RequestGenCRLF>(gen));
                Workflow()->PushState(new_ref<RequestGenString>(gen, m_value));
                Workflow()->PushState(new_ref<RequestGenChar>(gen, ' '));
                Workflow()->PushState(new_ref<RequestGenChar>(gen, ':'));
                Workflow()->PushState(new_ref<RequestGenString>(gen, m_name));
            };

            //PopState resumes the new stack top, which may be a preceding
            //sibling rather than one of this state's children: only pop once
            //this state has actually run.
            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~RequestGenHeader() = default;

    private:

        std::string m_name;
        std::string m_value;
        bool m_EnteredAtLeastOnce;
    };

    class RequestGenGeneralHeaders : public RequestGenState
    {
    public:

        inline RequestGenGeneralHeaders(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();
                for(auto header : req->GetHeaders())
                {
                    Workflow()->PushState(new_ref<RequestGenHeader>(GetRequestGenerator(), header.first, header.second));
                }
                if(req->GetHeaders().size() == 0)
                {
                    Workflow()->PopState();
                }
            };

            //PopState resumes the new stack top, which may be a preceding
            //sibling rather than one of this state's children: only pop once
            //this state has actually run.
            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~RequestGenGeneralHeaders() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //Headers the RFCs require that the caller may have left out: Host for
    //HTTP/1.1 and up, and a message length for any body. A trailer section is
    //only legal under chunked transfer coding, so trailers present here force
    //the chunked framing that RequestGenBody writes.
    class RequestGenRequiredHeaders : public RequestGenState
    {
    public:

        inline RequestGenRequiredHeaders(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            Enter = [this]()
            {
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();
                bool pushed = false;
                bool chunked = IsChunkedTransferEncoding(*req) || req->GetTrailers().size() > 0;
                HTTPVersion version = req->GetVersion();

                if(chunked && !req->HasHeader("Transfer-Encoding"))
                {
                    Workflow()->PushState(new_ref<RequestGenHeader>(reqGen, "Transfer-Encoding", "chunked"));
                    pushed = true;
                }
                else if(!chunked && !req->GetBody().empty() && !req->HasHeader("Content-Length") && !req->HasHeader("Transfer-Encoding"))
                {
                    Workflow()->PushState(new_ref<RequestGenHeader>(reqGen, "Content-Length", std::format("{}", req->GetBody().size())));
                    pushed = true;
                }

                if((version.major > 1 || (version.major == 1 && version.minor >= 1)) && !req->HasHeader("Host"))
                {
                    std::string host = HostFieldValue(*req);
                    if(!host.empty())
                    {
                        Workflow()->PushState(new_ref<RequestGenHeader>(reqGen, "Host", host));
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

        virtual ~RequestGenRequiredHeaders() = default;
    };

    //header-section = *( field-line CRLF ) CRLF: the empty line closes it.
    class RequestGenHeaders : public RequestGenState
    {
    public:

        inline RequestGenHeaders(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto gen = GetRequestGenerator();
                Workflow()->PushState(new_ref<RequestGenCRLF>(gen));
                Workflow()->PushState(new_ref<RequestGenGeneralHeaders>(gen));
                Workflow()->PushState(new_ref<RequestGenRequiredHeaders>(gen));
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~RequestGenHeaders() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 5.2: field-line = field-name ":" OWS field-value OWS
    class RequestGenTrailer : public RequestGenState
    {
    public:

        inline RequestGenTrailer(HTTPRequestGenerator* generator, const std::string& name, const std::string& value) : RequestGenState(generator), m_name(name), m_value(value)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto gen = GetRequestGenerator();
                Workflow()->PushState(new_ref<RequestGenCRLF>(gen));
                Workflow()->PushState(new_ref<RequestGenString>(gen, m_value));
                Workflow()->PushState(new_ref<RequestGenChar>(gen, ' '));
                Workflow()->PushState(new_ref<RequestGenChar>(gen, ':'));
                Workflow()->PushState(new_ref<RequestGenString>(gen, m_name));
            };

            //PopState resumes the new stack top, which may be a preceding
            //sibling rather than one of this state's children: only pop once
            //this state has actually run.
            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~RequestGenTrailer() = default;

    private:

        std::string m_name;
        std::string m_value;
        bool m_EnteredAtLeastOnce;
    };

    class RequestGenGeneralTrailers : public RequestGenState
    {
    public:

        inline RequestGenGeneralTrailers(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();
                for(auto trailer : req->GetTrailers())
                {
                    Workflow()->PushState(new_ref<RequestGenTrailer>(GetRequestGenerator(), trailer.first, trailer.second));
                }
                if(req->GetTrailers().size() == 0)
                {
                    Workflow()->PopState();
                }
            };

            //PopState resumes the new stack top, which may be a preceding
            //sibling rather than one of this state's children: only pop once
            //this state has actually run.
            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        virtual ~RequestGenGeneralTrailers() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //RFC 9112 section 7.1: under chunked coding the body is written as one
    //chunk holding the whole message body, then the zero sized last chunk,
    //then the trailer section and its closing empty line when trailers are
    //present. Otherwise the body is written verbatim, its length already
    //declared by Content-Length from RequestGenRequiredHeaders.
    class RequestGenBody : public RequestGenState
    {
    public:

        inline RequestGenBody(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce = true;
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();

                if(IsChunkedTransferEncoding(*req) || req->GetTrailers().size() > 0)
                {
                    const std::string& body = req->GetBody();
                    Workflow()->PushState(new_ref<RequestGenCRLF>(reqGen));
                    if(req->GetTrailers().size() > 0)
                    {
                        Workflow()->PushState(new_ref<RequestGenGeneralTrailers>(reqGen));
                    }
                    Workflow()->PushState(new_ref<RequestGenCRLF>(reqGen));
                    Workflow()->PushState(new_ref<RequestGenString>(reqGen, "0"));
                    if(!body.empty())
                    {
                        Workflow()->PushState(new_ref<RequestGenCRLF>(reqGen));
                        Workflow()->PushState(new_ref<RequestGenString>(reqGen, body));
                        Workflow()->PushState(new_ref<RequestGenCRLF>(reqGen));
                        Workflow()->PushState(new_ref<RequestGenString>(reqGen, std::format("{:x}", body.size())));
                    }
                }
                else
                {
                    Workflow()->SetState(new_ref<RequestGenString>(reqGen, req->GetBody()));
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

        virtual ~RequestGenBody() = default;

    private:

        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 7.1: HTTP-version = "HTTP" "/" 1*DIGIT "." 1*DIGIT
    class RequestGenVersion : public RequestGenState
    {
    public:

        inline RequestGenVersion(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            m_EnteredAtLeastOnce = false;

            Enter = [this]()
            {
                m_EnteredAtLeastOnce  = true;
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();
                auto version = req->GetVersion();
                std::string major = std::format("{0}", version.major);
                std::string minor = std::format("{0}", version.minor);

                Workflow()->PushState(new_ref<RequestGenString>(GetRequestGenerator(), minor));
                Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), '.'));
                Workflow()->PushState(new_ref<RequestGenString>(GetRequestGenerator(), major));
                Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), '/'));
                Workflow()->PushState(new_ref<RequestGenString>(GetRequestGenerator(), "HTTP"));
            };

            Resume = [this]()
            {
                if(m_EnteredAtLeastOnce)
                {
                    Workflow()->PopState();
                }
            };
        }

        inline virtual ~RequestGenVersion() = default;

    private:
        bool m_EnteredAtLeastOnce;
    };

    //RFC 9110 section 7.1: the request-target is one of the four forms the
    //HTTPRequest selects; GetRequestTarget renders the selected one.
    class RequestGenRequestTarget : public RequestGenState
    {
    public:

        inline RequestGenRequestTarget(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            Enter = [this]()
            {
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();
                Workflow()->SetState(new_ref<RequestGenString>(reqGen, req->GetRequestTarget()));
            };
        }

        inline virtual ~RequestGenRequestTarget() = default;
    };

    class RequestGenMethod : public RequestGenState
    {
    public:

        inline RequestGenMethod(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            Enter = [this]()
            {
                auto reqGen = GetRequestGenerator();
                auto req = reqGen->GetRequest();
                Workflow()->SetState(new_ref<RequestGenString>(reqGen, req->GetMethod()));
            };
        }

        inline virtual ~RequestGenMethod() = default;
    };

    //RFC 9112 section 3: request-line = method SP request-target SP HTTP-version CRLF
    class RequestGenLine : public RequestGenState
    {
    public:

        inline RequestGenLine(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            Enter = [this]()
            {
                Workflow()->PushState(new_ref<RequestGenCRLF>(GetRequestGenerator()));
                Workflow()->PushState(new_ref<RequestGenVersion>(GetRequestGenerator()));
                Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), ' '));
                Workflow()->PushState(new_ref<RequestGenRequestTarget>(GetRequestGenerator()));
                Workflow()->PushState(new_ref<RequestGenChar>(GetRequestGenerator(), ' '));
                Workflow()->PushState(new_ref<RequestGenMethod>(GetRequestGenerator()));
            };

            Resume = [this]()
            {
                Workflow()->PopState();
            };
        }

        virtual ~RequestGenLine() = default;
    };

    class qor_pp_module_interface(QOR_HTTP) RequestGenInitial : public RequestGenState
    {
    public:

        inline RequestGenInitial(HTTPRequestGenerator* generator) : RequestGenState(generator)
        {
            Enter = [this]()
            {
                auto gen = GetRequestGenerator();
                Workflow()->PushState(new_ref<RequestGenBody>(gen));
                Workflow()->PushState(new_ref<RequestGenHeaders>(gen));
                Workflow()->PushState(new_ref<RequestGenLine>(gen));
            };

            Resume = [this]()
            {
                Workflow()->PopState();
            };
        }

        inline virtual ~RequestGenInitial() = default;
    };

    //http-request    = request-line *( header-field CRLF ) CRLF [ message-body ]
    //request-line    = method SP request-target SP HTTP-version CRLF
    //request-target  = origin-form / absolute-form / authority-form / asterisk-form
    //header-field    = field-name ":" OWS field-value OWS CRLF
    //message-body    = *( chunk-size CRLF chunk-data CRLF ) last-chunk [ trailer-section ] CRLF
    //                  / body-octets when the length is Content-Length
    //trailer-section = *( field-name ":" OWS field-value OWS CRLF )
}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_REQUESTGENERATOR_STATE
