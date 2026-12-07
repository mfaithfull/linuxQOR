# winqor_api_setup remaining-declaration census

Regenerate with `powershell -File census.ps1` in this folder. Sources of truth:
SDK 10.0.26100.0 `um\setupapi.h` declarations cross-referenced against
`src/platform/os/windows/api_layer/setup/setup.h` members. A declaration is
wrapped when setup.h declares it verbatim or declares its AW-bound stem (D13).

```
ITEM FinishWinqorApiSetup/census units=8
claimed = 8 of 8 - every remaining declaration owned by exactly one category
declared = 334 of 334 - wrapped 326 + remaining 8 + uncatalogued 0
winapi-sanity = 334 WINAPI lines vs 334 declaration names
```

## Remaining by category

| category | declarations |
|---|---|
| DeviceInfoSet | 4 |
| InfSectionInstall | 2 |
| FileInstall | 0 |
| FileQueue | 0 |
| OemInf | 0 |
| DiskSpace | 0 |
| InfSourceFiles | 0 |
| SourceList | 0 |
| ErrorDialogs | 0 |
| DirectoryAndSourceInfo | 0 |
| CabinetReboot | 0 |
| FileLog | 0 |
| ApiLog | 0 |
| BackupRestore | 0 |
| NonInteractive | 0 |
| InfUtilities | 2 |
| **total** | **8** |

## Remaining declarations

| setupapi.h | declaration | category |
|---|---|---|
| 4718 | InstallHinfSectionA | InfSectionInstall |
| 4727 | InstallHinfSectionW | InfSectionInstall |
| 6928 | SetupDiDrawMiniIcon | DeviceInfoSet |
| 7012 | SetupDiGetClassDevPropertySheetsA | DeviceInfoSet |
| 7024 | SetupDiGetClassDevPropertySheetsW | DeviceInfoSet |
| 7266 | SetupDiGetWizardPage | DeviceInfoSet |
| 7610 | SetupConfigureWmiFromInfSectionA | InfUtilities |
| 7619 | SetupConfigureWmiFromInfSectionW | InfUtilities |

## Wrapped declarations (already in setup.h)

| setupapi.h | declaration | covered by setup.h member |
|---|---|---|
| 1962 | SetupGetInfInformationA | SetupGetInfInformationA |
| 1974 | SetupGetInfInformationW | SetupGetInfInformationW |
| 2001 | SetupQueryInfFileInformationA | SetupQueryInfFileInformationA |
| 2012 | SetupQueryInfFileInformationW | SetupQueryInfFileInformationW |
| 2030 | SetupQueryInfOriginalFileInformationA | SetupQueryInfOriginalFileInformationA |
| 2040 | SetupQueryInfOriginalFileInformationW | SetupQueryInfOriginalFileInformationW |
| 2057 | SetupQueryInfVersionInformationA | SetupQueryInfVersionInformationA |
| 2069 | SetupQueryInfVersionInformationW | SetupQueryInfVersionInformationW |
| 2090 | SetupGetInfDriverStoreLocationA | SetupGetInfDriverStoreLocationA |
| 2102 | SetupGetInfDriverStoreLocationW | SetupGetInfDriverStoreLocationW |
| 2120 | SetupGetInfPublishedNameA | SetupGetInfPublishedNameA |
| 2130 | SetupGetInfPublishedNameW | SetupGetInfPublishedNameW |
| 2149 | SetupGetInfFileListA | SetupGetInfFileListA |
| 2160 | SetupGetInfFileListW | SetupGetInfFileListW |
| 2178 | SetupOpenInfFileW | SetupOpenInfFile (AW) |
| 2188 | SetupOpenInfFileA | SetupOpenInfFile (AW) |
| 2205 | SetupOpenMasterInf | SetupOpenMasterInf |
| 2213 | SetupOpenAppendInfFileW | SetupOpenAppendInfFile (AW) |
| 2222 | SetupOpenAppendInfFileA | SetupOpenAppendInfFile (AW) |
| 2238 | SetupCloseInfFile | SetupCloseInfFile |
| 2246 | SetupFindFirstLineA | SetupFindFirstLine (AW) |
| 2256 | SetupFindFirstLineW | SetupFindFirstLine (AW) |
| 2273 | SetupFindNextLine | SetupFindNextLine |
| 2282 | SetupFindNextMatchLineA | SetupFindNextMatchLine (AW) |
| 2291 | SetupFindNextMatchLineW | SetupFindNextMatchLine (AW) |
| 2307 | SetupGetLineByIndexA | SetupGetLineByIndex (AW) |
| 2317 | SetupGetLineByIndexW | SetupGetLineByIndex (AW) |
| 2334 | SetupGetLineCountA | SetupGetLineCount (AW) |
| 2342 | SetupGetLineCountW | SetupGetLineCount (AW) |
| 2357 | SetupGetLineTextA | SetupGetLineText (AW) |
| 2370 | SetupGetLineTextW | SetupGetLineText (AW) |
| 2390 | SetupGetFieldCount | SetupGetFieldCount |
| 2398 | SetupGetStringFieldA | SetupGetStringField (AW) |
| 2409 | SetupGetStringFieldW | SetupGetStringField (AW) |
| 2427 | SetupGetIntField | SetupGetIntField |
| 2437 | SetupGetMultiSzFieldA | SetupGetMultiSzField (AW) |
| 2448 | SetupGetMultiSzFieldW | SetupGetMultiSzField (AW) |
| 2466 | SetupGetBinaryField | SetupGetBinaryField |
| 2485 | SetupGetFileCompressionInfoA | SetupGetFileCompressionInfoA |
| 2496 | SetupGetFileCompressionInfoW | SetupGetFileCompressionInfoW |
| 2522 | SetupGetFileCompressionInfoExA | SetupGetFileCompressionInfoExA |
| 2535 | SetupGetFileCompressionInfoExW | SetupGetFileCompressionInfoExW |
| 2565 | SetupDecompressOrCopyFileA | SetupDecompressOrCopyFileA |
| 2574 | SetupDecompressOrCopyFileW | SetupDecompressOrCopyFileW |
| 2590 | SetupGetSourceFileLocationA | SetupGetSourceFileLocationA |
| 2603 | SetupGetSourceFileLocationW | SetupGetSourceFileLocationW |
| 2623 | SetupGetSourceFileSizeA | SetupGetSourceFileSizeA |
| 2635 | SetupGetSourceFileSizeW | SetupGetSourceFileSizeW |
| 2654 | SetupGetTargetPathA | SetupGetTargetPathA |
| 2666 | SetupGetTargetPathW | SetupGetTargetPathW |
| 2698 | SetupSetSourceListA | SetupSetSourceListA |
| 2707 | SetupSetSourceListW | SetupSetSourceListW |
| 2723 | SetupCancelTemporarySourceList | SetupCancelTemporarySourceList |
| 2731 | SetupAddToSourceListA | SetupAddToSourceListA |
| 2739 | SetupAddToSourceListW | SetupAddToSourceListW |
| 2754 | SetupRemoveFromSourceListA | SetupRemoveFromSourceListA |
| 2762 | SetupRemoveFromSourceListW | SetupRemoveFromSourceListW |
| 2777 | SetupQuerySourceListA | SetupQuerySourceListA |
| 2786 | SetupQuerySourceListW | SetupQuerySourceListW |
| 2802 | SetupFreeSourceListA | SetupFreeSourceListA |
| 2810 | SetupFreeSourceListW | SetupFreeSourceListW |
| 2825 | SetupPromptForDiskA | SetupPromptForDiskA |
| 2841 | SetupPromptForDiskW | SetupPromptForDiskW |
| 2864 | SetupCopyErrorA | SetupCopyErrorA |
| 2881 | SetupCopyErrorW | SetupCopyErrorW |
| 2905 | SetupRenameErrorA | SetupRenameErrorA |
| 2917 | SetupRenameErrorW | SetupRenameErrorW |
| 2936 | SetupDeleteErrorA | SetupDeleteErrorA |
| 2947 | SetupDeleteErrorW | SetupDeleteErrorW |
| 2964 | SetupBackupErrorA | SetupBackupErrorA |
| 2976 | SetupBackupErrorW | SetupBackupErrorW |
| 3027 | SetupSetDirectoryIdA | SetupSetDirectoryIdA |
| 3036 | SetupSetDirectoryIdW | SetupSetDirectoryIdW |
| 3052 | SetupSetDirectoryIdExA | SetupSetDirectoryIdExA |
| 3064 | SetupSetDirectoryIdExW | SetupSetDirectoryIdExW |
| 3088 | SetupGetSourceInfoA | SetupGetSourceInfoA |
| 3100 | SetupGetSourceInfoW | SetupGetSourceInfoW |
| 3139 | SetupInstallFileA | SetupInstallFileA |
| 3153 | SetupInstallFileW | SetupInstallFileW |
| 3173 | SetupInstallFileExA | SetupInstallFileExA |
| 3188 | SetupInstallFileExW | SetupInstallFileExW |
| 3277 | SetupOpenFileQueue | SetupOpenFileQueue |
| 3284 | SetupCloseFileQueue | SetupCloseFileQueue |
| 3291 | SetupSetFileQueueAlternatePlatformA | SetupSetFileQueueAlternatePlatformA |
| 3300 | SetupSetFileQueueAlternatePlatformW | SetupSetFileQueueAlternatePlatformW |
| 3316 | SetupSetPlatformPathOverrideA | SetupSetPlatformPathOverrideA |
| 3323 | SetupSetPlatformPathOverrideW | SetupSetPlatformPathOverrideW |
| 3337 | SetupQueueCopyA | SetupQueueCopyA |
| 3352 | SetupQueueCopyW | SetupQueueCopyW |
| 3374 | SetupQueueCopyIndirectA | SetupQueueCopyIndirectA |
| 3381 | SetupQueueCopyIndirectW | SetupQueueCopyIndirectW |
| 3395 | SetupQueueDefaultCopyA | SetupQueueDefaultCopyA |
| 3407 | SetupQueueDefaultCopyW | SetupQueueDefaultCopyW |
| 3426 | SetupQueueCopySectionA | SetupQueueCopySectionA |
| 3438 | SetupQueueCopySectionW | SetupQueueCopySectionW |
| 3457 | SetupQueueDeleteA | SetupQueueDeleteA |
| 3466 | SetupQueueDeleteW | SetupQueueDeleteW |
| 3482 | SetupQueueDeleteSectionA | SetupQueueDeleteSectionA |
| 3492 | SetupQueueDeleteSectionW | SetupQueueDeleteSectionW |
| 3509 | SetupQueueRenameA | SetupQueueRenameA |
| 3520 | SetupQueueRenameW | SetupQueueRenameW |
| 3538 | SetupQueueRenameSectionA | SetupQueueRenameSectionA |
| 3548 | SetupQueueRenameSectionW | SetupQueueRenameSectionW |
| 3565 | SetupCommitFileQueueA | SetupCommitFileQueueA |
| 3575 | SetupCommitFileQueueW | SetupCommitFileQueueW |
| 3592 | SetupScanFileQueueA | SetupScanFileQueueA |
| 3604 | SetupScanFileQueueW | SetupScanFileQueueW |
| 3661 | SetupGetFileQueueCount | SetupGetFileQueueCount |
| 3670 | SetupGetFileQueueFlags | SetupGetFileQueueFlags |
| 3678 | SetupSetFileQueueFlags | SetupSetFileQueueFlags |
| 3725 | SetupCopyOEMInfA | SetupCopyOEMInfA |
| 3739 | SetupCopyOEMInfW | SetupCopyOEMInfW |
| 3776 | SetupUninstallOEMInfA | SetupUninstallOEMInfA |
| 3785 | SetupUninstallOEMInfW | SetupUninstallOEMInfW |
| 3801 | SetupUninstallNewlyCopiedInfs | SetupUninstallNewlyCopiedInfs |
| 3816 | SetupCreateDiskSpaceListA | SetupCreateDiskSpaceListA |
| 3825 | SetupCreateDiskSpaceListW | SetupCreateDiskSpaceListW |
| 3847 | SetupDuplicateDiskSpaceListA | SetupDuplicateDiskSpaceListA |
| 3857 | SetupDuplicateDiskSpaceListW | SetupDuplicateDiskSpaceListW |
| 3874 | SetupDestroyDiskSpaceList | SetupDestroyDiskSpaceList |
| 3882 | SetupQueryDrivesInDiskSpaceListA | SetupQueryDrivesInDiskSpaceListA |
| 3892 | SetupQueryDrivesInDiskSpaceListW | SetupQueryDrivesInDiskSpaceListW |
| 3909 | SetupQuerySpaceRequiredOnDriveA | SetupQuerySpaceRequiredOnDriveA |
| 3920 | SetupQuerySpaceRequiredOnDriveW | SetupQuerySpaceRequiredOnDriveW |
| 3938 | SetupAdjustDiskSpaceListA | SetupAdjustDiskSpaceListA |
| 3949 | SetupAdjustDiskSpaceListW | SetupAdjustDiskSpaceListW |
| 3967 | SetupAddToDiskSpaceListA | SetupAddToDiskSpaceListA |
| 3979 | SetupAddToDiskSpaceListW | SetupAddToDiskSpaceListW |
| 3998 | SetupAddSectionToDiskSpaceListA | SetupAddSectionToDiskSpaceListA |
| 4011 | SetupAddSectionToDiskSpaceListW | SetupAddSectionToDiskSpaceListW |
| 4031 | SetupAddInstallSectionToDiskSpaceListA | SetupAddInstallSectionToDiskSpaceListA |
| 4043 | SetupAddInstallSectionToDiskSpaceListW | SetupAddInstallSectionToDiskSpaceListW |
| 4062 | SetupRemoveFromDiskSpaceListA | SetupRemoveFromDiskSpaceListA |
| 4073 | SetupRemoveFromDiskSpaceListW | SetupRemoveFromDiskSpaceListW |
| 4091 | SetupRemoveSectionFromDiskSpaceListA | SetupRemoveSectionFromDiskSpaceListA |
| 4104 | SetupRemoveSectionFromDiskSpaceListW | SetupRemoveSectionFromDiskSpaceListW |
| 4124 | SetupRemoveInstallSectionFromDiskSpaceListA | SetupRemoveInstallSectionFromDiskSpaceListA |
| 4136 | SetupRemoveInstallSectionFromDiskSpaceListW | SetupRemoveInstallSectionFromDiskSpaceListW |
| 4159 | SetupIterateCabinetA | SetupIterateCabinetA |
| 4169 | SetupIterateCabinetW | SetupIterateCabinetW |
| 4186 | SetupPromptReboot | SetupPromptReboot |
| 4203 | SetupInitDefaultQueueCallback | SetupInitDefaultQueueCallback |
| 4210 | SetupInitDefaultQueueCallbackEx | SetupInitDefaultQueueCallbackEx |
| 4221 | SetupTermDefaultQueueCallback | SetupTermDefaultQueueCallback |
| 4228 | SetupDefaultQueueCallbackA | SetupDefaultQueueCallbackA |
| 4238 | SetupDefaultQueueCallbackW | SetupDefaultQueueCallbackW |
| 4415 | SetupInstallFromInfSectionA | SetupInstallFromInfSectionA |
| 4432 | SetupInstallFromInfSectionW | SetupInstallFromInfSectionW |
| 4505 | SetupInstallFilesFromInfSectionA | SetupInstallFilesFromInfSectionA |
| 4517 | SetupInstallFilesFromInfSectionW | SetupInstallFilesFromInfSectionW |
| 4652 | SetupInstallServicesFromInfSectionA | SetupInstallServicesFromInfSectionA |
| 4661 | SetupInstallServicesFromInfSectionW | SetupInstallServicesFromInfSectionW |
| 4677 | SetupInstallServicesFromInfSectionExA | SetupInstallServicesFromInfSectionExA |
| 4690 | SetupInstallServicesFromInfSectionExW | SetupInstallServicesFromInfSectionExW |
| 4752 | SetupInitializeFileLogA | SetupInitializeFileLogA |
| 4760 | SetupInitializeFileLogW | SetupInitializeFileLogW |
| 4782 | SetupTerminateFileLog | SetupTerminateFileLog |
| 4790 | SetupLogFileA | SetupLogFileA |
| 4805 | SetupLogFileW | SetupLogFileW |
| 4832 | SetupRemoveFileLogEntryA | SetupRemoveFileLogEntryA |
| 4841 | SetupRemoveFileLogEntryW | SetupRemoveFileLogEntryW |
| 4869 | SetupQueryFileLogA | SetupQueryFileLogA |
| 4882 | SetupQueryFileLogW | SetupQueryFileLogW |
| 4911 | SetupOpenLog | SetupOpenLog |
| 4918 | SetupLogErrorA | SetupLogErrorA |
| 4926 | SetupLogErrorW | SetupLogErrorW |
| 4940 | SetupCloseLog | SetupCloseLog |
| 4954 | SetupGetThreadLogToken | SetupGetThreadLogToken |
| 4961 | SetupSetThreadLogToken | SetupSetThreadLogToken |
| 4968 | SetupWriteTextLog | SetupWriteTextLog |
| 4979 | SetupWriteTextLogError | SetupWriteTextLogError |
| 4991 | SetupWriteTextLogInfLine | SetupWriteTextLogInfLine |
| 5008 | SetupGetBackupInformationA | SetupGetBackupInformationA |
| 5016 | SetupGetBackupInformationW | SetupGetBackupInformationW |
| 5032 | SetupPrepareQueueForRestoreA | SetupPrepareQueueForRestoreA |
| 5041 | SetupPrepareQueueForRestoreW | SetupPrepareQueueForRestoreW |
| 5065 | SetupSetNonInteractiveMode | SetupSetNonInteractiveMode |
| 5072 | SetupGetNonInteractiveMode | SetupGetNonInteractiveMode |
| 5086 | SetupDiCreateDeviceInfoList | SetupDiCreateDeviceInfoList |
| 5096 | SetupDiCreateDeviceInfoListExA | SetupDiCreateDeviceInfoListEx (AW) |
| 5107 | SetupDiCreateDeviceInfoListExW | SetupDiCreateDeviceInfoListEx (AW) |
| 5124 | SetupDiGetDeviceInfoListClass | SetupDiGetDeviceInfoListClass |
| 5132 | SetupDiGetDeviceInfoListDetailA | SetupDiGetDeviceInfoListDetailA |
| 5140 | SetupDiGetDeviceInfoListDetailW | SetupDiGetDeviceInfoListDetailW |
| 5161 | SetupDiCreateDeviceInfoA | SetupDiCreateDeviceInfoA |
| 5174 | SetupDiCreateDeviceInfoW | SetupDiCreateDeviceInfoW |
| 5200 | SetupDiOpenDeviceInfoA | SetupDiOpenDeviceInfoA |
| 5211 | SetupDiOpenDeviceInfoW | SetupDiOpenDeviceInfoW |
| 5229 | SetupDiGetDeviceInstanceIdA | SetupDiGetDeviceInstanceIdA |
| 5240 | SetupDiGetDeviceInstanceIdW | SetupDiGetDeviceInstanceIdW |
| 5258 | SetupDiDeleteDeviceInfo | SetupDiDeleteDeviceInfo |
| 5267 | SetupDiEnumDeviceInfo | SetupDiEnumDeviceInfo |
| 5277 | SetupDiDestroyDeviceInfoList | SetupDiDestroyDeviceInfoList |
| 5285 | SetupDiEnumDeviceInterfaces | SetupDiEnumDeviceInterfaces |
| 5302 | SetupDiCreateDeviceInterfaceA | SetupDiCreateDeviceInterfaceA |
| 5314 | SetupDiCreateDeviceInterfaceW | SetupDiCreateDeviceInterfaceW |
| 5349 | SetupDiOpenDeviceInterfaceA | SetupDiOpenDeviceInterfaceA |
| 5359 | SetupDiOpenDeviceInterfaceW | SetupDiOpenDeviceInterfaceW |
| 5387 | SetupDiGetDeviceInterfaceAlias | SetupDiGetDeviceInterfaceAlias |
| 5403 | SetupDiDeleteDeviceInterfaceData | SetupDiDeleteDeviceInterfaceData |
| 5417 | SetupDiRemoveDeviceInterface | SetupDiRemoveDeviceInterface |
| 5432 | SetupDiGetDeviceInterfaceDetailA | SetupDiGetDeviceInterfaceDetailA |
| 5446 | SetupDiGetDeviceInterfaceDetailW | SetupDiGetDeviceInterfaceDetailW |
| 5479 | SetupDiInstallDeviceInterfaces | SetupDiInstallDeviceInterfaces |
| 5495 | SetupDiSetDeviceInterfaceDefault | SetupDiSetDeviceInterfaceDefault |
| 5517 | SetupDiRegisterDeviceInfo | SetupDiRegisterDeviceInfo |
| 5539 | SetupDiBuildDriverInfoList | SetupDiBuildDriverInfoList |
| 5549 | SetupDiCancelDriverInfoSearch | SetupDiCancelDriverInfoSearch |
| 5557 | SetupDiEnumDriverInfoA | SetupDiEnumDriverInfoA |
| 5568 | SetupDiEnumDriverInfoW | SetupDiEnumDriverInfoW |
| 5586 | SetupDiGetSelectedDriverA | SetupDiGetSelectedDriverA |
| 5595 | SetupDiGetSelectedDriverW | SetupDiGetSelectedDriverW |
| 5611 | SetupDiSetSelectedDriverA | SetupDiSetSelectedDriverA |
| 5620 | SetupDiSetSelectedDriverW | SetupDiSetSelectedDriverW |
| 5635 | SetupDiGetDriverInfoDetailA | SetupDiGetDriverInfoDetailA |
| 5647 | SetupDiGetDriverInfoDetailW | SetupDiGetDriverInfoDetailW |
| 5666 | SetupDiDestroyDriverInfoList | SetupDiDestroyDriverInfoList |
| 5693 | SetupDiGetClassDevsA | SetupDiGetClassDevs (AW) |
| 5704 | SetupDiGetClassDevsW | SetupDiGetClassDevs (AW) |
| 5722 | SetupDiGetClassDevsExA | SetupDiGetClassDevsEx (AW) |
| 5736 | SetupDiGetClassDevsExW | SetupDiGetClassDevsEx (AW) |
| 5756 | SetupDiGetINFClassA | SetupDiGetINFClassA |
| 5767 | SetupDiGetINFClassW | SetupDiGetINFClassW |
| 5793 | SetupDiBuildClassInfoList | SetupDiBuildClassInfoList |
| 5804 | SetupDiBuildClassInfoListExA | SetupDiBuildClassInfoListExA |
| 5817 | SetupDiBuildClassInfoListExW | SetupDiBuildClassInfoListExW |
| 5836 | SetupDiGetClassDescriptionA | SetupDiGetClassDescriptionA |
| 5846 | SetupDiGetClassDescriptionW | SetupDiGetClassDescriptionW |
| 5863 | SetupDiGetClassDescriptionExA | SetupDiGetClassDescriptionExA |
| 5875 | SetupDiGetClassDescriptionExW | SetupDiGetClassDescriptionExW |
| 5894 | SetupDiCallClassInstaller | SetupDiCallClassInstaller |
| 5907 | SetupDiSelectDevice | SetupDiSelectDevice |
| 5919 | SetupDiSelectBestCompatDrv | SetupDiSelectBestCompatDrv |
| 5931 | SetupDiInstallDevice | SetupDiInstallDevice |
| 5943 | SetupDiInstallDriverFiles | SetupDiInstallDriverFiles |
| 5955 | SetupDiRegisterCoDeviceInstallers | SetupDiRegisterCoDeviceInstallers |
| 5967 | SetupDiRemoveDevice | SetupDiRemoveDevice |
| 5979 | SetupDiUnremoveDevice | SetupDiUnremoveDevice |
| 5989 | SetupDiRestartDevices | SetupDiRestartDevices |
| 6002 | SetupDiChangeState | SetupDiChangeState |
| 6011 | SetupDiInstallClassA | SetupDiInstallClassA |
| 6021 | SetupDiInstallClassW | SetupDiInstallClassW |
| 6038 | SetupDiInstallClassExA | SetupDiInstallClassExA |
| 6051 | SetupDiInstallClassExW | SetupDiInstallClassExW |
| 6072 | SetupDiOpenClassRegKey | SetupDiOpenClassRegKey |
| 6088 | SetupDiOpenClassRegKeyExA | SetupDiOpenClassRegKeyExA |
| 6100 | SetupDiOpenClassRegKeyExW | SetupDiOpenClassRegKeyExW |
| 6119 | SetupDiCreateDeviceInterfaceRegKeyA | SetupDiCreateDeviceInterfaceRegKeyA |
| 6132 | SetupDiCreateDeviceInterfaceRegKeyW | SetupDiCreateDeviceInterfaceRegKeyW |
| 6163 | SetupDiOpenDeviceInterfaceRegKey | SetupDiOpenDeviceInterfaceRegKey |
| 6179 | SetupDiDeleteDeviceInterfaceRegKey | SetupDiDeleteDeviceInterfaceRegKey |
| 6203 | SetupDiCreateDevRegKeyA | SetupDiCreateDevRegKeyA |
| 6217 | SetupDiCreateDevRegKeyW | SetupDiCreateDevRegKeyW |
| 6238 | SetupDiOpenDevRegKey | SetupDiOpenDevRegKey |
| 6251 | SetupDiDeleteDevRegKey | SetupDiDeleteDevRegKey |
| 6263 | SetupDiGetHwProfileList | SetupDiGetHwProfileList |
| 6274 | SetupDiGetHwProfileListExA | SetupDiGetHwProfileListExA |
| 6287 | SetupDiGetHwProfileListExW | SetupDiGetHwProfileListExW |
| 6307 | SetupDiGetDevicePropertyKeys | SetupDiGetDevicePropertyKeys |
| 6323 | SetupDiGetDevicePropertyW | SetupDiGetDevicePropertyW |
| 6341 | SetupDiSetDevicePropertyW | SetupDiSetDevicePropertyW |
| 6358 | SetupDiGetDeviceInterfacePropertyKeys | SetupDiGetDeviceInterfacePropertyKeys |
| 6374 | SetupDiGetDeviceInterfacePropertyW | SetupDiGetDeviceInterfacePropertyW |
| 6392 | SetupDiSetDeviceInterfacePropertyW | SetupDiSetDeviceInterfacePropertyW |
| 6416 | SetupDiGetClassPropertyKeys | SetupDiGetClassPropertyKeys |
| 6427 | SetupDiGetClassPropertyKeysExW | SetupDiGetClassPropertyKeysExW |
| 6448 | SetupDiGetClassPropertyW | SetupDiGetClassPropertyW |
| 6469 | SetupDiGetClassPropertyExW | SetupDiGetClassPropertyExW |
| 6488 | SetupDiSetClassPropertyW | SetupDiSetClassPropertyW |
| 6504 | SetupDiSetClassPropertyExW | SetupDiSetClassPropertyExW |
| 6597 | SetupDiGetDeviceRegistryPropertyA | SetupDiGetDeviceRegistryPropertyA |
| 6613 | SetupDiGetDeviceRegistryPropertyW | SetupDiGetDeviceRegistryPropertyW |
| 6635 | SetupDiGetClassRegistryPropertyA | SetupDiGetClassRegistryPropertyA |
| 6650 | SetupDiGetClassRegistryPropertyW | SetupDiGetClassRegistryPropertyW |
| 6672 | SetupDiSetDeviceRegistryPropertyA | SetupDiSetDeviceRegistryPropertyA |
| 6683 | SetupDiSetDeviceRegistryPropertyW | SetupDiSetDeviceRegistryPropertyW |
| 6702 | SetupDiSetClassRegistryPropertyA | SetupDiSetClassRegistryPropertyA |
| 6714 | SetupDiSetClassRegistryPropertyW | SetupDiSetClassRegistryPropertyW |
| 6734 | SetupDiGetDeviceInstallParamsA | SetupDiGetDeviceInstallParamsA |
| 6743 | SetupDiGetDeviceInstallParamsW | SetupDiGetDeviceInstallParamsW |
| 6759 | SetupDiGetClassInstallParamsA | SetupDiGetClassInstallParamsA |
| 6771 | SetupDiGetClassInstallParamsW | SetupDiGetClassInstallParamsW |
| 6789 | SetupDiSetDeviceInstallParamsA | SetupDiSetDeviceInstallParamsA |
| 6798 | SetupDiSetDeviceInstallParamsW | SetupDiSetDeviceInstallParamsW |
| 6814 | SetupDiSetClassInstallParamsA | SetupDiSetClassInstallParamsA |
| 6824 | SetupDiSetClassInstallParamsW | SetupDiSetClassInstallParamsW |
| 6841 | SetupDiGetDriverInstallParamsA | SetupDiGetDriverInstallParamsA |
| 6851 | SetupDiGetDriverInstallParamsW | SetupDiGetDriverInstallParamsW |
| 6868 | SetupDiSetDriverInstallParamsA | SetupDiSetDriverInstallParamsA |
| 6878 | SetupDiSetDriverInstallParamsW | SetupDiSetDriverInstallParamsW |
| 6895 | SetupDiLoadClassIcon | SetupDiLoadClassIcon |
| 6906 | SetupDiLoadDeviceIcon | SetupDiLoadDeviceIcon |
| 6939 | SetupDiGetClassBitmapIndex | SetupDiGetClassBitmapIndex |
| 6948 | SetupDiGetClassImageList | SetupDiGetClassImageList |
| 6956 | SetupDiGetClassImageListExA | SetupDiGetClassImageListExA |
| 6965 | SetupDiGetClassImageListExW | SetupDiGetClassImageListExW |
| 6981 | SetupDiGetClassImageIndex | SetupDiGetClassImageIndex |
| 6991 | SetupDiDestroyClassImageList | SetupDiDestroyClassImageList |
| 7060 | SetupDiAskForOEMDisk | SetupDiAskForOEMDisk |
| 7069 | SetupDiSelectOEMDrv | SetupDiSelectOEMDrv |
| 7079 | SetupDiClassNameFromGuidA | SetupDiClassNameFromGuidA |
| 7089 | SetupDiClassNameFromGuidW | SetupDiClassNameFromGuidW |
| 7106 | SetupDiClassNameFromGuidExA | SetupDiClassNameFromGuidExA |
| 7118 | SetupDiClassNameFromGuidExW | SetupDiClassNameFromGuidExW |
| 7137 | SetupDiClassGuidsFromNameA | SetupDiClassGuidsFromNameA |
| 7148 | SetupDiClassGuidsFromNameW | SetupDiClassGuidsFromNameW |
| 7166 | SetupDiClassGuidsFromNameExA | SetupDiClassGuidsFromNameExA |
| 7179 | SetupDiClassGuidsFromNameExW | SetupDiClassGuidsFromNameExW |
| 7198 | SetupDiGetHwProfileFriendlyNameA | SetupDiGetHwProfileFriendlyNameA |
| 7208 | SetupDiGetHwProfileFriendlyNameW | SetupDiGetHwProfileFriendlyNameW |
| 7225 | SetupDiGetHwProfileFriendlyNameExA | SetupDiGetHwProfileFriendlyNameExA |
| 7237 | SetupDiGetHwProfileFriendlyNameExW | SetupDiGetHwProfileFriendlyNameExW |
| 7278 | SetupDiGetSelectedDevice | SetupDiGetSelectedDevice |
| 7287 | SetupDiSetSelectedDevice | SetupDiSetSelectedDevice |
| 7298 | SetupDiGetActualModelsSectionA | SetupDiGetActualModelsSectionA |
| 7310 | SetupDiGetActualModelsSectionW | SetupDiGetActualModelsSectionW |
| 7331 | SetupDiGetActualSectionToInstallA | SetupDiGetActualSectionToInstallA |
| 7343 | SetupDiGetActualSectionToInstallW | SetupDiGetActualSectionToInstallW |
| 7364 | SetupDiGetActualSectionToInstallExA | SetupDiGetActualSectionToInstallExA |
| 7378 | SetupDiGetActualSectionToInstallExW | SetupDiGetActualSectionToInstallExW |
| 7406 | SetupEnumInfSectionsA | SetupEnumInfSectionsA |
| 7417 | SetupEnumInfSectionsW | SetupEnumInfSectionsW |
| 7525 | SetupVerifyInfFileA | SetupVerifyInfFileA |
| 7534 | SetupVerifyInfFileW | SetupVerifyInfFileW |
| 7559 | SetupDiGetCustomDevicePropertyA | SetupDiGetCustomDevicePropertyA |
| 7574 | SetupDiGetCustomDevicePropertyW | SetupDiGetCustomDevicePropertyW |

