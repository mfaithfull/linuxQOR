// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/bodytoken.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_BODYTOKEN
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_BODYTOKEN

#include <string>
#include "src/components/data/parser/state.h"
#include "tokendefs.h"
#include "nodes/bodynode.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //RFC 9112 section 6.3: the message-body is framed by Content-Length, by a
    //chunked Transfer-Encoding, or by the connection closing (read to end of
    //stream). A status code that forbids content frames an empty body.
    //Chunk extensions and the trailer section after the last chunk are not
    //parsed: a chunked body ends at the CRLF following the last-chunk line.
    class qor_pp_module_interface(QOR_HTTP) body : public data::parser::ParserState
    {
    public:
        body(data::Parser* parser);
        virtual ~body();
        virtual void Prepare();
        virtual void Emit();

    private:
        enum class Framing { Undecided, Forbidden, Length, Chunked, UntilEOS };
        enum class ChunkPhase { Size, SizeCR, Data, DataCR, DataCRLF, LastCR, LastCRLF };
        enum class ItemResult { Matched, NoData, Mismatch };

        void ScanHeaders();
        static bool HexDigit(uint32_t item, size_t& value);
        static ItemResult TakeItem(pipeline::BufferContext<uint32_t>* context, uint32_t expected);
        void AppendItems(pipeline::BufferContext<uint32_t>* context, size_t& budget);

        bool m_prepared{false};
        Framing m_framing{Framing::Undecided};
        size_t m_remaining{0};
        ChunkPhase m_phase{ChunkPhase::Size};
        size_t m_chunkSize{0};
        std::string m_body;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_BODYTOKEN
