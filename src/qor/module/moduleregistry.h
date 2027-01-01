// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/module/moduleregistry.md

#ifndef QOR_PP_H_MODULEREGISTRY
#define QOR_PP_H_MODULEREGISTRY

#include <vector>
#include <algorithm>
#include "module.h"

namespace qor{

    class ModuleRegistry final
	{
	public:

		inline ModuleRegistry() noexcept = default;

        inline constexpr ~ModuleRegistry() noexcept
        {
            m_Modules.erase(m_Modules.cbegin(), m_Modules.cend());
        }

		inline constexpr void Register(Module& module)
		{
            m_Modules.emplace_back(&module);
		}

		inline constexpr void Unregister(Module& module) noexcept
		{
            //std::find is not explicitly noexcept because it can rely on
            //user provided comparators for elements at iterators.
            //In this case all comparators are built in pointer comparators
            //ergo we can be noexcept.
            auto it = std::find(m_Modules.begin(), m_Modules.end(), &module);
            if(it != m_Modules.end())
            {
                m_Modules.erase(it);
            }
		}

        inline constexpr void VisitModules(void(f)(const Module*))
        {
            std::for_each(m_Modules.begin(), m_Modules.end(), f);
        }

    private:

        std::vector<Module*> m_Modules;

        ModuleRegistry(const ModuleRegistry&) = delete;
	};

}//qor

#endif//QOR_PP_H_MODULEREGISTRY
