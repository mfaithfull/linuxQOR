// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/network/addresshelpers.md

#ifndef QOR_PP_H_PLATFORM_NETWORK_WINDOWS_ADDRESSHELPERS
#define QOR_PP_H_PLATFORM_NETWORK_WINDOWS_ADDRESSHELPERS

#include <cstring>
#include <cassert>

#include <WinSock2.h>
#include <WS2tcpip.h>
#include <MSWSock.h>
#include <Windows.h>
#include <ws2bth.h>

#include "src/framework/io/network/address.h"
#include "src/framework/io/network/ipendpoint.h"

namespace qor { namespace io{ namespace network { namespace win {

	inline network::IPEndpoint sockaddr_to_ip_endpoint(const sockaddr& address) noexcept
	{
		if (address.sa_family == AF_INET)
		{
			SOCKADDR_IN ipv4Address;
			std::memcpy(&ipv4Address, &address, sizeof(ipv4Address));

			std::uint8_t addressBytes[4];
			std::memcpy(addressBytes, &ipv4Address.sin_addr, 4);

			return network::IPv4Endpoint{
				network::IPv4Address{ addressBytes },
				ntohs(ipv4Address.sin_port)
			};
		}
		else
		{
			assert(address.sa_family == AF_INET6);

			SOCKADDR_IN6 ipv6Address;
			std::memcpy(&ipv6Address, &address, sizeof(ipv6Address));

			return network::IPv6Endpoint{
				network::IPv6Address{ ipv6Address.sin6_addr.u.Byte },
				ntohs(ipv6Address.sin6_port)
			};
		}
	}

	inline int ip_endpoint_to_sockaddr(const network::IPEndpoint& endPoint, std::reference_wrapper<sockaddr_storage> address) noexcept
	{
		if (endPoint.is_ipv4())
		{
			const auto& ipv4EndPoint = endPoint.to_ipv4();

			SOCKADDR_IN ipv4Address;
			ipv4Address.sin_family = AF_INET;
			std::memcpy(&ipv4Address.sin_addr, ipv4EndPoint.address().bytes(), 4);
			ipv4Address.sin_port = htons(ipv4EndPoint.port());
			std::memset(&ipv4Address.sin_zero, 0, sizeof(ipv4Address.sin_zero));

			std::memcpy(&address.get(), &ipv4Address, sizeof(ipv4Address));

			return sizeof(SOCKADDR_IN);
		}
		else
		{
			const auto& ipv6EndPoint = endPoint.to_ipv6();

			SOCKADDR_IN6 ipv6Address;
			ipv6Address.sin6_family = AF_INET6;
			std::memcpy(&ipv6Address.sin6_addr, ipv6EndPoint.address().bytes(), 16);
			ipv6Address.sin6_port = htons(ipv6EndPoint.port());
			ipv6Address.sin6_flowinfo = 0;
			ipv6Address.sin6_scope_struct = SCOPEID_UNSPECIFIED_INIT;

			std::memcpy(&address.get(), &ipv6Address, sizeof(ipv6Address));

			return sizeof(SOCKADDR_IN6);
		}
	}

	//Family-dispatching Address <-> sockaddr conversion. Bluetooth ports are stored in
	//host order (design U7); IPv4 ports keep the network order Address::SetPort writes.
	inline int address_to_sockaddr(const network::Address& address, std::reference_wrapper<sockaddr_storage> out) noexcept
	{
		if (address.sa_family == static_cast<unsigned short>(network::sockets::eAddressFamily::AF_Bth))
		{
			SOCKADDR_BTH bluetoothAddress;
			bluetoothAddress.addressFamily = AF_BTH;
			bluetoothAddress.btAddr = address.sa.BluetoothAddress.btAddr;
			std::memcpy(&bluetoothAddress.serviceClassId, &address.sa.BluetoothAddress.serviceClassId, sizeof(GUID));
			bluetoothAddress.port = address.sa.BluetoothAddress.port;

			std::memcpy(&out.get(), &bluetoothAddress, sizeof(bluetoothAddress));

			return sizeof(SOCKADDR_BTH);
		}

		SOCKADDR_IN ipv4Address;
		std::memset(&ipv4Address, 0, sizeof(ipv4Address));
		ipv4Address.sin_family = AF_INET;
		ipv4Address.sin_addr.S_un.S_addr = address.sa.IPAddress.sin_addr.S_un.S_addr;
		ipv4Address.sin_port = address.sa.IPAddress.sin_port;

		std::memcpy(&out.get(), &ipv4Address, sizeof(ipv4Address));

		return sizeof(SOCKADDR_IN);
	}

	inline void sockaddr_to_address(const sockaddr& address, socklen_t length, network::Address& out) noexcept
	{
		out.sa_family = static_cast<unsigned short>(address.sa_family);

		if (address.sa_family == AF_BTH)
		{
			SOCKADDR_BTH bluetoothAddress;
			std::memcpy(&bluetoothAddress, &address, sizeof(bluetoothAddress));

			out.sa.BluetoothAddress.btAddr = bluetoothAddress.btAddr;
			std::memcpy(&out.sa.BluetoothAddress.serviceClassId, &bluetoothAddress.serviceClassId, sizeof(GUID));
			out.sa.BluetoothAddress.port = bluetoothAddress.port;
		}
		else
		{
			//Copy the address payload (past the 2-byte family) into the union
			const std::size_t payloadLength = length > sizeof(short) ? length - sizeof(short) : 0;
			std::memcpy(out.sa.sa_data, reinterpret_cast<const char*>(&address) + sizeof(short),
				payloadLength < sizeof(out.sa.sa_data) ? payloadLength : sizeof(out.sa.sa_data));
		}
	}

	//The Win32 GUID and qor::GUID layouts are field-for-field identical
	inline void win_guid_to_qor_guid(const GUID& source, qor::GUID& destination) noexcept
	{
		std::memcpy(&destination, &source, sizeof(GUID));
	}

	inline void qor_guid_to_win_guid(const qor::GUID& source, GUID& destination) noexcept
	{
		std::memcpy(&destination, &source, sizeof(GUID));
	}

}}}}//qor::io::network::win

#endif//QOR_PP_H_PLATFORM_NETWORK_WINDOWS_ADDRESSHELPERS