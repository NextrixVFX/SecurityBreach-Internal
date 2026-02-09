#pragma once

namespace Internal::Renderer
{
    inline static const SDK::FVector CornerSigns[8] =
    {
        { +1.f, +1.f, +1.f },
        { +1.f, +1.f, -1.f },
        { +1.f, -1.f, +1.f },
        { +1.f, -1.f, -1.f },
        { -1.f, +1.f, +1.f },
        { -1.f, +1.f, -1.f },
        { -1.f, -1.f, +1.f },
        { -1.f, -1.f, -1.f },
    };
	
    inline static void DrawRectOutline(SDK::UCanvas* Canvas,
        float X, float Y, float W, float H,
        const SDK::FLinearColor& Color,
        float Thickness)
    {
        if (!Canvas) return;
        if (W <= 0.f || H <= 0.f) return;

        const float L = X, T = Y, R = X + W, B = Y + H;
        Canvas->K2_DrawLine({ L, T }, { R, T }, Thickness, Color);
        Canvas->K2_DrawLine({ R, T }, { R, B }, Thickness, Color);
        Canvas->K2_DrawLine({ R, B }, { L, B }, Thickness, Color);
        Canvas->K2_DrawLine({ L, B }, { L, T }, Thickness, Color);
    }

    static SDK::UFont* HudFont = nullptr;

	inline static void DrawBox(
        SDK::FVector Origin, SDK::FVector BoxExtent, 
        SDK::APlayerController* localPlayer, SDK::UCanvas* canvas,
        SDK::FLinearColor color, std::string label = "")
	{
        bool bAnyProjected = false;
        float MinX = FLT_MAX, MinY = FLT_MAX;
        float MaxX = -FLT_MAX, MaxY = -FLT_MAX;

        for (int i = 0; i < 8; ++i)
        {
            const SDK::FVector World =
                Origin + SDK::FVector(
                    CornerSigns[i].X * BoxExtent.X,
                    CornerSigns[i].Y * BoxExtent.Y,
                    CornerSigns[i].Z * BoxExtent.Z
                );

            SDK::FVector2D Screen;
            if (!localPlayer->ProjectWorldLocationToScreen(World, &Screen, true))
                continue;

            bAnyProjected = true;
            MinX = std::min<float>(MinX, Screen.X);
            MinY = std::min<float>(MinY, Screen.Y);
            MaxX = std::max<float>(MaxX, Screen.X);
            MaxY = std::max<float>(MaxY, Screen.Y);
        }

        if (!bAnyProjected)
            return;

        const float X = MinX;
        const float Y = MinY;
        const float W = (MaxX - MinX);
        const float H = (MaxY - MinY);

        DrawRectOutline(canvas, X, Y, W, H, color, 2.0f);

        if (label != "")
        {
            
            SDK::UFont* Font = nullptr;
            canvas->K2_DrawText(Font, SDK::FString(Common::StringToWString(label).c_str()),
                SDK::FVector2D{ X + W * 0.5f, Y - 14.0f },
                SDK::FVector2D{ 1.0f, 1.0f },
                SDK::FLinearColor{ 255,255,255,255 }, 1.0f,
                SDK::FLinearColor{ 0,0,0,255 }, SDK::FVector2D{ 1,1 },
                true, false,
                true, SDK::FLinearColor{ 0,0,0,255 });
        }
	}
}