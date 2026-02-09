#pragma once

#pragma warning(disable: 4309)
#pragma warning(disable: 4369)

#pragma comment(lib, "ntdll.lib")
#pragma comment(lib, "impl/lib/libMinHook.x64.lib")

#include <Windows.h>
#include <thread>
#include <iostream>
#include <array>
#include <limits>
#include <string>

extern "C" {
    extern "C" NTSTATUS NTAPI ZwSetTimerResolution(
        ULONG DesiredResolution,
        BOOLEAN SetResolution,
        PULONG CurrentResolution
    );

    extern "C" NTSTATUS NTAPI NtDelayExecution(
        BOOLEAN Alertable,
        PLARGE_INTEGER DelayInterval
    );
}

#include <impl/include/MinHook.h>

#include <impl/cpp_sdk/SDK.hpp>

#include <impl/util/common.hxx>
#include <impl/util/math.hxx>
#include <impl/util/renderer.hxx>

#include <impl/modules/cache/engine_cache.hxx>
#include <impl/modules/cache/actors_cache.hxx>

#include <impl/modules/features/visuals/esp.hxx>
#include <impl/modules/features/features.hxx>