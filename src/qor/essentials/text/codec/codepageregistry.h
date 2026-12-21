// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepageregistry.md

#ifndef QOR_PP_H_CODEPAGEREGISTRY
#define QOR_PP_H_CODEPAGEREGISTRY

#include <map>
#include <mutex>
#include <string>
#include <vector>
#include "src/qor/essentials/objectcontext/typedany.h"
#include "codepage.h"

//a map of Mibs to CopePage classes

namespace qor{

	class CodePageRegistry;
	qor_pp_module_interface(QOR_CODEC) CodePageRegistry* TheCodePageRegistry();

    class CodePageRegistry final
	{

	public:

		inline CodePageRegistry() noexcept = default;

		inline ~CodePageRegistry()
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			m_codePageMap.erase(m_codePageMap.cbegin(), m_codePageMap.cend());
			m_nameIndex.clear();
			m_aliasIndex.clear();
			m_MIMEIndex.clear();
		}

		inline void Register(Mib mib, AnyObject codePage, const std::string& name = std::string(), const std::string& MIMEName = std::string(), const std::vector< std::string >& aliases = std::vector< std::string >())
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			m_codePageMap.insert(std::pair< Mib, AnyObject >(mib, codePage));
			if(!name.empty())
			{
				m_nameIndex[name] = mib;
			}
			if(!MIMEName.empty())
			{
				m_MIMEIndex[MIMEName] = mib;
			}
			for(const std::string& alias : aliases)
			{
				if(!alias.empty())
				{
					m_aliasIndex[alias] = mib;
				}
			}
		}
		
		inline void Unregister(Mib mib)
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			auto it = m_codePageMap.find(mib);
			if(it != m_codePageMap.end())
			{
				m_codePageMap.erase(it);
			}
			PruneIndex(m_nameIndex, mib);
			PruneIndex(m_aliasIndex, mib);
			PruneIndex(m_MIMEIndex, mib);
		}

		//Get the Code Page
		inline AnyObject GetCodePage(Mib mib)
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			return GetCodePageUnlocked(mib);
		}

		inline AnyObject GetCodePageByName(const std::string& name)
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			auto it = m_nameIndex.find(name);
			return (it != m_nameIndex.end()) ? GetCodePageUnlocked(it->second) : AnyObject::EmptyObject();
		}

		inline AnyObject GetCodePageByAlias(const std::string& alias)
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			auto it = m_aliasIndex.find(alias);
			return (it != m_aliasIndex.end()) ? GetCodePageUnlocked(it->second) : AnyObject::EmptyObject();
		}

		inline AnyObject GetCodePageByMIME(const std::string& MIMEName)
		{
			std::lock_guard< std::mutex > lock(m_mutex);
			auto it = m_MIMEIndex.find(MIMEName);
			return (it != m_MIMEIndex.end()) ? GetCodePageUnlocked(it->second) : AnyObject::EmptyObject();
		}

    private:

		inline void PruneIndex(std::map< std::string, Mib >& index, Mib mib)
		{
			for(auto it = index.begin(); it != index.end();)
			{
				if(it->second == mib)
				{
					it = index.erase(it);
				}
				else
				{
					++it;
				}
			}
		}

		inline AnyObject GetCodePageUnlocked(Mib mib)
		{
			auto it = m_codePageMap.find(mib);
			return (it != m_codePageMap.end()) ? it->second : AnyObject::EmptyObject();
		}

		std::map< Mib, AnyObject > m_codePageMap;
		std::map< std::string, Mib > m_nameIndex;
		std::map< std::string, Mib > m_aliasIndex;
		std::map< std::string, Mib > m_MIMEIndex;
		std::mutex m_mutex;
    };
}//qor

#endif//QOR_PP_H_CODEPAGEREGISTRY
