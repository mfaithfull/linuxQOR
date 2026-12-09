// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/classimagelist.md

#include "src/configuration/configuration.h"

#include "classimagelist.h"
#include "src/qor/memory/reference/newref.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor {

	//TheClassImageList() accessor - the SingletonInstancer gives out the one instance; the first call
	//constructs it (running the lazy-initialization constructor over SetupDiGetClassImageList). Follows the
	//qor::platform::ThePlatform() precedent (src/platform/platform.cpp:12-15).
	qor_pp_module_interface(QOR_WINDOWSDEVICES) ref_of<io::win::devices::ClassImageList>::type TheClassImageList()
	{
		return new_ref<io::win::devices::ClassImageList>();
	}

}//qor

namespace qor { namespace io { namespace win { namespace devices {

	//Lifecycle. The constructor lazily initializes over SetupDiGetClassImageList (design section 4.8); the
	//SP_CLASSIMAGELIST_DATA is owned by the singleton but held opaquely (the SDK type never crosses the
	//portable-header boundary). The image list is OS-owned for the process lifetime and
	//SetupDiDestroyClassImageList is not called (D160 section 2); the destructor frees our own wrapper struct.

	ClassImageList::ClassImageList()
	{
		m_data = new ::SP_CLASSIMAGELIST_DATA();
		auto* data = static_cast<::SP_CLASSIMAGELIST_DATA*>(m_data);
		data->cbSize = static_cast<DWORD>(sizeof(::SP_CLASSIMAGELIST_DATA));
		qor::win::api::SetupApi::SetupDiGetClassImageList(data);
	}

	ClassImageList::~ClassImageList()
	{
		//No destruction of the image list: it is OS-owned for the process lifetime and
		//SetupDiDestroyClassImageList is not called (D160 section 2). Free our own wrapper struct only.
		delete static_cast<::SP_CLASSIMAGELIST_DATA*>(m_data);
		m_data = nullptr;
	}

	//IndexOf and BitmapIndex are compile-verified only (D160 section 5 - results depend on the OS
	//image-list content; the unknown-GUID failure path is not shape-assertable).

	int ClassImageList::IndexOf(const qor::GUID& classGuid)
	{
		int imageIndex = -1;
		qor::win::api::SetupApi::SetupDiGetClassImageIndex(
			static_cast<::PSP_CLASSIMAGELIST_DATA>(m_data),
			reinterpret_cast<const ::GUID*>(&classGuid),
			&imageIndex);
		return imageIndex;
	}

	int ClassImageList::BitmapIndex(const qor::GUID& classGuid)
	{
		int miniIconIndex = -1;
		qor::win::api::SetupApi::SetupDiGetClassBitmapIndex(
			reinterpret_cast<const ::GUID*>(&classGuid),
			&miniIconIndex);
		return miniIconIndex;
	}

}}}} //qor::io::win::devices