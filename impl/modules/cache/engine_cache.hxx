#pragma once

namespace Internal::Cache
{
	static struct LocalCache
	{
		SDK::UEngine* Engine = nullptr;
		SDK::UWorld* World = nullptr;
	} localCache;
	
	struct EngineFrame
	{
		SDK::UGameInstance* OwningGameInstance = nullptr;
		SDK::APlayerController* LocalPlayer = nullptr;
		SDK::AGregory_C* Gregory = nullptr;
		SDK::TArray<SDK::ULevel*> Levels{};
		SDK::FVector CameraLocation{};
		SDK::FRotator CameraRotation{};
	};

	inline static Common::TripleBuffer<EngineFrame> EngineCache{};

	inline static void EngineRuntime()
	{
		EngineFrame empty{};

		for (;;)
		{
			Common::SleepShort(10);

			EngineFrame cache{};

			if (localCache.Engine == nullptr)
				localCache.Engine = SDK::UEngine::GetEngine();

			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(localCache.Engine)))
			{
				localCache.Engine = SDK::UEngine::GetEngine();
				EngineCache.update(empty);
				continue;
			}

			if (localCache.World == nullptr)
				localCache.World = SDK::UWorld::GetWorld();

			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(localCache.World)))
			{
				localCache.World = SDK::UWorld::GetWorld();
				EngineCache.update(empty);
				continue;
			}

			cache.OwningGameInstance = localCache.World->OwningGameInstance;
			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(cache.OwningGameInstance)))
			{
				localCache.Engine = SDK::UEngine::GetEngine();
				localCache.World = SDK::UWorld::GetWorld();
				EngineCache.update(empty);
				continue;
			}

			cache.LocalPlayer = cache.OwningGameInstance->LocalPlayers[0]->PlayerController;
			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(cache.LocalPlayer)))
			{
				localCache.Engine = SDK::UEngine::GetEngine();
				localCache.World = SDK::UWorld::GetWorld();
				EngineCache.update(empty);
				continue;
			}

			cache.Levels = localCache.World->Levels;

			EngineCache.update(cache);
		}
	}
}