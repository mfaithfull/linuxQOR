// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/classinfo.md

#include "src/configuration/configuration.h"

#include <algorithm>
#include <string>
#include <vector>

#include "bufferlengthhandler.h"
#include "classinfo.h"
#include "deviceinfo.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//The machine-qualified Ex variants fold into the base wide-only method as a trailing optional
	//machineName parameter (D161 section 1): the Ex call runs only when machineName is non-null and
	//non-empty, else the base call. The SDK Reserved parameters are dropped (passed null).

	static const wchar_t* MachineNameParam(const std::wstring* machineName)
	{
		return (machineName != nullptr && !machineName->empty()) ? machineName->c_str() : nullptr;
	}

	//File-local marshalling helpers for the class property surface, duplicated from deviceinfo.cpp per
	//the D159 section 1 precedent (a file-local copy rather than a shared header). qor::GUID and ::GUID
	//are field-for-field identical layout, so the key structs cross the boundary by reinterpret_cast.
	//DEVPROPTYPE numbering differs from REG_* numbering, so SetupDiGetClassProperty results are mapped
	//before decoding, while class registry property codes cast directly to RegPropertyType.

	static ::DEVPROPKEY ToNativeDevPropKey(const qor::platform::win::DevPropKey& key)
	{
		::DEVPROPKEY native;
		native.fmtid = *reinterpret_cast<const ::GUID*>(&key.FmtId);
		native.pid = key.Pid;
		return native;
	}

	static qor::platform::win::DevPropKey ToPortableDevPropKey(const ::DEVPROPKEY& key)
	{
		qor::platform::win::DevPropKey portable;
		portable.FmtId = *reinterpret_cast<const qor::GUID*>(&key.fmtid);
		portable.Pid = key.pid;
		return portable;
	}

	static qor::platform::win::RegPropertyType MapDevPropTypeToRegType(::DEVPROPTYPE type)
	{
		switch (type)
		{
			case DEVPROP_TYPE_NULL:
				return qor::platform::win::RegNone;
			case DEVPROP_TYPE_STRING:
				return qor::platform::win::RegSz;
			case DEVPROP_TYPE_STRING_LIST:
				return qor::platform::win::RegMultiSz;
			case DEVPROP_TYPE_INT32:
			case DEVPROP_TYPE_UINT32:
				return qor::platform::win::RegDword;
			case DEVPROP_TYPE_INT64:
			case DEVPROP_TYPE_UINT64:
				return qor::platform::win::RegQword;
			case DEVPROP_TYPE_BYTE:
			case DEVPROP_TYPE_BINARY:
				return qor::platform::win::RegBinary;
			default:
				return qor::platform::win::RegNone;
		}
	}

	static void DecodeRegProperty(RegProperty& result, qor::platform::win::RegPropertyType type,
		const std::vector<uint8_t>& buffer, DWORD size)
	{
		result.type = type;
		switch (type)
		{
			case qor::platform::win::RegSz:
			case qor::platform::win::RegExpandSz:
			case qor::platform::win::RegMultiSz:
			{
				size_t chars = size / sizeof(wchar_t);
				if (chars > 0)
				{
					result.text.assign(reinterpret_cast<const wchar_t*>(buffer.data()), chars);
				}
				break;
			}
			case qor::platform::win::RegBinary:
			{
				result.binary.assign(buffer.begin(), buffer.begin() + size);
				break;
			}
			case qor::platform::win::RegDword:
			case qor::platform::win::RegQword:
			{
				if (size >= sizeof(unsigned long))
				{
					result.numeric = *reinterpret_cast<const unsigned long*>(buffer.data());
				}
				break;
			}
			default:
				break;
		}
	}

	static ::DEVPROPTYPE EncodeRegProperty(const RegProperty& property, std::vector<uint8_t>& buffer)
	{
		buffer.clear();
		switch (property.type)
		{
			case qor::platform::win::RegSz:
			case qor::platform::win::RegExpandSz:
			case qor::platform::win::RegMultiSz:
			{
				//resize zero-fills, so the terminating wchar_t stays NUL after the text is copied.
				buffer.resize(property.text.size() * sizeof(wchar_t) + sizeof(wchar_t));
				if (!property.text.empty())
				{
					std::copy(property.text.begin(), property.text.end(), reinterpret_cast<wchar_t*>(buffer.data()));
				}
				return property.type == qor::platform::win::RegMultiSz ?
					static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_STRING_LIST) : static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_STRING);
			}
			case qor::platform::win::RegDword:
			{
				unsigned long value = property.numeric;
				buffer.resize(sizeof(value));
				std::copy(reinterpret_cast<const uint8_t*>(&value), reinterpret_cast<const uint8_t*>(&value) + sizeof(value), buffer.begin());
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_UINT32);
			}
			case qor::platform::win::RegQword:
			{
				unsigned long long value = property.numeric;
				buffer.resize(sizeof(value));
				std::copy(reinterpret_cast<const uint8_t*>(&value), reinterpret_cast<const uint8_t*>(&value) + sizeof(value), buffer.begin());
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_UINT64);
			}
			case qor::platform::win::RegBinary:
			{
				buffer = property.binary;
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_BINARY);
			}
			default:
				return static_cast<::DEVPROPTYPE>(DEVPROP_TYPE_NULL);
		}
	}

	//Two-pass wide string read: the probe (null buffer, zero size) reports RequiredSize under
	//ExpectedBufferLengthHandler, which swallows the recoverable ERROR_INSUFFICIENT_BUFFER so the sizing
	//probe populates RequiredSize; a genuine failure still propagates. The buffer is then allocated at
	//that size and the read retried. RequiredSize for these wide string reads is in characters.
	template <typename Read>
	static std::wstring ReadWideString(Read read)
	{
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			read(nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			return std::wstring();
		}
		std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
		if (read(buffer.data(), requiredSize + 1, &requiredSize))
		{
			return std::wstring(buffer.data());
		}
		return std::wstring();
	}

	//Two-pass GUID array read: the probe (null array, zero count) reports RequiredSize (the GUID count)
	//under ExpectedBufferLengthHandler; the array is then allocated at that count and filled.
	template <typename Read>
	static std::vector<qor::GUID> ReadGuidArray(Read read)
	{
		std::vector<qor::GUID> guids;
		DWORD requiredCount = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			read(nullptr, 0, &requiredCount);
		}
		if (requiredCount == 0)
		{
			return guids;
		}
		std::vector<::GUID> nativeGuids(requiredCount);
		if (read(nativeGuids.data(), requiredCount, &requiredCount))
		{
			guids.reserve(requiredCount);
			for (DWORD i = 0; i < requiredCount; ++i)
			{
				guids.push_back(*reinterpret_cast<const qor::GUID*>(&nativeGuids[i]));
			}
		}
		return guids;
	}

	//Slice 1: the three folded lookups (class information 6 + Ex 6, D161 section 1). All host-dependent
	//- compile-verified only (D161 section 6).

	std::wstring ClassInfo::ClassNameFromGuid(const qor::GUID& classGuid, const std::wstring* machineName)
	{
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		const wchar_t* machine = MachineNameParam(machineName);
		if (machine != nullptr)
		{
			return ReadWideString([&nativeGuid, machine](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
			{
				return qor::win::api::SetupApi::SetupDiClassNameFromGuidExW(&nativeGuid, buffer, size, requiredSize, machine, nullptr) != FALSE;
			});
		}
		return ReadWideString([&nativeGuid](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupDiClassNameFromGuidW(&nativeGuid, buffer, size, requiredSize) != FALSE;
		});
	}

	std::vector<qor::GUID> ClassInfo::ClassGuidsFromName(const std::wstring& className, const std::wstring* machineName)
	{
		const wchar_t* machine = MachineNameParam(machineName);
		if (machine != nullptr)
		{
			return ReadGuidArray([&className, machine](::GUID* array, DWORD count, DWORD* requiredCount) -> bool
			{
				return qor::win::api::SetupApi::SetupDiClassGuidsFromNameExW(className.c_str(), array, count, requiredCount, machine, nullptr) != FALSE;
			});
		}
		return ReadGuidArray([&className](::GUID* array, DWORD count, DWORD* requiredCount) -> bool
		{
			return qor::win::api::SetupApi::SetupDiClassGuidsFromNameW(className.c_str(), array, count, requiredCount) != FALSE;
		});
	}

	std::wstring ClassInfo::GetClassDescription(const qor::GUID& classGuid, const std::wstring* machineName)
	{
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		const wchar_t* machine = MachineNameParam(machineName);
		if (machine != nullptr)
		{
			return ReadWideString([&nativeGuid, machine](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
			{
				return qor::win::api::SetupApi::SetupDiGetClassDescriptionExW(&nativeGuid, buffer, size, requiredSize, machine, nullptr) != FALSE;
			});
		}
		return ReadWideString([&nativeGuid](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupDiGetClassDescriptionW(&nativeGuid, buffer, size, requiredSize) != FALSE;
		});
	}

	//Slice 2: INF class lookup and class information list. BuildClassInfoList is the D161 section 6 live
	//case (succeeds on any host, emptiness tolerated); GetINFClass is INF-file dependent -
	//compile-verified only.

	InfClassInfo ClassInfo::GetINFClass(const std::wstring& infName)
	{
		InfClassInfo result;
		::GUID classGuid;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetINFClassW(infName.c_str(), &classGuid, nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			return result;
		}
		std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
		if (qor::win::api::SetupApi::SetupDiGetINFClassW(infName.c_str(), &classGuid, buffer.data(), requiredSize + 1, &requiredSize))
		{
			result.ClassGuid = *reinterpret_cast<const qor::GUID*>(&classGuid);
			result.ClassName.assign(buffer.data());
		}
		return result;
	}

	std::vector<qor::GUID> ClassInfo::BuildClassInfoList(unsigned long flags, const std::wstring* machineName)
	{
		const wchar_t* machine = MachineNameParam(machineName);
		if (machine != nullptr)
		{
			return ReadGuidArray([&flags, machine](::GUID* array, DWORD count, DWORD* requiredCount) -> bool
			{
				return qor::win::api::SetupApi::SetupDiBuildClassInfoListExW(static_cast<DWORD>(flags), array, count, requiredCount, machine, nullptr) != FALSE;
			});
		}
		return ReadGuidArray([&flags](::GUID* array, DWORD count, DWORD* requiredCount) -> bool
		{
			return qor::win::api::SetupApi::SetupDiBuildClassInfoList(static_cast<DWORD>(flags), array, count, requiredCount) != FALSE;
		});
	}

	//Slice 3: the class property surface (+Ex fold). SetClassProperty mutates - compile-verified only
	//(D151); the readers are host-dependent - compile-verified only (D161 section 6).

	std::vector<qor::platform::win::DevPropKey> ClassInfo::GetClassPropertyKeys(const qor::GUID& classGuid, const std::wstring* machineName)
	{
		std::vector<qor::platform::win::DevPropKey> keys;
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		const wchar_t* machine = MachineNameParam(machineName);
		DWORD requiredCount = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			if (machine != nullptr)
			{
				qor::win::api::SetupApi::SetupDiGetClassPropertyKeysExW(&nativeGuid, nullptr, 0, &requiredCount, 0, machine, nullptr);
			}
			else
			{
				qor::win::api::SetupApi::SetupDiGetClassPropertyKeys(&nativeGuid, nullptr, 0, &requiredCount, 0);
			}
		}
		if (requiredCount == 0)
		{
			return keys;
		}
		std::vector<::DEVPROPKEY> nativeKeys(requiredCount);
		bool read;
		if (machine != nullptr)
		{
			read = qor::win::api::SetupApi::SetupDiGetClassPropertyKeysExW(&nativeGuid, nativeKeys.data(), requiredCount, &requiredCount, 0, machine, nullptr);
		}
		else
		{
			read = qor::win::api::SetupApi::SetupDiGetClassPropertyKeys(&nativeGuid, nativeKeys.data(), requiredCount, &requiredCount, 0);
		}
		if (read)
		{
			keys.reserve(requiredCount);
			for (DWORD i = 0; i < requiredCount; ++i)
			{
				keys.push_back(ToPortableDevPropKey(nativeKeys[i]));
			}
		}
		return keys;
	}

	RegProperty ClassInfo::GetClassProperty(const qor::GUID& classGuid, const qor::platform::win::DevPropKey& key, const std::wstring* machineName)
	{
		RegProperty result;
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		::DEVPROPKEY nativeKey = ToNativeDevPropKey(key);
		const wchar_t* machine = MachineNameParam(machineName);
		::DEVPROPTYPE propertyType = 0;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			if (machine != nullptr)
			{
				qor::win::api::SetupApi::SetupDiGetClassPropertyExW(&nativeGuid, &nativeKey, &propertyType, nullptr, 0, &requiredSize, 0, machine, nullptr);
			}
			else
			{
				qor::win::api::SetupApi::SetupDiGetClassPropertyW(&nativeGuid, &nativeKey, &propertyType, nullptr, 0, &requiredSize, 0);
			}
		}
		if (requiredSize == 0)
		{
			//The class property key is not present: RegNone.
			return result;
		}
		std::vector<uint8_t> buffer(requiredSize);
		bool read;
		if (machine != nullptr)
		{
			read = qor::win::api::SetupApi::SetupDiGetClassPropertyExW(&nativeGuid, &nativeKey, &propertyType, buffer.data(), requiredSize, &requiredSize, 0, machine, nullptr);
		}
		else
		{
			read = qor::win::api::SetupApi::SetupDiGetClassPropertyW(&nativeGuid, &nativeKey, &propertyType, buffer.data(), requiredSize, &requiredSize, 0);
		}
		if (read)
		{
			DecodeRegProperty(result, MapDevPropTypeToRegType(propertyType), buffer, requiredSize);
		}
		return result;
	}

	bool ClassInfo::SetClassProperty(const qor::GUID& classGuid, const qor::platform::win::DevPropKey& key, const RegProperty& property, unsigned long flags, const std::wstring* machineName)
	{
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		::DEVPROPKEY nativeKey = ToNativeDevPropKey(key);
		std::vector<uint8_t> buffer;
		::DEVPROPTYPE propertyType = EncodeRegProperty(property, buffer);
		const wchar_t* machine = MachineNameParam(machineName);
		if (machine != nullptr)
		{
			return qor::win::api::SetupApi::SetupDiSetClassPropertyExW(&nativeGuid, &nativeKey, propertyType, buffer.data(),
				static_cast<DWORD>(buffer.size()), static_cast<DWORD>(flags), machine, nullptr) != FALSE;
		}
		return qor::win::api::SetupApi::SetupDiSetClassPropertyW(&nativeGuid, &nativeKey, propertyType, buffer.data(),
			static_cast<DWORD>(buffer.size()), static_cast<DWORD>(flags)) != FALSE;
	}

	//Slice 4: class reg keys and class registry property. OpenClassRegKey returns the RegKey close-handle
	//RAII (D148); a null HKEY folds into a null RegKey. Both registry-property readers are host-dependent
	//and the writer mutates - compile-verified only (D151 + D161 section 6).

	RegKey ClassInfo::OpenClassRegKey(const qor::GUID& classGuid, unsigned long access, const std::wstring* machineName)
	{
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		const wchar_t* machine = MachineNameParam(machineName);
		HKEY hKey;
		if (machine != nullptr)
		{
			hKey = qor::win::api::SetupApi::SetupDiOpenClassRegKeyExW(&nativeGuid, static_cast<REGSAM>(access), 0, machine, nullptr);
		}
		else
		{
			hKey = qor::win::api::SetupApi::SetupDiOpenClassRegKey(&nativeGuid, static_cast<REGSAM>(access));
		}
		return RegKey(hKey);
	}

	RegProperty ClassInfo::GetClassRegistryProperty(const qor::GUID& classGuid, unsigned long propertyCode, const std::wstring* machineName)
	{
		RegProperty result;
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		const wchar_t* machine = MachineNameParam(machineName);
		DWORD propertyRegDataType = 0;
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupDiGetClassRegistryPropertyW(&nativeGuid, static_cast<DWORD>(propertyCode),
				&propertyRegDataType, nullptr, 0, &requiredSize, machine, nullptr);
		}
		if (requiredSize == 0)
		{
			//The registry property is not present on this class: RegNone.
			return result;
		}
		std::vector<uint8_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetClassRegistryPropertyW(&nativeGuid, static_cast<DWORD>(propertyCode),
			&propertyRegDataType, buffer.data(), requiredSize, &requiredSize, machine, nullptr))
		{
			//Registry property codes are REG_* values and cast directly to RegPropertyType.
			DecodeRegProperty(result, static_cast<qor::platform::win::RegPropertyType>(propertyRegDataType), buffer, requiredSize);
		}
		return result;
	}

	bool ClassInfo::SetClassRegistryProperty(const qor::GUID& classGuid, unsigned long propertyCode, const RegProperty& property, const std::wstring* machineName)
	{
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		const wchar_t* machine = MachineNameParam(machineName);
		std::vector<uint8_t> buffer;
		//The registry setter takes no type parameter - the encoded DEVPROPTYPE is unused - and a failed
		//set is a genuine error, so no handler is pushed; the api_layer's CheckReturn surfaces it.
		EncodeRegProperty(property, buffer);
		return qor::win::api::SetupApi::SetupDiSetClassRegistryPropertyW(&nativeGuid, static_cast<DWORD>(propertyCode),
			buffer.data(), static_cast<DWORD>(buffer.size()), machine, nullptr) != FALSE;
	}

}}}}//qor::io::win::devices