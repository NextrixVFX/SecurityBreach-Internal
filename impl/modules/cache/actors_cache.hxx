#pragma once

namespace Internal::Cache
{
	struct Enemy
	{
		SDK::ACharacter* Actor = nullptr;
		SDK::FVector Orgin{};
		SDK::FVector BoxExtent{};
	};

	struct Collectable
	{
		SDK::ACollectible_C* Actor = nullptr;
		SDK::FVector Orgin{};
		SDK::FVector BoxExtent{};
	};

	struct CautionBot
	{
		SDK::ACautionBot_C* Actor = nullptr;
		SDK::FVector Orgin{};
		SDK::FVector BoxExtent{};
	};

	struct ActorsFrame
	{
		SDK::AGregory_C* Gregory = nullptr;
		std::vector<Enemy> Enemies{};
		std::vector<Collectable> Collectables{};
		std::vector<CautionBot> CautionBots{};
	};

	static Common::TripleBuffer<ActorsFrame> ActorsCache{};

	static void ActorsRuntime()
	{
		for (;;)
		{
			Common::SleepShort(10);

			ActorsFrame empty{};
			ActorsFrame frame{};

			auto& engineCache = EngineCache.get();

			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(localCache.Engine)))
			{
				ActorsCache.update(empty);
				continue;
			}

			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(localCache.World)))
			{
				ActorsCache.update(empty);
				continue;
			}

			if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(engineCache.Levels.GetDataPtr())))
			{
				ActorsCache.update(empty);
				continue;
			}

			for (SDK::ULevel* Level : engineCache.Levels)
			{
				if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(Level)))
					continue;

				SDK::TArray<SDK::AActor*>& Actors = Level->Actors;
				
				if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(&Actors)))
					continue;
				
				if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(Actors.GetDataPtr())))
					continue;

				for (SDK::AActor* Actor : Actors)
				{
					if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(Actor)))
						break;

					if (Actor->IsA(SDK::AGregory_C::StaticClass()))
					{
						frame.Gregory = static_cast<SDK::AGregory_C*>(Actor);
						continue;
					}

					if (Actor->IsA(SDK::ACharacter::StaticClass()))
					{
						Enemy enemy{};

						SDK::ACharacter* AI = static_cast<SDK::ACharacter*>(Actor);

						auto skeletalMesh = AI->Mesh;
						if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(skeletalMesh)))
							continue;

						SDK::FBoxSphereBounds bounds = skeletalMesh->CachedWorldSpaceBounds;
						enemy.Orgin = bounds.Origin;
						enemy.BoxExtent = bounds.BoxExtent;
						enemy.Actor = AI;

						frame.Enemies.emplace_back(enemy);
						continue;
					}

					if (Actor->IsA(SDK::ACautionBot_C::StaticClass()))
					{
						CautionBot cautionBot{};

						SDK::ACautionBot_C* CautionBot = static_cast<SDK::ACautionBot_C*>(Actor);
						SDK::FBoxSphereBounds tempBounds;
						CautionBot->GetActorBounds(true, &tempBounds.Origin, &tempBounds.BoxExtent, true);

						cautionBot.Orgin = tempBounds.Origin;
						cautionBot.BoxExtent = tempBounds.BoxExtent * 0.45;
						cautionBot.Actor = CautionBot;

						frame.CautionBots.emplace_back(cautionBot);
						continue;
					}


					if (Actor->IsA(SDK::APresentCollectible_C::StaticClass()))
					{
						Collectable collectable{};

						SDK::APresentCollectible_C* Collectable = static_cast<SDK::APresentCollectible_C*>(Actor);

						auto skeletalMesh = Collectable->BoingyBox;
						if (skeletalMesh == nullptr)
							continue;

						SDK::FBoxSphereBounds bounds = skeletalMesh->CachedWorldSpaceBounds;

						collectable.Orgin = bounds.Origin;
						collectable.BoxExtent = bounds.BoxExtent;
						collectable.Actor = Collectable;

						frame.Collectables.emplace_back(collectable);
						continue;
					}

					if (Actor->IsA(SDK::AMessageCollectible_C::StaticClass()))
					{
						Collectable collectable{};

						SDK::AMessageCollectible_C* Collectable = static_cast<SDK::AMessageCollectible_C*>(Actor);

						SDK::FBoxSphereBounds tempBounds;
						Collectable->GetActorBounds(true, &tempBounds.Origin, &tempBounds.BoxExtent, true);

						auto boxExtent = tempBounds.BoxExtent * SDK::FVector(0.1f, 0.13f, 0.1f);
						collectable.Orgin = tempBounds.Origin + SDK::FVector(0, 0, boxExtent.Z);
						collectable.BoxExtent = boxExtent;
						collectable.Actor = Collectable;

						frame.Collectables.emplace_back(collectable);
						continue;
					}
				}
			}

			ActorsCache.update(frame);
		}
	}
}