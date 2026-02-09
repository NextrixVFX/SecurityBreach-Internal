#include <includes.h>

using namespace Internal;

static void StartEngine()
{
    std::thread Thread([&]() {
        Cache::EngineRuntime();
    });

    Thread.detach();

    std::cout << "Started Engine Thread" << std::endl;
}

static void StartActors()
{
    std::thread Thread([&]() {
        Cache::ActorsRuntime();
    });

    Thread.detach();

    std::cout << "Started Actors Thread" << std::endl;
}

static void StartFeatures()
{
    std::thread Thread([&]() {
        Features::FeaturesRuntime();
    });

    Thread.detach();

    std::cout << "Started Features Thread" << std::endl;
}

DWORD MainThread(HMODULE Module)
{
    AllocConsole();
    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONIN$", "r", stdin);

    std::cout << "Injected Successfully!" << std::endl;

    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)StartEngine, NULL, NULL, NULL);
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)StartActors, NULL, NULL, NULL);
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)StartFeatures, NULL, NULL, NULL);

    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, 0);
        break;
    }

    return TRUE;
}