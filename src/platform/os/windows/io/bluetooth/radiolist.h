// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radiolist.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOLIST
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOLIST

#include <cstddef>
#include <vector>

#include "src/platform/os/windows/common/handles/handle.h"
#include "radioinfo.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//RAII anchor over the bthprops.cpl radio enumeration: owns the HBLUETOOTH_RADIO_FIND
	//session handle and the copied radio records; RadioInfo descriptors read through it.
	//The enumeration session is opened by the constructor, the per-radio handles are closed
	//there, and the session handle is closed by the destructor (DeviceInfoList pattern).
	class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) RadioList
	{
	public:

		RadioList();
		~RadioList();

		size_t RadioCount() const;

		RadioInfo At(size_t index);

		RadioList(const RadioList&) = delete;
		RadioList& operator=(const RadioList&) = delete;

		RadioList(RadioList&& src) noexcept;
		RadioList& operator=(RadioList&& src) noexcept;

	private:

		//RadioInfo's property accessors read the stored record at the descriptor's index.
		friend class RadioInfo;

		std::vector<RadioInfoData> m_radios;
		qor::platform::win::PrimitiveHandle m_findHandle;
	};

}}}}//qor::io::win::bluetooth

#endif//QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOLIST