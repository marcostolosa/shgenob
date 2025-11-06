#pragma once
#include <Windows.h>
#include "peb-lookup.h"

typedef enum _SECTION_INHERIT {
    ViewShare = 1,
    ViewUnmap = 2
} SECTION_INHERIT, * PSECTION_INHERIT;

typedef enum _MEMORY_INFORMATION_CLASS
{
    MemoryBasicInformation, // MEMORY_BASIC_INFORMATION
    MemoryWorkingSetInformation, // MEMORY_WORKING_SET_INFORMATION
    MemoryMappedFilenameInformation, // UNICODE_STRING
    MemoryRegionInformation, // MEMORY_REGION_INFORMATION
    MemoryWorkingSetExInformation, // MEMORY_WORKING_SET_EX_INFORMATION
    MemorySharedCommitInformation // MEMORY_SHARED_COMMIT_INFORMATION
} MEMORY_INFORMATION_CLASS;

typedef struct _OBJECT_ATTRIBUTES {
    ULONG Length;
    HANDLE RootDirectory;
    PUNICODE_STRING ObjectName;
    ULONG Attributes;
    PVOID SecurityDescriptor;
    PVOID SecurityQualityOfService;
} OBJECT_ATTRIBUTES;
typedef OBJECT_ATTRIBUTES *POBJECT_ATTRIBUTES;

typedef struct _SYSCALL_ENTRY {

    FARPROC funcAddr;
    PBYTE sysretAddr;
    int SSN;

} SYSCALL_ENTRY, * PSYSCALL_ENTRY;

typedef enum _INDIRECT_SYSCALL_FUNC
{
    ZwAllocateVirtualMemoryF,
    ZwProtectVirtualMemoryF,
    ZwFlushInstructionCacheF,
    ZwCreateSectionF,
    ZwMapViewOfSectionF,
    ZwUnmapViewOfSectionF,
    ZwQuerySystemInformationF,
    ZwQueryObjectF,
    ZwQueryVirtualMemoryF,
    ZwFreeVirtualMemoryF,
    ZwSetContextThreadF,
    ZwGetContextThreadF,
    AmountofSyscalls

} INDIRECT_SYSCALL_FUNC;

void c_memcpy(void* pDestination, void* pSource, SIZE_T sLength) {

    PBYTE D = (PBYTE)pDestination;
    PBYTE S = (PBYTE)pSource;

    while (sLength--) {

        *D++ = *S++;
    }

}

SIZE_T custom_strlen(char str[]) {


    SIZE_T len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len++;
}

BOOL CompareNStringASCII(CHAR str1[], CHAR str2[], int n) {


    int i = 0;
    if (custom_strlen(str1) == 0 || custom_strlen(str2) == 0 || custom_strlen(str1) < n || custom_strlen(str2) < n) {
        return FALSE;
    }
    while (str1[i] && str2[i] && i < n) {

        if (str1[i] != str2[i]) {
            return FALSE; // Characters don't match, strings are different
        }
        i++;
    }

    // Check if both strings have reached the null terminator at the same time
    return TRUE;
}

BOOL CompareStringASCII(CHAR str1[], CHAR str2[]) {

    if (custom_strlen(str1) != custom_strlen(str2)) {
        return FALSE;
    }

    int i = 0;
    while (str1[i] && str2[i]) {

        if (str1[i] != str2[i]) {
            return FALSE; // Characters don't match, strings are different
        }
        i++;
    }

    // Check if both strings have reached the null terminator at the same time
    return TRUE;
}