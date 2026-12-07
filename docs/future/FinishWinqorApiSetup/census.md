# winqor_api_setup remaining-declaration census

Regenerate with `powershell -File census.ps1` in this folder. Sources of truth:
SDK 10.0.26100.0 `um\setupapi.h` declarations cross-referenced against
`src/platform/os/windows/api_layer/setup/setup.h` members. A declaration is
wrapped when setup.h declares it verbatim or declares its AW-bound stem (D13).

```
ITEM FinishWinqorApiSetup/census units=254
claimed = 254 of 254 - every remaining declaration owned by exactly one category
declared = 334 of 334 - wrapped 80 + remaining 254 + uncatalogued 0
winapi-sanity = 334 WINAPI lines vs 334 declaration names
```

## Remaining by category

| category | declarations |
|---|---|
| DeviceInfoSet | 106 |
| InfSectionInstall | 10 |
| FileInstall | 4 |
| FileQueue | 34 |
| OemInf | 5 |
| DiskSpace | 23 |
| InfSourceFiles | 12 |
| SourceList | 13 |
| ErrorDialogs | 8 |
| DirectoryAndSourceInfo | 6 |
| CabinetReboot | 3 |
| FileLog | 9 |
| ApiLog | 9 |
| BackupRestore | 4 |
| NonInteractive | 2 |
| InfUtilities | 6 |
| **total** | **254** |

## Remaining declarations

| setupapi.h | declaration | category |
|---|---|---|
| 2485 | SetupGetFileCompressionInfoA | InfSourceFiles |
| 2496 | SetupGetFileCompressionInfoW | InfSourceFiles |
| 2522 | SetupGetFileCompressionInfoExA | InfSourceFiles |
| 2535 | SetupGetFileCompressionInfoExW | InfSourceFiles |
| 2565 | SetupDecompressOrCopyFileA | InfSourceFiles |
| 2574 | SetupDecompressOrCopyFileW | InfSourceFiles |
| 2590 | SetupGetSourceFileLocationA | InfSourceFiles |
| 2603 | SetupGetSourceFileLocationW | InfSourceFiles |
| 2623 | SetupGetSourceFileSizeA | InfSourceFiles |
| 2635 | SetupGetSourceFileSizeW | InfSourceFiles |
| 2654 | SetupGetTargetPathA | InfSourceFiles |
| 2666 | SetupGetTargetPathW | InfSourceFiles |
| 2698 | SetupSetSourceListA | SourceList |
| 2707 | SetupSetSourceListW | SourceList |
| 2723 | SetupCancelTemporarySourceList | SourceList |
| 2731 | SetupAddToSourceListA | SourceList |
| 2739 | SetupAddToSourceListW | SourceList |
| 2754 | SetupRemoveFromSourceListA | SourceList |
| 2762 | SetupRemoveFromSourceListW | SourceList |
| 2777 | SetupQuerySourceListA | SourceList |
| 2786 | SetupQuerySourceListW | SourceList |
| 2802 | SetupFreeSourceListA | SourceList |
| 2810 | SetupFreeSourceListW | SourceList |
| 2825 | SetupPromptForDiskA | SourceList |
| 2841 | SetupPromptForDiskW | SourceList |
| 2864 | SetupCopyErrorA | ErrorDialogs |
| 2881 | SetupCopyErrorW | ErrorDialogs |
| 2905 | SetupRenameErrorA | ErrorDialogs |
| 2917 | SetupRenameErrorW | ErrorDialogs |
| 2936 | SetupDeleteErrorA | ErrorDialogs |
| 2947 | SetupDeleteErrorW | ErrorDialogs |
| 2964 | SetupBackupErrorA | ErrorDialogs |
| 2976 | SetupBackupErrorW | ErrorDialogs |
| 3027 | SetupSetDirectoryIdA | DirectoryAndSourceInfo |
| 3036 | SetupSetDirectoryIdW | DirectoryAndSourceInfo |
| 3052 | SetupSetDirectoryIdExA | DirectoryAndSourceInfo |
| 3064 | SetupSetDirectoryIdExW | DirectoryAndSourceInfo |
| 3088 | SetupGetSourceInfoA | DirectoryAndSourceInfo |
| 3100 | SetupGetSourceInfoW | DirectoryAndSourceInfo |
| 3139 | SetupInstallFileA | FileInstall |
| 3153 | SetupInstallFileW | FileInstall |
| 3173 | SetupInstallFileExA | FileInstall |
| 3188 | SetupInstallFileExW | FileInstall |
| 3277 | SetupOpenFileQueue | FileQueue |
| 3284 | SetupCloseFileQueue | FileQueue |
| 3291 | SetupSetFileQueueAlternatePlatformA | FileQueue |
| 3300 | SetupSetFileQueueAlternatePlatformW | FileQueue |
| 3316 | SetupSetPlatformPathOverrideA | FileQueue |
| 3323 | SetupSetPlatformPathOverrideW | FileQueue |
| 3337 | SetupQueueCopyA | FileQueue |
| 3352 | SetupQueueCopyW | FileQueue |
| 3374 | SetupQueueCopyIndirectA | FileQueue |
| 3381 | SetupQueueCopyIndirectW | FileQueue |
| 3395 | SetupQueueDefaultCopyA | FileQueue |
| 3407 | SetupQueueDefaultCopyW | FileQueue |
| 3426 | SetupQueueCopySectionA | FileQueue |
| 3438 | SetupQueueCopySectionW | FileQueue |
| 3457 | SetupQueueDeleteA | FileQueue |
| 3466 | SetupQueueDeleteW | FileQueue |
| 3482 | SetupQueueDeleteSectionA | FileQueue |
| 3492 | SetupQueueDeleteSectionW | FileQueue |
| 3509 | SetupQueueRenameA | FileQueue |
| 3520 | SetupQueueRenameW | FileQueue |
| 3538 | SetupQueueRenameSectionA | FileQueue |
| 3548 | SetupQueueRenameSectionW | FileQueue |
| 3565 | SetupCommitFileQueueA | FileQueue |
| 3575 | SetupCommitFileQueueW | FileQueue |
| 3592 | SetupScanFileQueueA | FileQueue |
| 3604 | SetupScanFileQueueW | FileQueue |
| 3661 | SetupGetFileQueueCount | FileQueue |
| 3670 | SetupGetFileQueueFlags | FileQueue |
| 3678 | SetupSetFileQueueFlags | FileQueue |
| 3725 | SetupCopyOEMInfA | OemInf |
| 3739 | SetupCopyOEMInfW | OemInf |
| 3776 | SetupUninstallOEMInfA | OemInf |
| 3785 | SetupUninstallOEMInfW | OemInf |
| 3801 | SetupUninstallNewlyCopiedInfs | OemInf |
| 3816 | SetupCreateDiskSpaceListA | DiskSpace |
| 3825 | SetupCreateDiskSpaceListW | DiskSpace |
| 3847 | SetupDuplicateDiskSpaceListA | DiskSpace |
| 3857 | SetupDuplicateDiskSpaceListW | DiskSpace |
| 3874 | SetupDestroyDiskSpaceList | DiskSpace |
| 3882 | SetupQueryDrivesInDiskSpaceListA | DiskSpace |
| 3892 | SetupQueryDrivesInDiskSpaceListW | DiskSpace |
| 3909 | SetupQuerySpaceRequiredOnDriveA | DiskSpace |
| 3920 | SetupQuerySpaceRequiredOnDriveW | DiskSpace |
| 3938 | SetupAdjustDiskSpaceListA | DiskSpace |
| 3949 | SetupAdjustDiskSpaceListW | DiskSpace |
| 3967 | SetupAddToDiskSpaceListA | DiskSpace |
| 3979 | SetupAddToDiskSpaceListW | DiskSpace |
| 3998 | SetupAddSectionToDiskSpaceListA | DiskSpace |
| 4011 | SetupAddSectionToDiskSpaceListW | DiskSpace |
| 4031 | SetupAddInstallSectionToDiskSpaceListA | DiskSpace |
| 4043 | SetupAddInstallSectionToDiskSpaceListW | DiskSpace |
| 4062 | SetupRemoveFromDiskSpaceListA | DiskSpace |
| 4073 | SetupRemoveFromDiskSpaceListW | DiskSpace |
| 4091 | SetupRemoveSectionFromDiskSpaceListA | DiskSpace |
| 4104 | SetupRemoveSectionFromDiskSpaceListW | DiskSpace |
| 4124 | SetupRemoveInstallSectionFromDiskSpaceListA | DiskSpace |
| 4136 | SetupRemoveInstallSectionFromDiskSpaceListW | DiskSpace |
| 4159 | SetupIterateCabinetA | CabinetReboot |
| 4169 | SetupIterateCabinetW | CabinetReboot |
| 4186 | SetupPromptReboot | CabinetReboot |
| 4203 | SetupInitDefaultQueueCallback | FileQueue |
| 4210 | SetupInitDefaultQueueCallbackEx | FileQueue |
| 4221 | SetupTermDefaultQueueCallback | FileQueue |
| 4228 | SetupDefaultQueueCallbackA | FileQueue |
| 4238 | SetupDefaultQueueCallbackW | FileQueue |
| 4415 | SetupInstallFromInfSectionA | InfSectionInstall |
| 4432 | SetupInstallFromInfSectionW | InfSectionInstall |
| 4505 | SetupInstallFilesFromInfSectionA | InfSectionInstall |
| 4517 | SetupInstallFilesFromInfSectionW | InfSectionInstall |
| 4652 | SetupInstallServicesFromInfSectionA | InfSectionInstall |
| 4661 | SetupInstallServicesFromInfSectionW | InfSectionInstall |
| 4677 | SetupInstallServicesFromInfSectionExA | InfSectionInstall |
| 4690 | SetupInstallServicesFromInfSectionExW | InfSectionInstall |
| 4718 | InstallHinfSectionA | InfSectionInstall |
| 4727 | InstallHinfSectionW | InfSectionInstall |
| 4752 | SetupInitializeFileLogA | FileLog |
| 4760 | SetupInitializeFileLogW | FileLog |
| 4782 | SetupTerminateFileLog | FileLog |
| 4790 | SetupLogFileA | FileLog |
| 4805 | SetupLogFileW | FileLog |
| 4832 | SetupRemoveFileLogEntryA | FileLog |
| 4841 | SetupRemoveFileLogEntryW | FileLog |
| 4869 | SetupQueryFileLogA | FileLog |
| 4882 | SetupQueryFileLogW | FileLog |
| 4911 | SetupOpenLog | ApiLog |
| 4918 | SetupLogErrorA | ApiLog |
| 4926 | SetupLogErrorW | ApiLog |
| 4940 | SetupCloseLog | ApiLog |
| 4954 | SetupGetThreadLogToken | ApiLog |
| 4961 | SetupSetThreadLogToken | ApiLog |
| 4968 | SetupWriteTextLog | ApiLog |
| 4979 | SetupWriteTextLogError | ApiLog |
| 4991 | SetupWriteTextLogInfLine | ApiLog |
| 5008 | SetupGetBackupInformationA | BackupRestore |
| 5016 | SetupGetBackupInformationW | BackupRestore |
| 5032 | SetupPrepareQueueForRestoreA | BackupRestore |
| 5041 | SetupPrepareQueueForRestoreW | BackupRestore |
| 5065 | SetupSetNonInteractiveMode | NonInteractive |
| 5072 | SetupGetNonInteractiveMode | NonInteractive |
| 5124 | SetupDiGetDeviceInfoListClass | DeviceInfoSet |
| 5132 | SetupDiGetDeviceInfoListDetailA | DeviceInfoSet |
| 5140 | SetupDiGetDeviceInfoListDetailW | DeviceInfoSet |
| 5479 | SetupDiInstallDeviceInterfaces | DeviceInfoSet |
| 5495 | SetupDiSetDeviceInterfaceDefault | DeviceInfoSet |
| 5517 | SetupDiRegisterDeviceInfo | DeviceInfoSet |
| 5549 | SetupDiCancelDriverInfoSearch | DeviceInfoSet |
| 5586 | SetupDiGetSelectedDriverA | DeviceInfoSet |
| 5595 | SetupDiGetSelectedDriverW | DeviceInfoSet |
| 5611 | SetupDiSetSelectedDriverA | DeviceInfoSet |
| 5620 | SetupDiSetSelectedDriverW | DeviceInfoSet |
| 5756 | SetupDiGetINFClassA | DeviceInfoSet |
| 5767 | SetupDiGetINFClassW | DeviceInfoSet |
| 5793 | SetupDiBuildClassInfoList | DeviceInfoSet |
| 5804 | SetupDiBuildClassInfoListExA | DeviceInfoSet |
| 5817 | SetupDiBuildClassInfoListExW | DeviceInfoSet |
| 5863 | SetupDiGetClassDescriptionExA | DeviceInfoSet |
| 5875 | SetupDiGetClassDescriptionExW | DeviceInfoSet |
| 5894 | SetupDiCallClassInstaller | DeviceInfoSet |
| 5907 | SetupDiSelectDevice | DeviceInfoSet |
| 5919 | SetupDiSelectBestCompatDrv | DeviceInfoSet |
| 5931 | SetupDiInstallDevice | DeviceInfoSet |
| 5943 | SetupDiInstallDriverFiles | DeviceInfoSet |
| 5955 | SetupDiRegisterCoDeviceInstallers | DeviceInfoSet |
| 5967 | SetupDiRemoveDevice | DeviceInfoSet |
| 5979 | SetupDiUnremoveDevice | DeviceInfoSet |
| 5989 | SetupDiRestartDevices | DeviceInfoSet |
| 6002 | SetupDiChangeState | DeviceInfoSet |
| 6011 | SetupDiInstallClassA | DeviceInfoSet |
| 6021 | SetupDiInstallClassW | DeviceInfoSet |
| 6038 | SetupDiInstallClassExA | DeviceInfoSet |
| 6051 | SetupDiInstallClassExW | DeviceInfoSet |
| 6072 | SetupDiOpenClassRegKey | DeviceInfoSet |
| 6088 | SetupDiOpenClassRegKeyExA | DeviceInfoSet |
| 6100 | SetupDiOpenClassRegKeyExW | DeviceInfoSet |
| 6119 | SetupDiCreateDeviceInterfaceRegKeyA | DeviceInfoSet |
| 6132 | SetupDiCreateDeviceInterfaceRegKeyW | DeviceInfoSet |
| 6163 | SetupDiOpenDeviceInterfaceRegKey | DeviceInfoSet |
| 6179 | SetupDiDeleteDeviceInterfaceRegKey | DeviceInfoSet |
| 6203 | SetupDiCreateDevRegKeyA | DeviceInfoSet |
| 6217 | SetupDiCreateDevRegKeyW | DeviceInfoSet |
| 6238 | SetupDiOpenDevRegKey | DeviceInfoSet |
| 6251 | SetupDiDeleteDevRegKey | DeviceInfoSet |
| 6263 | SetupDiGetHwProfileList | DeviceInfoSet |
| 6274 | SetupDiGetHwProfileListExA | DeviceInfoSet |
| 6287 | SetupDiGetHwProfileListExW | DeviceInfoSet |
| 6307 | SetupDiGetDevicePropertyKeys | DeviceInfoSet |
| 6323 | SetupDiGetDevicePropertyW | DeviceInfoSet |
| 6341 | SetupDiSetDevicePropertyW | DeviceInfoSet |
| 6358 | SetupDiGetDeviceInterfacePropertyKeys | DeviceInfoSet |
| 6374 | SetupDiGetDeviceInterfacePropertyW | DeviceInfoSet |
| 6392 | SetupDiSetDeviceInterfacePropertyW | DeviceInfoSet |
| 6416 | SetupDiGetClassPropertyKeys | DeviceInfoSet |
| 6427 | SetupDiGetClassPropertyKeysExW | DeviceInfoSet |
| 6448 | SetupDiGetClassPropertyW | DeviceInfoSet |
| 6469 | SetupDiGetClassPropertyExW | DeviceInfoSet |
| 6488 | SetupDiSetClassPropertyW | DeviceInfoSet |
| 6504 | SetupDiSetClassPropertyExW | DeviceInfoSet |
| 6635 | SetupDiGetClassRegistryPropertyA | DeviceInfoSet |
| 6650 | SetupDiGetClassRegistryPropertyW | DeviceInfoSet |
| 6702 | SetupDiSetClassRegistryPropertyA | DeviceInfoSet |
| 6714 | SetupDiSetClassRegistryPropertyW | DeviceInfoSet |
| 6734 | SetupDiGetDeviceInstallParamsA | DeviceInfoSet |
| 6743 | SetupDiGetDeviceInstallParamsW | DeviceInfoSet |
| 6759 | SetupDiGetClassInstallParamsA | DeviceInfoSet |
| 6771 | SetupDiGetClassInstallParamsW | DeviceInfoSet |
| 6789 | SetupDiSetDeviceInstallParamsA | DeviceInfoSet |
| 6798 | SetupDiSetDeviceInstallParamsW | DeviceInfoSet |
| 6814 | SetupDiSetClassInstallParamsA | DeviceInfoSet |
| 6824 | SetupDiSetClassInstallParamsW | DeviceInfoSet |
| 6841 | SetupDiGetDriverInstallParamsA | DeviceInfoSet |
| 6851 | SetupDiGetDriverInstallParamsW | DeviceInfoSet |
| 6868 | SetupDiSetDriverInstallParamsA | DeviceInfoSet |
| 6878 | SetupDiSetDriverInstallParamsW | DeviceInfoSet |
| 6895 | SetupDiLoadClassIcon | DeviceInfoSet |
| 6906 | SetupDiLoadDeviceIcon | DeviceInfoSet |
| 6928 | SetupDiDrawMiniIcon | DeviceInfoSet |
| 6939 | SetupDiGetClassBitmapIndex | DeviceInfoSet |
| 6948 | SetupDiGetClassImageList | DeviceInfoSet |
| 6956 | SetupDiGetClassImageListExA | DeviceInfoSet |
| 6965 | SetupDiGetClassImageListExW | DeviceInfoSet |
| 6981 | SetupDiGetClassImageIndex | DeviceInfoSet |
| 6991 | SetupDiDestroyClassImageList | DeviceInfoSet |
| 7012 | SetupDiGetClassDevPropertySheetsA | DeviceInfoSet |
| 7024 | SetupDiGetClassDevPropertySheetsW | DeviceInfoSet |
| 7060 | SetupDiAskForOEMDisk | DeviceInfoSet |
| 7069 | SetupDiSelectOEMDrv | DeviceInfoSet |
| 7106 | SetupDiClassNameFromGuidExA | DeviceInfoSet |
| 7118 | SetupDiClassNameFromGuidExW | DeviceInfoSet |
| 7166 | SetupDiClassGuidsFromNameExA | DeviceInfoSet |
| 7179 | SetupDiClassGuidsFromNameExW | DeviceInfoSet |
| 7198 | SetupDiGetHwProfileFriendlyNameA | DeviceInfoSet |
| 7208 | SetupDiGetHwProfileFriendlyNameW | DeviceInfoSet |
| 7225 | SetupDiGetHwProfileFriendlyNameExA | DeviceInfoSet |
| 7237 | SetupDiGetHwProfileFriendlyNameExW | DeviceInfoSet |
| 7266 | SetupDiGetWizardPage | DeviceInfoSet |
| 7278 | SetupDiGetSelectedDevice | DeviceInfoSet |
| 7287 | SetupDiSetSelectedDevice | DeviceInfoSet |
| 7298 | SetupDiGetActualModelsSectionA | DeviceInfoSet |
| 7310 | SetupDiGetActualModelsSectionW | DeviceInfoSet |
| 7331 | SetupDiGetActualSectionToInstallA | DeviceInfoSet |
| 7343 | SetupDiGetActualSectionToInstallW | DeviceInfoSet |
| 7364 | SetupDiGetActualSectionToInstallExA | DeviceInfoSet |
| 7378 | SetupDiGetActualSectionToInstallExW | DeviceInfoSet |
| 7406 | SetupEnumInfSectionsA | InfUtilities |
| 7417 | SetupEnumInfSectionsW | InfUtilities |
| 7525 | SetupVerifyInfFileA | InfUtilities |
| 7534 | SetupVerifyInfFileW | InfUtilities |
| 7559 | SetupDiGetCustomDevicePropertyA | DeviceInfoSet |
| 7574 | SetupDiGetCustomDevicePropertyW | DeviceInfoSet |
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
| 5086 | SetupDiCreateDeviceInfoList | SetupDiCreateDeviceInfoList |
| 5096 | SetupDiCreateDeviceInfoListExA | SetupDiCreateDeviceInfoListEx (AW) |
| 5107 | SetupDiCreateDeviceInfoListExW | SetupDiCreateDeviceInfoListEx (AW) |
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
| 5539 | SetupDiBuildDriverInfoList | SetupDiBuildDriverInfoList |
| 5557 | SetupDiEnumDriverInfoA | SetupDiEnumDriverInfoA |
| 5568 | SetupDiEnumDriverInfoW | SetupDiEnumDriverInfoW |
| 5635 | SetupDiGetDriverInfoDetailA | SetupDiGetDriverInfoDetailA |
| 5647 | SetupDiGetDriverInfoDetailW | SetupDiGetDriverInfoDetailW |
| 5666 | SetupDiDestroyDriverInfoList | SetupDiDestroyDriverInfoList |
| 5693 | SetupDiGetClassDevsA | SetupDiGetClassDevs (AW) |
| 5704 | SetupDiGetClassDevsW | SetupDiGetClassDevs (AW) |
| 5722 | SetupDiGetClassDevsExA | SetupDiGetClassDevsEx (AW) |
| 5736 | SetupDiGetClassDevsExW | SetupDiGetClassDevsEx (AW) |
| 5836 | SetupDiGetClassDescriptionA | SetupDiGetClassDescriptionA |
| 5846 | SetupDiGetClassDescriptionW | SetupDiGetClassDescriptionW |
| 6597 | SetupDiGetDeviceRegistryPropertyA | SetupDiGetDeviceRegistryPropertyA |
| 6613 | SetupDiGetDeviceRegistryPropertyW | SetupDiGetDeviceRegistryPropertyW |
| 6672 | SetupDiSetDeviceRegistryPropertyA | SetupDiSetDeviceRegistryPropertyA |
| 6683 | SetupDiSetDeviceRegistryPropertyW | SetupDiSetDeviceRegistryPropertyW |
| 7079 | SetupDiClassNameFromGuidA | SetupDiClassNameFromGuidA |
| 7089 | SetupDiClassNameFromGuidW | SetupDiClassNameFromGuidW |
| 7137 | SetupDiClassGuidsFromNameA | SetupDiClassGuidsFromNameA |
| 7148 | SetupDiClassGuidsFromNameW | SetupDiClassGuidsFromNameW |

