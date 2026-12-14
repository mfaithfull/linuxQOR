// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/network/address.md

#include "src/configuration/configuration.h"
#include "src/framework/parallel/thread/thread.h"
#include "address.h"

#ifdef WIN32
#   include <winsock2.h>
#undef SetPort
#endif

#if(qor_pp_os_target == qor_pp_os_linux)
#   include <arpa/inet.h>
#endif

namespace qor{ namespace io { namespace network{

    Address::Address()
    {
        sa_family = 0;
        memset(sa.sa_data, 0, 30);
    }

    Address::Address(unsigned short AddressFamily) : Address()
    {
        sa_family = AddressFamily;
    }

    Address::Address(const Address& src) :
        sa_family(src.sa_family),
        sa(src.sa)
    { }

    Address& Address::operator = (const Address& src)
    {
        if(&src != this)
        {
            sa_family = src.sa_family;
            sa = src.sa;
        }
        return *this;
    }

    Address::~Address() = default;

    void Address::SetIPV4Address(unsigned char a, unsigned char b, unsigned char c, unsigned char d)
    {
        sa.IPAddress.sin_addr.S_un.b.s_b1 = a;
        sa.IPAddress.sin_addr.S_un.b.s_b2 = b;
        sa.IPAddress.sin_addr.S_un.b.s_b3 = c;
        sa.IPAddress.sin_addr.S_un.b.s_b4 = d;
    }

    std::string Address::GetIPV4Address() const
    {
        if(sa_family != static_cast<unsigned short>(sockets::eAddressFamily::AF_INet))
        {
            return std::string();
        }
        return std::format("{0}.{1}.{2}.{3}",
            sa.IPAddress.sin_addr.S_un.b.s_b1,
            sa.IPAddress.sin_addr.S_un.b.s_b2,
            sa.IPAddress.sin_addr.S_un.b.s_b3,
            sa.IPAddress.sin_addr.S_un.b.s_b4);
    }

    void Address::SetBluetoothAddress(uint64_t btAddr, const qor::GUID& serviceClassId, unsigned long port)
    {
        sa.BluetoothAddress.btAddr = btAddr;
        sa.BluetoothAddress.serviceClassId = serviceClassId;
        sa.BluetoothAddress.port = port;
    }

    uint64_t Address::GetBluetoothAddress() const
    {
        return sa.BluetoothAddress.btAddr;
    }

    void Address::SetPort(unsigned short port)
    {
        if(sa_family == static_cast<unsigned short>(sockets::eAddressFamily::AF_Bth))
        {
            //RFCOMM channels and L2CAP PSMs are stored in host order (design U7)
            sa.BluetoothAddress.port = port;
        }
        else
        {
            sa.IPAddress.sin_port = ::htons(static_cast<uint16_t>(port));
        }
    }

    unsigned short Address::GetPort() const
    {
        if(sa_family == static_cast<unsigned short>(sockets::eAddressFamily::AF_Bth))
        {
            return static_cast<unsigned short>(sa.BluetoothAddress.port);
        }
        return ::ntohs(sa.IPAddress.sin_port);
    }

}}}//qor::io::network
