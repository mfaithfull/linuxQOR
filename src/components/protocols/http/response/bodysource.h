// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/response/bodysource.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_BODYSOURCE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_BODYSOURCE

#include <cstddef>
#include <string>

#include "src/configuration/configuration.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //A response body that lives outside the response object: a file on disk
    //plus the size declared for Content-Length. The response generator
    //streams it through the sink window in budget-sized chunks (D76); the
    //response itself never holds the bytes, so file size is not bounded by
    //the filter buffer.

    class qor_pp_module_interface(QOR_HTTP) HTTPBodySource
    {
    public:

        HTTPBodySource() : m_size(0)
        {
        }

        HTTPBodySource(const std::string& path, size_t size) : m_path(path), m_size(size)
        {
        }

        virtual ~HTTPBodySource() = default;

        const std::string& GetPath() const;

        //The size declared for Content-Length. It must match the file the
        //generator will stream, as the header is emitted before streaming
        //begins.
        size_t GetSize() const;

    private:

        std::string m_path;
        size_t m_size;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_BODYSOURCE
