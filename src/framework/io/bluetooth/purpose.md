Portable Bluetooth device service feature for qor::io::bluetooth.
DeviceService owns the discovery thread; DeviceServiceReceiver queues commands and emits
radio and device discovery signals. Platform implementations register against this interface.