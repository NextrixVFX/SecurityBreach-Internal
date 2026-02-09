#pragma once

namespace Internal::Features
{
    using tPostRender = void(*)(SDK::UGameViewportClient* _this, SDK::UCanvas* Canvas);
    inline tPostRender oPostRender = nullptr;

    void hkPostRender(SDK::UGameViewportClient* _this, SDK::UCanvas* Canvas)
    {
        oPostRender(_this, Canvas);

        if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(Canvas))) 
            return;

        if (Canvas->SizeX < 16 || Canvas->SizeY < 16) 
            return;

        auto& engineCache = Cache::EngineCache.get();
        auto& actorsCache = Cache::ActorsCache.get();

        Internal::Features::ESP::OnRender(actorsCache, engineCache.LocalPlayer, Canvas);
    }

    inline static bool Install()
    {
        auto engine = Cache::localCache.Engine;
        if (!engine || !engine->GameViewport) return false;

        auto viewport = engine->GameViewport;
        void** vtable = *(void***)(viewport);

        constexpr int PostRenderIndex = 99;

        void* target = vtable[PostRenderIndex];

        MH_Initialize();
        if (MH_CreateHook(target, &hkPostRender, (void**)&oPostRender) != MH_OK) return false;
        if (MH_EnableHook(target) != MH_OK) return false;

        return true;
    }

	inline static void FeaturesRuntime()
	{
        for (;;)
		{
			Common::SleepShort(10);

			auto& engineCache = Cache::EngineCache.get();
			auto& actorsCache = Cache::ActorsCache.get();

            Common::PrintPtr("LocalPlayer", reinterpret_cast<uintptr_t>(engineCache.LocalPlayer));

            if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(engineCache.LocalPlayer)))
				continue;

            if (!oPostRender)
                Install();

			SDK::APlayerController* localPlayer = engineCache.LocalPlayer;
			SDK::FVector cameraLocation = engineCache.CameraLocation;
			SDK::AGregory_C* Gregory = actorsCache.Gregory;
            
            if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(Gregory)))
				continue;
		}
	}
}