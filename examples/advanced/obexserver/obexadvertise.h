// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_EXAMPLES_OBEXSERVER_OBEXADVERTISE
#define QOR_PP_H_EXAMPLES_OBEXSERVER_OBEXADVERTISE

#include <string>

#include "src/framework/app/role/ifeature.h"
#include "src/qor/essentials/datastructures/guid.h"

//Role Feature advertising the OBEX Object Push service class over SDP so
//remote devices can discover it (OBEX design 7 step 2). Added after the
//DeviceService feature so the platform implementation exists when Setup
//registers; Shutdown unregisters before the listener closes (step 5).

class ObexAdvertise : public qor::app::IFeature
{
public:

    virtual void Setup() override;
    virtual void Shutdown() override;

    void SetServiceName(const std::wstring& name) { m_serviceName = name; }

private:

    std::wstring m_serviceName{L"QOR OBEX Server"};
};

//OBEX Object Push service class: 00001105-0000-1000-8000-00805F9B34FB
constexpr qor::GUID ObexOppServiceClassId = {0x1105, 0x0000, 0x1000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB}};
constexpr qor::GUID ObexAdvertiseFeatureGUID = {0x5d2a9e37, 0x8f41, 0x4c6b, {0xa2, 0x77, 0x19, 0x5e, 0xc8, 0x40, 0x6d, 0x2f}};
namespace qor { qor_pp_declare_guid_of(ObexAdvertise, ObexAdvertiseFeatureGUID); }//qor

#endif//QOR_PP_H_EXAMPLES_OBEXSERVER_OBEXADVERTISE