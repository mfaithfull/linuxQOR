// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/winqor_deviceservice.md

#include "src/configuration/configuration.h"

#include <atomic>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <functional>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "winqor_deviceservice.h"
#include "radiolist.h"
#include "radioinfo.h"
#include "types.h"
#include "src/platform/os/windows/common/constants.h"
#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/ui/gui/view/messages.h"
#include "src/platform/os/windows/ui/gui/view/handlers/base.h"
#include "src/platform/os/windows/ui/gui/view/handlers/messagehandler.h"
#include "src/platform/os/windows/ui/gui/view/handlers/parts/devicechange.h"
#include "src/platform/os/windows/ui/widgets/factories/handlerfactory.h"
#include "src/platform/os/windows/ui/widgets/factories/windowfactory.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/bthprops/radio.h"
#include "src/platform/os/windows/api_layer/bthprops/discovery.h"
#include "src/platform/os/windows/api_layer/kernel/kernel32.h"
#include "src/platform/os/windows/api_layer/user/user32.h"

//winuser.h #defines RegisterClass to RegisterClassW under UNICODE, which would macro-expand the
//WindowFactory::RegisterClass member call below; undefine it as windowfactory.cpp does.
#undef RegisterClass

namespace qor { namespace io { namespace win { namespace bluetooth {

	//The portable interface spells radio handles as unsigned long (task-mandated); the api_layer
	//takes void*. A Win64 HANDLE is 64-bit, so the unsigned long form truncates on the way in; the
	//cast restores pointer width for the call.
	static void* ToRadioHandle(unsigned long radioHandle)
	{
		return reinterpret_cast<void*>(static_cast<std::uintptr_t>(radioHandle));
	}

	//Copies a BLUETOOTH szName buffer into a std::wstring, stopping at the first null terminator.
	static std::wstring CopySzName(const WCHAR* szName, size_t maxChars)
	{
		size_t nameChars = 0;
		while (nameChars < maxChars && szName[nameChars] != L'\0')
		{
			++nameChars;
		}
		return std::wstring(szName, nameChars);
	}

	//The WM_DEVICECHANGE payload for a device-interface notification (dbcc_devicetype
	//DBT_DEVTYP_DEVICEINTERFACE) carries the interface class GUID after the broadcast header;
	//only changes to the Bluetooth radio interface are of interest. m_deviceChangeCallback is
	//set by BluetoothDeviceWatcherHandlerFactory to raise the service's registered
	//std::function<void()> device-change callback, which the portable DeviceService uses to
	//re-enumerate and emit discovery/loss signals. The default DefWindowProcT result is
	//returned unchanged, matching the base contract.
	class BluetoothDeviceChangeHandler : public qor::platform::win::gui::view::DeviceChangeHandler
	{
	public:

		BluetoothDeviceChangeHandler() = default;
		virtual ~BluetoothDeviceChangeHandler() noexcept = default;

		virtual long long OnDeviceChange(qor::platform::win::Window& Window, unsigned long long wParam, long long lParam)
		{
			if (lParam != 0)
			{
				const qor::platform::win::DevBroadcastDeviceInterface* devInterface =
					reinterpret_cast<const qor::platform::win::DevBroadcastDeviceInterface*>(lParam);
				if (devInterface->dbcc_devicetype == qor::platform::win::DBTDevTypeDeviceInterface
					&& std::memcmp(&devInterface->dbcc_classguid,
						&qor::platform::win::DevInterfaceBluetoothRadio,
						sizeof(qor::platform::win::GUID)) == 0
					&& m_deviceChangeCallback)
				{
					m_deviceChangeCallback(wParam, lParam);
				}
			}
			return Window.DefWindowProcT(qor::platform::win::gui::view::wmDeviceChange, wParam, lParam);
		}

		std::function<void(unsigned long long, long long)> m_deviceChangeCallback;
	};

	//Builds the watcher window's handler chain. The root must be BaseWindowHandler, not
	//TopLevelWindowHandler: TopLevelWindowHandler::ProcessMessage intercepts wmDeviceChange and
	//never delegates down to m_deviceChange, so a top-level root would swallow the notification.
	//BaseWindowHandler::ProcessMessage dispatches wmDeviceChange to m_deviceChange directly. The
	//notify action is the service's RaiseDeviceChangeCallback, so a matching notification raises
	//the device-change callback the portable DeviceService registered on the implementation.
	class BluetoothDeviceWatcherHandlerFactory : public qor::platform::win::HandlerFactory<qor::platform::win::gui::view::BaseWindowHandler>
	{
	public:

		BluetoothDeviceWatcherHandlerFactory(std::function<void()> notify) : m_notify(std::move(notify))
		{
		}

		virtual qor::ref_of<qor::platform::win::gui::view::AbstractWindowHandler>::type Create()
		{
			auto baseHandler = new_ref<qor::platform::win::gui::view::BaseWindowHandler>();
			auto deviceChangeHandler = new_ref<BluetoothDeviceChangeHandler>();
			deviceChangeHandler->m_deviceChangeCallback = [notify = m_notify](unsigned long long /*wParam*/, long long /*lParam*/)
			{
				if (notify)
				{
					notify();
				}
			};
			baseHandler->m_deviceChange = deviceChangeHandler;
			return baseHandler;
		}

	private:

		std::function<void()> m_notify;
	};

	//Pumps the watcher window's message queue. OnIdle is invoked by MessageLoop on each
	//MsgWaitForMultipleObjectsEx timeout (dwTimeout=100); when the service clears the running
	//flag the next OnIdle calls MessageHandler::Stop(), signalling the loop's stop event - a handle
	//MsgWaitForMultipleObjectsEx already waits on - so WaitForWake returns WaitResultStop and the
	//loop exits within one poll interval. PostQuit would not wake the loop: WM_QUIT is not queue
	//"input" under QS_ALLINPUT. Stop() reaches ::SetEvent through Windows.h, not the api_layer's
	//Kernel32::SetEvent (undeclared), so no thread id and no Dekker-style race are involved.
	class DeviceWatcherMessageHandler : public qor::platform::win::MessageHandler
	{
	public:

		DeviceWatcherMessageHandler(std::atomic<bool>& running) : m_running(running)
		{
		}

		virtual int OnIdle(long /*lCount*/)
		{
			if (!m_running.load())
			{
				Stop();
			}
			return 0;
		}

	private:

		std::atomic<bool>& m_running;
	};

	//The watcher thread starts with an empty per-thread flyer map, so a QOR issue raised there
	//escalates Warning -> Continuable -> Serious -> throw (ErrorBase::Escalate throws). The throw
	//would escape the implicitly noexcept ~PrimitiveHandle destructor, which raises a warning for
	//every non-null handle winqor_widgets hands out in AddWindowClass, and call std::terminate.
	//Registering a resolving IssueHandler<ErrorBase> on this thread intercepts those issues before
	//they escalate: Handle logs them and returns true so Resolve(true) stops the chain. Flyer::Push
	//targets the current thread's flyer map, so this affects only the watcher thread.
	class WatcherIssueHandler : public qor::IssueHandler<qor::ErrorBase>
	{
	public:

		virtual bool Handle(const qor::ErrorBase& error)
		{
			//std::cerr << qor::SeverityNames[static_cast<int>(error.what().GetSeverity())] << ": " << error.what().Content() << " (resolved by device watcher)" << std::endl;
			return true;
		}
	};

	WindowsDeviceService::WindowsDeviceService()
	{
		m_watcherRunning = true;
		m_watcherThread = std::thread([this]() { DeviceWatcherLoop(); });
	}

	WindowsDeviceService::~WindowsDeviceService()
	{
		m_watcherRunning = false;
		if (m_watcherThread.joinable())
		{
			m_watcherThread.join();
		}
	}

	void WindowsDeviceService::SetDeviceChangeCallback(std::function<void()> callback)
	{
		std::scoped_lock<std::mutex> lock(m_deviceChangeMutex);
		m_deviceChangeCallback = std::move(callback);
	}

	void WindowsDeviceService::RaiseDeviceChangeCallback()
	{
		std::function<void()> callback;
		{
			std::scoped_lock<std::mutex> lock(m_deviceChangeMutex);
			callback = m_deviceChangeCallback;
		}
		if (callback)
		{
			callback();
		}
	}

	void WindowsDeviceService::DeviceWatcherLoop()
	{
		if (!m_watcherRunning.load())
		{
			return;
		}

		//An exception escaping a std::thread calls std::terminate, so the whole watcher body is
		//wrapped. The api_layer turns a failed registration/unregistration into a continuable issue
		//(Win32ErrorHandler); the inner guards keep the message loop and window teardown running.
		try
		{
			//Must precede the WindowFactory constructor: it adds the MainWindow class, whose
			//PrimitiveHandle temporaries raise the warnings this handler resolves.
			WatcherIssueHandler issueHandler;
			void* moduleInstance = reinterpret_cast<void*>(qor::win::api::Kernel32::GetModuleHandle(nullptr));
			qor::platform::win::WindowFactory factory(moduleInstance);

			DeviceWatcherMessageHandler messageHandler(m_watcherRunning);

			auto watcherClass = factory.AddWindowClass(L"WinqorBluetoothDeviceWatcher");
			factory.RegisterClass(watcherClass, new_ref<BluetoothDeviceWatcherHandlerFactory>([this]() { RaiseDeviceChangeCallback(); }));

			//Hidden window: RegisterDeviceNotification delivers regardless of visibility, and the
			//watcher must never be shown. A plain hidden window matches the helperwindow.cpp precedent.
			auto controller = factory.Create(watcherClass, L"Bluetooth Device Watcher");
			if (controller.IsNotNull())
			{
				auto window = controller->GetWindow();
				if (window.IsNotNull())
				{
					qor::platform::win::DevBroadcastDeviceInterface filter{};
					filter.dbcc_size = sizeof(filter);
					filter.dbcc_devicetype = qor::platform::win::DBTDevTypeDeviceInterface;
					filter.dbcc_classguid = qor::platform::win::DevInterfaceBluetoothRadio;

					HDEVNOTIFY notification = nullptr;
					try
					{
						notification = qor::win::api::User32::RegisterDeviceNotificationT(
							(HANDLE)(window->GetHandle().Use()), &filter, DEVICE_NOTIFY_WINDOW_HANDLE);
					}
					catch (...)
					{
						notification = nullptr;
					}

					//dwTimeout=100 polls the running flag every 100ms; OnIdle signals the stop event
					//once the service clears it, ending the loop within one poll interval.
					messageHandler.MessageLoop(qor::ref_of<qor::platform::win::AcceleratorTable>::type(), 100);

					if (notification != nullptr)
					{
						try
						{
							qor::win::api::User32::UnregisterDeviceNotification(notification);
						}
						catch (...)
						{
						}
					}
				}

				controller->Destroy();
			}
		}
		catch (...)
		{
		}
	}

	std::vector<io::bluetooth::BluetoothRadioInfo> WindowsDeviceService::EnumerateRadios()
	{
		RadioList radios;
		std::vector<io::bluetooth::BluetoothRadioInfo> result;
		result.reserve(radios.RadioCount());
		for (size_t index = 0; index < radios.RadioCount(); ++index)
		{
			RadioInfo radio(radios, index);
			io::bluetooth::BluetoothRadioInfo info;
			info.address = radio.Address();
			info.name = radio.Name();
			info.classOfDevice = radio.Class();
			info.manufacturer = radio.Manufacturer();
			result.push_back(info);
		}
		return result;
	}

	std::vector<io::bluetooth::BluetoothDeviceInfo> WindowsDeviceService::EnumerateDevices()
	{
		std::vector<io::bluetooth::BluetoothDeviceInfo> devices;

		//No inquiry (fIssueInquiry FALSE): enumerate the devices the stack already knows
		//(remembered/connected/authenticated). Discovery/inquiry is category-3 scope (purpose.md).
		::BLUETOOTH_DEVICE_SEARCH_PARAMS searchParams{};
		searchParams.dwSize = sizeof(searchParams);
		searchParams.fReturnAuthenticated = TRUE;
		searchParams.fReturnRemembered = TRUE;
		searchParams.fReturnUnknown = TRUE;
		searchParams.fReturnConnected = TRUE;
		searchParams.fIssueInquiry = FALSE;
		searchParams.cTimeoutMultiplier = 0;
		searchParams.hRadio = nullptr;

		::BLUETOOTH_DEVICE_INFO deviceInfo{};
		deviceInfo.dwSize = sizeof(deviceInfo);
		void* hFind = qor::win::api::BthProps::BluetoothFindFirstDevice(&searchParams, &deviceInfo);
		if (hFind == nullptr)
		{
			//No devices present (ERROR_NO_MORE_ITEMS): an empty list, not a failure.
			return devices;
		}

		do
		{
			io::bluetooth::BluetoothDeviceInfo info;
			info.address = deviceInfo.Address.ullLong;
			info.classOfDevice = deviceInfo.ulClassofDevice;
			info.isConnected = deviceInfo.fConnected != FALSE;
			info.isPaired = deviceInfo.fAuthenticated != FALSE;
			info.isRemembered = deviceInfo.fRemembered != FALSE;
			info.name = CopySzName(deviceInfo.szName, sizeof(deviceInfo.szName) / sizeof(deviceInfo.szName[0]));
			devices.push_back(info);

			deviceInfo.dwSize = sizeof(deviceInfo);
			if (qor::win::api::BthProps::BluetoothFindNextDevice(hFind, &deviceInfo) == FALSE)
			{
				break;
			}
		} while (true);

		qor::win::api::BthProps::BluetoothFindDeviceClose(hFind);
		return devices;
	}

	bool WindowsDeviceService::StartDiscovery(unsigned long radioHandle, unsigned long duration)
	{
		//bthprops.cpl exposes no duration/inquiry entry point; enabling discovery is instantaneous.
		(void)duration;
		qor::win::api::BthProps::BluetoothEnableDiscovery(ToRadioHandle(radioHandle), TRUE);
		return true;
	}

	bool WindowsDeviceService::StopDiscovery(unsigned long radioHandle)
	{
		qor::win::api::BthProps::BluetoothEnableDiscovery(ToRadioHandle(radioHandle), FALSE);
		return true;
	}

	bool WindowsDeviceService::IsDiscoveryActive(unsigned long radioHandle)
	{
		return qor::win::api::BthProps::BluetoothIsDiscoverable(ToRadioHandle(radioHandle)) != FALSE;
	}

	bool WindowsDeviceService::EnableDiscovery(unsigned long radioHandle, bool enabled)
	{
		qor::win::api::BthProps::BluetoothEnableDiscovery(ToRadioHandle(radioHandle), enabled ? TRUE : FALSE);
		return true;
	}

	bool WindowsDeviceService::EnableIncomingConnections(unsigned long radioHandle, bool enabled)
	{
		qor::win::api::BthProps::BluetoothEnableIncomingConnections(ToRadioHandle(radioHandle), enabled ? TRUE : FALSE);
		return true;
	}

	io::bluetooth::BluetoothDeviceInfo WindowsDeviceService::GetDeviceInfo(io::bluetooth::BluetoothAddress address)
	{
		io::bluetooth::BluetoothDeviceInfo info{};

		::BLUETOOTH_DEVICE_INFO deviceInfo{};
		deviceInfo.dwSize = sizeof(deviceInfo);
		deviceInfo.Address.ullLong = address;

		//NULL radio handle: the stack iterates all radios. Checked wrapper - an unknown device
		//raises (ERROR_NOT_FOUND) rather than returning a default.
		qor::win::api::BthProps::BluetoothGetDeviceInfo(nullptr, &deviceInfo);

		info.address = deviceInfo.Address.ullLong;
		info.classOfDevice = deviceInfo.ulClassofDevice;
		info.isConnected = deviceInfo.fConnected != FALSE;
		info.isPaired = deviceInfo.fAuthenticated != FALSE;
		info.isRemembered = deviceInfo.fRemembered != FALSE;
		//deviceInfo.stLastSeen
		//deviceInfo.stLastUsed
		info.name = CopySzName(deviceInfo.szName, sizeof(deviceInfo.szName) / sizeof(deviceInfo.szName[0]));
		return info;
	}

	bool WindowsDeviceService::IsDeviceConnectable(io::bluetooth::BluetoothAddress address)
	{
		//bthprops.cpl has no per-device connectable query; a device the stack enumerates
		//(remembered/connected/authenticated) is treated as connectable.
		for (const io::bluetooth::BluetoothDeviceInfo& device : EnumerateDevices())
		{
			if (device.address == address)
			{
				return true;
			}
		}
		return false;
	}

}}}} //qor::io::win::bluetooth