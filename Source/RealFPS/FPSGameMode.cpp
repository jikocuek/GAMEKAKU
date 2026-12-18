#include "FPSGameMode.h"
#include "FPSCharacter.h"
#include "FPSEnemy.h"
#include "FPSCanvasHUD.h"
#include "FPSPlayerController.h"
#include "TimerManager.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/StaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Math/RandomStream.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AFPSGameMode::AFPSGameMode() {
  DefaultPawnClass = AFPSCharacter::StaticClass();
  PlayerControllerClass = AFPSPlayerController::StaticClass();
  HUDClass = AFPSCanvasHUD::StaticClass();
  static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
  if (Cube.Succeeded()) CubeMesh = Cube.Object;
  static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
  if (Mat.Succeeded()) BaseMat = Mat.Object;
}

// Map dibuat dari kode, jadi tidak perlu file .umap: arena, cahaya, dan PlayerStart muncul otomatis
void AFPSGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) {
  Super::InitGame(MapName, Options, ErrorMessage);
  Kills = 0;
  if (UWorld* W = GetWorld()) {
    FActorSpawnParameters P; P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    W->SpawnActor<APlayerStart>(FVector(0.f, 0.f, 120.f), FRotator::ZeroRotator, P);
  }
  SpawnArena();
}

void AFPSGameMode::BeginPlay() {
  Super::BeginPlay();
  GetWorldTimerManager().SetTimer(SpawnTimer, this, &AFPSGameMode::SpawnEnemy, SpawnInterval, true, 2.f);
}

AStaticMeshActor* AFPSGameMode::SpawnBox(const FVector& Loc, const FVector& Size, const FLinearColor& Col) {
  UWorld* W = GetWorld();
  if (!W || !CubeMesh) return nullptr;
  FActorSpawnParameters P; P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
  AStaticMeshActor* A = W->SpawnActor<AStaticMeshActor>(Loc, FRotator::ZeroRotator, P);
  if (!A) return nullptr;
  UStaticMeshComponent* M = A->GetStaticMeshComponent();
  M->SetMobility(EComponentMobility::Movable);
  M->SetStaticMesh(CubeMesh);
  A->SetActorScale3D(Size / 100.f); // kubus bawaan 100 unit
  M->SetCollisionProfileName(TEXT("BlockAll"));
  if (BaseMat) {
    if (UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(BaseMat, A)) {
      D->SetVectorParameterValue(TEXT("Color"), Col);
      M->SetMaterial(0, D);
    }
  }
  return A;
}

void AFPSGameMode::SpawnArena() {
  UWorld* W = GetWorld();
  if (!W) return;
  const float H = ArenaHalfSize;
  SpawnBox(FVector(0, 0, -10), FVector(H * 2.f, H * 2.f, 20), FLinearColor(0.25f, 0.28f, 0.22f));          // lantai
  const float WallH = 400.f, WallT = 100.f;
  const FLinearColor WallCol(0.45f, 0.42f, 0.38f);
  SpawnBox(FVector(H + WallT * 0.5f, 0, WallH * 0.5f), FVector(WallT, H * 2.f + WallT * 2.f, WallH), WallCol);
  SpawnBox(FVector(-H - WallT * 0.5f, 0, WallH * 0.5f), FVector(WallT, H * 2.f + WallT * 2.f, WallH), WallCol);
  SpawnBox(FVector(0, H + WallT * 0.5f, WallH * 0.5f), FVector(H * 2.f, WallT, WallH), WallCol);
  SpawnBox(FVector(0, -H - WallT * 0.5f, WallH * 0.5f), FVector(H * 2.f, WallT, WallH), WallCol);
  // Penghalang acak (seed tetap supaya peta sama setiap main)
  FRandomStream R(1337);
  for (int32 i = 0; i < 16; ++i) {
    const FVector Size(R.FRandRange(150.f, 400.f), R.FRandRange(150.f, 400.f), R.FRandRange(150.f, 320.f));
    FVector Loc(R.FRandRange(-H + 400.f, H - 400.f), R.FRandRange(-H + 400.f, H - 400.f), Size.Z * 0.5f);
    if (FMath::Abs(Loc.X) < 450.f && FMath::Abs(Loc.Y) < 450.f) continue; // jangan menutup titik awal pemain
    SpawnBox(Loc, Size, FLinearColor(R.FRandRange(0.3f, 0.5f), R.FRandRange(0.3f, 0.45f), R.FRandRange(0.25f, 0.4f)));
  }
  // Cahaya
  FActorSpawnParameters P; P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
  if (ADirectionalLight* L = W->SpawnActor<ADirectionalLight>(FVector(0, 0, 1000), FRotator(-50.f, 35.f, 0.f), P)) {
    if (USceneComponent* Root = L->GetRootComponent()) Root->SetMobility(EComponentMobility::Movable);
    if (ULightComponent* LC = L->GetLightComponent()) LC->SetIntensity(6.f);
  }
  if (ASkyLight* S = W->SpawnActor<ASkyLight>(FVector(0, 0, 500), FRotator::ZeroRotator, P)) {
    if (USceneComponent* Root = S->GetRootComponent()) Root->SetMobility(EComponentMobility::Movable);
    if (USkyLightComponent* SC = S->GetLightComponent()) { SC->SetIntensity(1.5f); SC->RecaptureSky(); }
  }
}

void AFPSGameMode::SpawnEnemy() {
  UWorld* W = GetWorld();
  AFPSCharacter* Pl = Cast<AFPSCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
  if (!W || !Pl || Pl->IsDead()) return;
  int32 Alive = 0;
  for (TActorIterator<AFPSEnemy> It(W); It; ++It) if (!It->IsDead()) ++Alive;
  if (Alive >= MaxEnemies + Wave() - 1) return;
  const float Lim = ArenaHalfSize - 400.f;
  FVector Loc(0, 0, 120.f);
  for (int32 Try = 0; Try < 10; ++Try) {
    Loc.X = FMath::FRandRange(-Lim, Lim); Loc.Y = FMath::FRandRange(-Lim, Lim);
    if (FVector::Dist2D(Loc, Pl->GetActorLocation()) > 1200.f) break;
  }
  FActorSpawnParameters P; P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
  if (AFPSEnemy* E = W->SpawnActor<AFPSEnemy>(Loc, FRotator::ZeroRotator, P)) {
    E->Health = 100.f + 10.f * (Wave() - 1);
    E->GetCharacterMovement()->MaxWalkSpeed = FMath::Min(300.f + 15.f * Wave(), 520.f);
  }
}

// Pemain mati -> level diulang otomatis supaya game tidak macet dengan input mati
void AFPSGameMode::OnPlayerDied() {
  GetWorldTimerManager().ClearTimer(SpawnTimer);
  GetWorldTimerManager().SetTimer(RestartTimer, this, &AFPSGameMode::RestartLevelNow, RestartDelay, false);
}
void AFPSGameMode::RestartLevelNow() {
  UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}
