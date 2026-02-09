#pragma once

namespace Internal::Features::ESP
{
	inline static void OnRender(Cache::ActorsFrame frame, SDK::APlayerController* localPlayer, SDK::UCanvas* canvas)
	{
		if (!Common::IsValidPtr(reinterpret_cast<uintptr_t>(localPlayer)))
			return;
		
		auto& Collectables = frame.Collectables;
		auto& CautionBots = frame.CautionBots;
		auto& Enemies = frame.Enemies;

		if (Collectables.size() > 0)
		{
			for (auto& obj : Collectables)
			{
				Renderer::DrawBox(obj.Orgin, obj.BoxExtent, localPlayer, canvas, {255, 0, 255, 255}, obj.Actor->ItemName.ToString());
			}
		}

		if (CautionBots.size() > 0)
		{
			for (auto& obj : CautionBots)
			{
				Renderer::DrawBox(obj.Orgin, obj.BoxExtent, localPlayer, canvas, { 255, 255, 0, 255 });
			}
		}

		if (Enemies.size() > 0)
		{
			for (auto& actor : Enemies)
			{
				Renderer::DrawBox(actor.Orgin, actor.BoxExtent, localPlayer, canvas, { 255, 0, 0, 255 });
			}
		}
	}
}