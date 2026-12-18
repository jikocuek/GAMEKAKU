#pragma once
#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/GameModeBase.h"
#include "FPSGameMode.generated.h"
class UStaticMesh; class UMaterialInterface; class AStaticMeshActor;

UCLASS()
class AFPSGameMode : public AGameModeBase {
  GENERATED_BODY()
public:
  AFPSGameMode();
  virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
  virtual void BeginPlay() override;
  void OnPlayerDied();
  void AddKill() { ++Kills; }
  int32 Wave() const { return 1 + Kills / 8; }
  UPROPERTY(EditAnywhere) float RestartDelay = 3.f;
  UPROPERTY(EditAnywhere) float ArenaHalfSize = 2500.f;
  UPROPERTY(EditAnywhere) int32 MaxEnemies = 5;
  UPROPERTY(EditAnywhere) float SpawnInterval = 3.f;
  UPROPERTY(BlueprintReadOnly) int32 Kills = 0;
private:
  UPROPERTY() TObjectPtr<UStaticMesh> CubeMesh;
  UPROPERTY() TObjectPtr<UMaterialInterface> BaseMat;
  FTimerHandle RestartTimer, SpawnTimer;
  void RestartLevelNow();
  void SpawnArena();
  void SpawnEnemy();
  AStaticMeshActor* SpawnBox(const FVector& Loc, const FVector& Size, const FLinearColor& Col);
};
