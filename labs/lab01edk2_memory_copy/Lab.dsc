[Defines]
    PLATFORM_NAME             = Lab01MemoryCopy
    PLATFORM_GUID             = 9091d4db-b75b-4968-bc68-62b805fdd5a3
    PLATFORM_VERSION          = 0.1
    DSC_SPECIFICATION         = 0x00010005
    OUTPUT_DIRECTORY          = Build/Lab01MemoryCopy
    SUPPORTED_ARCHITECTURES   = AARCH64
    BUILD_TARGETS             = DEBUG | RELEASE
    SKUID_IDENTIFIER          = DEFAULT

!include MdePkg/MdeLibs.dsc.inc

[LibraryClasses]
    UefiApplicationEntryPoint|MdePkg/Library/UefiApplicationEntryPoint/UefiApplicationEntryPoint.inf
    UefiBootServicesTableLib|MdePkg/Library/UefiBootServicesTableLib/UefiBootServicesTableLib.inf
    UefiRuntimeServicesTableLib|MdePkg/Library/UefiRuntimeServicesTableLib/UefiRuntimeServicesTableLib.inf
    UefiLib|MdePkg/Library/UefiLib/UefiLib.inf
    BaseLib|MdePkg/Library/BaseLib/BaseLib.inf
    BaseMemoryLib|MdePkg/Library/BaseMemoryLib/BaseMemoryLib.inf
    MemoryAllocationLib|MdePkg/Library/UefiMemoryAllocationLib/UefiMemoryAllocationLib.inf
    PrintLib|MdePkg/Library/BasePrintLib/BasePrintLib.inf
    DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
    PcdLib|MdePkg/Library/BasePcdLibNull/BasePcdLibNull.inf
    DevicePathLib|MdePkg/Library/UefiDevicePathLib/UefiDevicePathLib.inf
    DebugPrintErrorLevelLib|MdePkg/Library/BaseDebugPrintErrorLevelLib/BaseDebugPrintErrorLevelLib.inf

[Components]
    labs/lab01edk2_memory_copy/MemoryMap.inf
