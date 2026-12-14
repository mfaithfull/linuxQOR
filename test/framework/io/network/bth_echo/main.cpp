// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <WinSock2.h>
#include <system_error>

#include "src/qor/module/module.h"
#include "src/qor/memory/reference/newref.h"
#include "src/qor/flyers/error/errorbase.h"
#include "src/framework/io/network/sockets.h"
#include "src/framework/io/network/address.h"
#include "src/framework/io/network/socket.h"
#include "src/framework/io/network/socketdefs.h"

using namespace qor::io::network;

qor_pp_module_requires(Sockets);
qor_pp_module_requires(ICurrentThread);

int main(int argc, char** argv)
{
    std::cout.setf(std::ios_base::unitbuf);

    std::cout << "QOR BTH Echo Server\n";
    std::cout << "Listening on AF_Bth/BTHPROTO_RFCOMM...\n\n";
    std::cout.flush();

    // Initialize Winsock
    WSADATA wsaData;
    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsaResult != 0)
    {
        std::cerr << "WSAStartup failed with error: " << wsaResult << "\n";
        std::cerr.flush();
        return 1;
    }
    std::cout << "Winsock initialized\n";
    std::cout.flush();

    try
    {
        std::cout << "Creating socket...\n";
        std::cout.flush();

        // Create a Bluetooth socket
        sockets::eAddressFamily family = sockets::eAddressFamily::AF_Bth;
        sockets::eType type = sockets::eType::Sock_Stream;
        sockets::eProtocol protocol = sockets::eProtocol::BTHProto_RFCOMM;

        auto listener = qor::new_ref<Socket>(family, type, protocol);
        //Socket listener(family, type, protocol);
        std::cout << "Socket created\n";
        std::cout.flush();

        //Optional first argument overrides the bind Bluetooth address (hex). "0" binds
        //to btAddr=0 (any/local); the default is the MRSEBASTIAN radio address.
        unsigned long long bindAddr = 0x34cff6fbba4dULL;
        if(argc > 1)
        {
            bindAddr = std::strtoull(argv[1], nullptr, 16);
        }

        std::cout << "Binding to radio 0x" << std::hex << bindAddr << std::dec << " on channel 12 with OBEX service class...\n";
        std::cout.flush();

        // OBEX Object Push service class ID: 00001105-0000-1000-8000-00805F9B34FB
        qor::GUID obexServiceClassId{0x1105, 0x0000, 0x1000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB}};
        
        // Bind to the local radio's address on channel 12 with the OBEX service class
        Address bindAddress(static_cast<unsigned short>(family));
        bindAddress.SetBluetoothAddress(bindAddr, obexServiceClassId, 12);
        
        int bindResult = listener->Bind(bindAddress);
        std::cout << "Bind result: " << bindResult << "\n";
        std::cout.flush();
        
        if (bindResult != 0)
        {
            std::cerr << "Bind failed with error: " << bindResult << "\n";
            std::cerr << "Last error: " << listener->GetLastError() << "\n";
            std::cerr.flush();
            return 1;
        }

        std::cout << "Getting socket name...\n";
        std::cout.flush();

        // Get the assigned channel
        Address localAddress;
        listener->GetSockName(localAddress);
        std::cout << "Bound to channel: " << localAddress.GetPort() << "\n";
        std::cout << "Local Bluetooth address: 0x" << std::hex << localAddress.GetBluetoothAddress() << std::dec << "\n";
        std::cout.flush();

        std::cout << "Starting listen...\n";
        std::cout.flush();

        // Start listening
        int listenResult = listener->Listen(1);
        std::cout << "Listen result: " << listenResult << "\n";
        std::cout.flush();

        if (listenResult != 0)
        {
            std::cerr << "Listen failed with error: " << listenResult << "\n";
            std::cerr.flush();
            return 1;
        }

        std::cout << "Listening. Waiting for connections...\n";
        std::cout << "Connect from your phone to test.\n\n";
        std::cout.flush();

        // Accept loop
        while (true)
        {
            Address clientAddress(static_cast<unsigned short>(family));
            auto clientSocket = listener->Accept(clientAddress);

            if (!clientSocket)
            {
                std::cerr << "Accept failed\n";
                break;
            }

            std::cout << "Client connected!\n";
            std::cout << "Client address: 0x" << std::hex << clientAddress.GetBluetoothAddress() << std::dec << "\n";
            std::cout << "Client port: " << clientAddress.GetPort() << "\n";

            // Echo data back
            char buffer[4096];
            while (true)
            {
                int received = clientSocket->Receive(buffer, sizeof(buffer), 0);
                if (received <= 0)
                {
                    std::cout << "Client disconnected or error: " << received << "\n";
                    break;
                }

                std::cout << "Received " << received << " bytes: ";
                for (int i = 0; i < received; i++)
                {
                    std::cout << (int)(unsigned char)buffer[i] << " ";
                }
                std::cout << "\n";

                // Echo back
                int sent = clientSocket->Send(buffer, received);
                std::cout << "Sent " << sent << " bytes back\n";
            }

            std::cout << "Client session ended. Waiting for next connection...\n\n";
        }

        return 0;
    }
    catch (const qor::ErrorBase& e)
    {
        std::cerr << "QOR Error: " << e.what().Content() << "\n";
        std::cerr.flush();
        WSACleanup();
        return 1;
    }
    catch (const std::system_error& e)
    {
        std::cerr << "System error: " << e.what() << "\n";
        std::cerr << "Error code: " << e.code() << "\n";
        std::cerr.flush();
        WSACleanup();
        return 1;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr.flush();
        WSACleanup();
        return 1;
    }
    catch (...)
    {
        std::cerr << "Unknown error\n";
        std::cerr.flush();
        WSACleanup();
        return 1;
    }
}

qor::Module& ThisModule(void)
{
    static qor::Module QORModule("Querysoft Open Runtime: Test BTH Echo Server Module", qor_pp_module_ver_string);
    return QORModule;
}