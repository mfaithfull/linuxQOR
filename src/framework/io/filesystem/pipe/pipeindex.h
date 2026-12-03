// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/filesystem/pipe/pipeindex.md

#ifndef QOR_PP_H_PLATFORM_FILESYSTEM_PIPE_INDEX
#define QOR_PP_H_PLATFORM_FILESYSTEM_PIPE_INDEX

#include <string>
#include "../path.h"

namespace qor{ namespace io{ namespace filesystem {

    class PipeIndex
    {
    public:

        PipeIndex() = default;
        PipeIndex(const Path& path, const std::string& leaf) : m_path(path / leaf) { }

        std::string ToString() const { return m_path.ToString(); }
        const Path& GetPath() const { return m_path; }
        bool IsEmpty() const { return m_path.IsEmpty(); }

    private:

        Path m_path;
    };

}}}//qor::io::filesystem

#endif//QOR_PP_H_PLATFORM_FILESYSTEM_PIPE_INDEX
