// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "obexadvertise.h"

#include "src/framework/app/role/irole.h"
#include "src/framework/io/bluetooth/deviceservice.h"
#include "src/framework/io/bluetooth/types.h"
#include "src/qor/flyers/error/error.h"

using namespace qor;
using namespace qor::io;
using namespace qor::io::bluetooth;

void ObexAdvertise::Setup()
{
    auto deviceService = m_Role->GetFeature<DeviceService>();
    if(deviceService.IsNull())
    {
        warning("DeviceService feature not found; the OBEX service will not be advertised.");
        return;
    }

    BluetoothLocalServiceInfo service;
    service.serviceId = ObexOppServiceClassId;
    service.name = m_serviceName;
    service.instance = 0;
    service.enabled = true;

    if(!deviceService->RegisterLocalService(service))
    {
        warning("Could not advertise the OBEX Object Push service class over SDP.");
    }
}

void ObexAdvertise::Shutdown()
{
    auto deviceService = m_Role->GetFeature<DeviceService>();
    if(deviceService.IsNotNull())
    {
        deviceService->UnregisterLocalService(ObexOppServiceClassId, 0);
    }
}