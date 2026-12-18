#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "FPSCanvasHUD.generated.h"

// HUD digambar lewat Canvas: crosshair, health, amunisi, minimap, skor, tombol sentuh, layar kalah
UCLASS()
class AFPSCanvasHUD : public AHUD {
  GENERATED_BODY()
public:
  virtual void DrawHUD() override;
};
