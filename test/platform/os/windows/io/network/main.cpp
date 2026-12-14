// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <functional>

#include "src/qor/tdd/tdd.h"
#include "src/qor/module/module.h"
#include "src/framework/io/network/address.h"
#include "src/platform/os/windows/io/network/socket.h"
#include "src/platform/os/windows/io/network/addresshelpers.h"

//Windows.h includes winspool.h, whose SetPort macro shadows the Address accessor
#undef SetPort

using namespace qor;
using namespace qor::test;

namespace test_bthsocket {

    qor_pp_test_case (familyMappingRoundTrip)
    {
        using namespace qor::io::network;
        qor_pp_assert_that(win::Socket::AddressFamilyToWindows(sockets::eAddressFamily::AF_Bth) == AF_BTH).isTrue();
        qor_pp_assert_that(win::Socket::AddressFamilyFromWindows(AF_BTH) == sockets::eAddressFamily::AF_Bth).isTrue();
        qor_pp_assert_that(win::Socket::AddressFamilyToWindows(sockets::eAddressFamily::AF_INet) == AF_INET).isTrue();
        qor_pp_assert_that(win::Socket::AddressFamilyFromWindows(AF_INET) == sockets::eAddressFamily::AF_INet).isTrue();
    }

    qor_pp_test_case (bluetoothAddressSerialization)
    {
        using namespace qor::io::network;

        const qor::GUID serviceClassId{0x1105, 0x0000, 0x0000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x12, 0x34, 0x56}};
        Address address(sockets::eAddressFamily::AF_Bth);
        address.SetBluetoothAddress(0xAABBCCDDEEFFULL, serviceClassId, 5);

        sockaddr_storage storage;
        const int length = win::address_to_sockaddr(address, std::ref(storage));
        qor_pp_assert_that(length == static_cast<int>(sizeof(SOCKADDR_BTH))).isTrue();
        qor_pp_assert_that(length == 30).isTrue();

        const SOCKADDR_BTH& encoded = *reinterpret_cast<const SOCKADDR_BTH*>(&storage);
        qor_pp_assert_that(encoded.addressFamily == AF_BTH).isTrue();
        qor_pp_assert_that(encoded.btAddr == 0xAABBCCDDEEFFULL).isTrue();
        qor_pp_assert_that(encoded.port == 5).isTrue();
        qor_pp_assert_that(encoded.serviceClassId.Data1 == 0x1105).isTrue();

        Address decoded(sockets::eAddressFamily::AF_Bth);
        win::sockaddr_to_address(*reinterpret_cast<const sockaddr*>(&storage), static_cast<socklen_t>(length), decoded);
        qor_pp_assert_that(decoded.sa_family == static_cast<unsigned short>(sockets::eAddressFamily::AF_Bth)).isTrue();
        qor_pp_assert_that(decoded.GetBluetoothAddress() == 0xAABBCCDDEEFFULL).isTrue();
        qor_pp_assert_that(decoded.GetPort() == 5).isTrue();
        qor_pp_assert_that(decoded.sa.BluetoothAddress.serviceClassId == serviceClassId).isTrue();
    }

    qor_pp_test_case (ipv4AddressSerializationRoundTrip)
    {
        using namespace qor::io::network;

        Address address(sockets::eAddressFamily::AF_INet);
        address.SetIPV4Address(192, 168, 1, 5);
        address.SetPort(8080);

        sockaddr_storage storage;
        const int length = win::address_to_sockaddr(address, std::ref(storage));
        qor_pp_assert_that(length == static_cast<int>(sizeof(sockaddr_in))).isTrue();

        const SOCKADDR_IN& encoded = *reinterpret_cast<const SOCKADDR_IN*>(&storage);
        qor_pp_assert_that(encoded.sin_family == AF_INET).isTrue();
        qor_pp_assert_that(encoded.sin_port == htons(8080)).isTrue();

        Address decoded(sockets::eAddressFamily::AF_INet);
        win::sockaddr_to_address(*reinterpret_cast<const sockaddr*>(&storage), static_cast<socklen_t>(length), decoded);
        qor_pp_assert_that(decoded.GetPort() == 8080).isTrue();
        qor_pp_assert_that(decoded.GetIPV4Address() == "192.168.1.5").isTrue();
    }

    qor_pp_test_case (bluetoothPortAccessors)
    {
        using namespace qor::io::network;

        Address address(sockets::eAddressFamily::AF_Bth);
        address.SetBluetoothAddress(0x1ULL, qor::null_guid, 7);
        qor_pp_assert_that(address.GetBluetoothAddress() == 0x1ULL).isTrue();
        qor_pp_assert_that(address.GetPort() == 7).isTrue();

        address.SetPort(9);
        qor_pp_assert_that(address.GetPort() == 9).isTrue();
    }

}//test_bthsocket

int main(int argc, const char** argv, char**)
{
    return qor::test::Factory::Instance().main(argc, argv);
}

qor::Module& ThisModule(void)
{
    static qor::Module QORModule("Querysoft Open Runtime: Test Bluetooth Socket Module", qor_pp_module_ver_string);
    return QORModule;
}