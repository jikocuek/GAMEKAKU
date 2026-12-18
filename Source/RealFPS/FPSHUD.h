#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FPSHUD.generated.h"
class UTextBlock; class UProgressBar;
UCLASS()
class UFPSHUDWidget : public UUserWidget {
  GENERATED_BODY()
public:
  virtual void NativeTick(const FGeometry& G, float Dt) override;
  UPROPERTY(meta=(BindWidgetOptional)) TObjectPtr<UTextBlock> AmmoText;
  UPROPERTY(meta=(BindWidgetOptional)) TObjectPtr<UProgressBar> HealthBar;
private:
  int32 LastAmmo = -1, LastReserve = -1;
  float LastHealthPct = -1.f;
};
