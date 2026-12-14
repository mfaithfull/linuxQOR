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
#include <map>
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
#include "src/platform/os/windows/api_layer/bthprops/service.h"
#include "src/platform/os/windows/api_layer/bthprops/servicemgmt.h"
#include "src/platform/os/windows/api_layer/kernel/kernel32.h"
#include "src/platform/os/windows/api_layer/user/user32.h"
#include "src/platform/os/windows/api_layer/advapi/adv.h"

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

	//Bluetooth Base UUID service class: 0000NNNN-0000-1000-8000-00805F9B34FB, where NNNN is the
	//16-bit SDP service class code from the Bluetooth SIG Assigned Numbers.
	static qor::GUID BluetoothServiceClassGuid(unsigned short code)
	{
		qor::GUID guid;
		guid.Data1 = code;
		guid.Data2 = 0x0000;
		guid.Data3 = 0x1000;
		guid.Data4[0] = 0x80; guid.Data4[1] = 0x00;
		guid.Data4[2] = 0x00; guid.Data4[3] = 0x80;
		guid.Data4[4] = 0x5F; guid.Data4[5] = 0x9B;
		guid.Data4[6] = 0x34; guid.Data4[7] = 0xFB;
		return guid;
	}

	//Friendly names for well-known Bluetooth service class GUIDs. BluetoothEnumerateInstalledServices
	//returns GUIDs only, so this local table supplies names for the common service classes and leaves
	//unknown GUIDs unnamed. Values from the Bluetooth SIG Assigned Numbers service class table.
	static const std::map<qor::GUID, std::wstring>& WellKnownServiceNames()
	{
		static const std::map<qor::GUID, std::wstring> names = {
			{ BluetoothServiceClassGuid(0x1000), L"Service Discovery Server" },
			{ BluetoothServiceClassGuid(0x1001), L"Browse Group Descriptor" },
			{ BluetoothServiceClassGuid(0x1002), L"Public Browse Group" },
			{ BluetoothServiceClassGuid(0x1101), L"Serial Port" },
			{ BluetoothServiceClassGuid(0x1102), L"LAN Access (PPP)" },
			{ BluetoothServiceClassGuid(0x1103), L"Dial-up Networking" },
			{ BluetoothServiceClassGuid(0x1104), L"IrMC Sync" },
			{ BluetoothServiceClassGuid(0x1105), L"Object Push" },
			{ BluetoothServiceClassGuid(0x1106), L"File Transfer" },
			{ BluetoothServiceClassGuid(0x1107), L"IrMC Sync Command" },
			{ BluetoothServiceClassGuid(0x1108), L"Headset" },
			{ BluetoothServiceClassGuid(0x1109), L"Cordless Telephony" },
			{ BluetoothServiceClassGuid(0x110A), L"Audio Source" },
			{ BluetoothServiceClassGuid(0x110B), L"Audio Sink" },
			{ BluetoothServiceClassGuid(0x110C), L"AV Remote Control Target" },
			{ BluetoothServiceClassGuid(0x110D), L"Advanced Audio Distribution" },
			{ BluetoothServiceClassGuid(0x110E), L"AV Remote Control" },
			{ BluetoothServiceClassGuid(0x110F), L"AV Remote Control Controller" },
			{ BluetoothServiceClassGuid(0x1112), L"Headset Audio Gateway" },
			{ BluetoothServiceClassGuid(0x1115), L"PAN User" },
			{ BluetoothServiceClassGuid(0x1116), L"PAN Network Access Point" },
			{ BluetoothServiceClassGuid(0x111E), L"Hands-Free" },
			{ BluetoothServiceClassGuid(0x111F), L"Hands-Free Audio Gateway" },
			{ BluetoothServiceClassGuid(0x1124), L"Human Interface Device" },
			{ BluetoothServiceClassGuid(0x1131), L"Headset (HS)" },
			{ BluetoothServiceClassGuid(0x1200), L"PnP Information" },
		};
		return names;
	}

	//The WM_DEVICECHANGE payload for a device-interface notification (dbcc_devicetype
	//DBT_DEVTYP_DEVICEINTERFACE) carries the interface class GUID after the broadcast header.
	//The watcher registers with DEVICE_NOTIFY_ALL_INTERFACE_CLASSES, so the window receives
	//device-interface events for every interface class; the handler raises the callback for any
	//device-interface broadcast instead of filtering to the Bluetooth radio class, so radio,
	//paired-device profile and other interface changes all reach the portable DeviceService.
	//m_deviceChangeCallback is set by BluetoothDeviceWatcherHandlerFactory to raise the
	//service's registered std::function<void()> device-change callback, which the portable
	//DeviceService uses to re-enumerate and emit discovery/loss signals. The default
	//DefWindowProcT result is returned unchanged, matching the base contract.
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
	//notify action is the service's RaiseDeviceChangeCallback, so any device-interface notification
	//raises the device-change callback the portable DeviceService registered on the implementation.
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
					//DEVICE_NOTIFY_ALL_INTERFACE_CLASSES delivers device-interface events for every
					//interface class and ignores dbcc_classguid, so the class GUID stays zero: radio,
					//paired-device profile and any other interface change all raise the notification.
					qor::platform::win::DevBroadcastDeviceInterface filter{};
					filter.dbcc_size = sizeof(filter);
					filter.dbcc_devicetype = qor::platform::win::DBTDevTypeDeviceInterface;

					HDEVNOTIFY notification = nullptr;
					try
					{
						notification = qor::win::api::User32::RegisterDeviceNotificationT(
							(HANDLE)(window->GetHandle().Use()), &filter,
							DEVICE_NOTIFY_WINDOW_HANDLE | DEVICE_NOTIFY_ALL_INTERFACE_CLASSES);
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
		//(remembered/connected/authenticated/unknown); no active inquiry is issued.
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

	std::vector<io::bluetooth::BluetoothServiceInfo> WindowsDeviceService::EnumerateServices(io::bluetooth::BluetoothAddress deviceAddress)
	{
		std::vector<io::bluetooth::BluetoothServiceInfo> services;

		::BLUETOOTH_DEVICE_INFO deviceInfo{};
		deviceInfo.dwSize = sizeof(deviceInfo);
		deviceInfo.Address.ullLong = deviceAddress;

		//Grow-and-retry: ERROR_MORE_DATA rewrites the count to the size required for the full list.
		DWORD count = 16;
		std::vector<qor::GUID> guids(count);
		DWORD result = qor::win::api::BthProps::BluetoothEnumerateInstalledServices(nullptr, &deviceInfo, &count, guids.data());
		while (result == ERROR_MORE_DATA)
		{
			guids.resize(count);
			result = qor::win::api::BthProps::BluetoothEnumerateInstalledServices(nullptr, &deviceInfo, &count, guids.data());
		}
		if (result != ERROR_SUCCESS)
		{
			return services;
		}

		for (DWORD index = 0; index < count; ++index)
		{
			io::bluetooth::BluetoothServiceInfo info;
			info.deviceAddress = deviceAddress;
			//The api_layer declares the GUID buffer as qor::GUID*, layout-identical to the SDK GUID.
			info.serviceId = guids[index];

			auto named = WellKnownServiceNames().find(info.serviceId);
			if (named != WellKnownServiceNames().end())
			{
				info.name = named->second;
			}
			services.push_back(info);
		}
		return services;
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

	bool WindowsDeviceService::EnableOperationAsServer()
	{
		HANDLE procToken;
		LUID luid;
		TOKEN_PRIVILEGES tp;

		// Open the current process token with adjust privileges access
		qor::win::api::AdvAPI::OpenProcessToken(qor::win::api::Kernel32::GetCurrentProcess(),
			TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &procToken);

		// Look up the SE_LOAD_DRIVER_NAME privilege
		qor::win::api::AdvAPI::LookupPrivilegeValue(NULL, SE_LOAD_DRIVER_NAME, &luid);

		tp.PrivilegeCount = 1;
		tp.Privileges[0].Luid = luid;
		tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

		// Enable the privilege on this process
		qor::win::api::AdvAPI::AdjustTokenPrivileges(procToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), NULL, NULL);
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

	//Truncates a wide string to the specified maximum character count.
	std::wstring TruncateWideString(const std::wstring& input, size_t maxChars)
	{
		if (input.size() <= maxChars)
		{
			return input;
		}
		return std::wstring(input.begin(), input.begin() + maxChars);
	}

	bool WindowsDeviceService::RegisterLocalService(const io::bluetooth::BluetoothLocalServiceInfo& service)
	{
		::BLUETOOTH_LOCAL_SERVICE_INFO info{};
		info.Enabled = service.enabled ? TRUE : FALSE;
		info.btAddr.ullLong = 0; //Advertise to all remote devices
		//Truncate name and deviceString to BLUETOOTH_MAX_SERVICE_NAME_SIZE (256 wide chars).
		std::wstring truncatedName = TruncateWideString(service.name, BLUETOOTH_MAX_SERVICE_NAME_SIZE);
		std::wstring truncatedDeviceString = TruncateWideString(service.deviceString, BLUETOOTH_MAX_SERVICE_NAME_SIZE);
	wcsncpy(info.szName, truncatedName.c_str(), BLUETOOTH_MAX_SERVICE_NAME_SIZE);
	wcsncpy(info.szDeviceString, truncatedDeviceString.c_str(), BLUETOOTH_MAX_SERVICE_NAME_SIZE);

		DWORD result = qor::win::api::BthProps::BluetoothSetLocalServiceInfo(
			nullptr,
			&service.serviceId,
			service.instance,
			&info);

		return result == ERROR_SUCCESS;
	}

	bool WindowsDeviceService::UnregisterLocalService(const GUID& serviceId, unsigned long instance)
	{
		::BLUETOOTH_LOCAL_SERVICE_INFO info{};
		info.Enabled = FALSE;
		//Name and deviceString are not used when disabling a service.

		DWORD result = qor::win::api::BthProps::BluetoothSetLocalServiceInfo(
			nullptr,
			&serviceId,
			instance,
			&info);

		return result == ERROR_SUCCESS;
	}

	std::vector<io::bluetooth::BluetoothLocalServiceInfo> WindowsDeviceService::EnumerateLocalServices()
	{
		//The OS does not provide a local service enumeration API. The registry is maintained by
		//DeviceService (m_localServices), which calls RegisterLocalService/UnregisterLocalService
		//and tracks the advertised services. This implementation returns an empty vector.
		return {};
	}

}}}} //qor::io::win::bluetooth