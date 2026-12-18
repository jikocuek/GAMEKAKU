#pragma once
#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/GameModeBase.h"
#include "FPSGameMode.generated.h"
UCLASS()
class AFPSGameMode : public AGameModeBase {
  GENERATED_BODY()
public:
  AFPSGameMode();
  void OnPlayerDied();
  UPROPERTY(EditAnywhere) float RestartDelay = 3.f;
private:
  FTimerHandle RestartTimer;
  void RestartLevelNow();
};
