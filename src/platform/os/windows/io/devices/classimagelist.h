// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/classimagelist.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_CLASSIMAGELIST
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_CLASSIMAGELIST

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/instance/singleton.h"
#include "src/qor/memory/reference/reference.h"

namespace qor { namespace io { namespace win { namespace devices {

	//ClassImageList: singleton facade over the OS-owned SP_CLASSIMAGELIST_DATA (design section 4.8). The
	//singleton lazily initializes over SetupDiGetClassImageList; the SP_CLASSIMAGELIST_DATA state is owned by
	//the singleton but held opaquely (the SDK type never crosses the portable-header boundary). The Ex and
	//Destroy members are owned but not re-exposed (D160 section 2 - destroy is documented caller-optional and
	//never called; the list is OS-owned for the process lifetime). IndexOf and BitmapIndex are compile-verified
	//only (D160 section 5 - results depend on the OS image-list content). No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) ClassImageList
	{
	public:

		ClassImageList();
		~ClassImageList();

		ClassImageList(const ClassImageList&) = delete;
		ClassImageList& operator=(const ClassImageList&) = delete;

		//Index of the class image for a class GUID over SetupDiGetClassImageIndex. Compile-verified only.
		int IndexOf(const qor::GUID& classGuid);

		//Bitmap (mini icon) index for a class GUID over SetupDiGetClassBitmapIndex. Compile-verified only.
		int BitmapIndex(const qor::GUID& classGuid);

	private:

		//Opaque owner of the SP_CLASSIMAGELIST_DATA state (heap-allocated in the .cpp; the SDK type is never
		//named in this header).
		void* m_data;
	};

}}}} //qor::io::win::devices

namespace qor {
	qor_pp_declare_instancer_of(io::win::devices::ClassImageList, SingletonInstancer);
	qor_pp_module_interface(QOR_WINDOWSDEVICES) ref_of<io::win::devices::ClassImageList>::type TheClassImageList();
}//qor

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_CLASSIMAGELIST