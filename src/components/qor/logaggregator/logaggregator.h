// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// doc: docs/src/components/qor/logaggregator/logaggregator.md

#ifndef QOR_PP_H_COMPONENTS_LOGAGGREGATOR
#define QOR_PP_H_COMPONENTS_LOGAGGREGATOR

#include <atomic>
#include <coroutine>
#include <optional>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/instance/singleton.h"
#include "src/qor/memory/factory/factory.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/memory/factory/externalfactory.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/app/role/ifeature.h"
#include "src/framework/parallel/thread/thread.h"
#include "logreceiver.h"

#ifndef QOR_LOGAGGREGATOR
namespace qor{ bool qor_pp_module_interface(QOR_LOGAGGREGATOR) ImplementsLogAggregatorService();}
#endif
qor_pp_module_will_provide(QOR_LOGAGGREGATOR, LogAggregatorService)

namespace qor { namespace components{

    class qor_pp_module_interface(QOR_LOGAGGREGATOR) LogAggregatorService : public app::IFeature
    {
    public:

        typedef ref_of<LogAggregatorService>::type ref;

        LogAggregatorService();
        virtual ~LogAggregatorService() noexcept;

		LogAggregatorService(LogAggregatorService&& other) = delete;
		LogAggregatorService(const LogAggregatorService& other) = delete;
		LogAggregatorService& operator=(LogAggregatorService&& other) = delete;
		LogAggregatorService& operator=(const LogAggregatorService& other) = delete;

        virtual void Setup();
        virtual void Shutdown();

        LogReceiver& Receiver();

    private:

        std::optional<qor::Thread> m_thread;
        LogReceiver m_receiver;

    };
    } //components

    qor_pp_declare_instancer_of(components::LogAggregatorService, SingletonInstancer);
    qor_pp_declare_factory_of(components::LogAggregatorService, ExternalFactory);
    constexpr GUID LogAggregatorServiceGUID = {0x490c8af7, 0x35ee, 0x4011, {0xbf, 0xc4, 0xd8, 0x64, 0x51, 0x80, 0xe1, 0xbd}};
    qor_pp_declare_guid_of(components::LogAggregatorService,LogAggregatorServiceGUID);

}//qor

#endif//QOR_PP_H_COMPONENTS_LOGAGGREGATOR
