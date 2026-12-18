#include "FPSCharacter.h"
#include "FPSGameMode.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

AFPSCharacter::AFPSCharacter() {
  PrimaryActorTick.bCanEverTick = true;
  GetCapsuleComponent()->InitCapsuleSize(40.f, 96.f);
  Cam = CreateDefaultSubobject<UCameraComponent>(TEXT("Cam"));
  Cam->SetupAttachment(GetCapsuleComponent());
  Cam->SetRelativeLocation(FVector(0,0,64));
  Cam->bUsePawnControlRotation = true;
  Arms = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Arms"));
  Arms->SetupAttachment(Cam);
  Arms->SetOnlyOwnerSee(true);
  Arms->bCastDynamicShadow = false;
  Arms->SetCollisionEnabled(ECollisionEnabled::NoCollision); // lengan tidak boleh menghalangi gerak/tembakan
  // Senjata sederhana (kotak) yang terlihat tanpa perlu aset lengan/senjata
  Gun = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Gun"));
  Gun->SetupAttachment(Cam);
  Gun->SetRelativeScale3D(FVector(0.5f, 0.07f, 0.1f));
  Gun->SetRelativeLocation(FVector(45.f, 18.f, -16.f));
  Gun->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  Gun->SetOnlyOwnerSee(true);
  Gun->CastShadow = false;
  static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
  if (CubeFinder.Succeeded()) Gun->SetStaticMesh(CubeFinder.Object);
  GetMesh()->SetOwnerNoSee(true);
  GetCharacterMovement()->MaxWalkSpeed = 600.f;
}

void AFPSCharacter::BeginPlay() {
  Super::BeginPlay();
  Ammo = MagSize;
  Health = MaxHealth;
}

void AFPSCharacter::EndPlay(const EEndPlayReason::Type Reason) {
  if (UWorld* W = GetWorld()) W->GetTimerManager().ClearTimer(ReloadTimer);
  Super::EndPlay(Reason);
}

void AFPSCharacter::MoveInput(FVector2D V) {
  if (bDead) return;
  AddMovementInput(GetActorForwardVector(), V.Y);
  AddMovementInput(GetActorRightVector(), V.X);
}
void AFPSCharacter::LookInput(FVector2D V) {
  if (bDead) return;
  LookDelta = V;
  AddControllerYawInput(V.X);
  AddControllerPitchInput(-V.Y);
}
void AFPSCharacter::SetAiming(bool b){ bAim = b && !bDead; }
void AFPSCharacter::StartFire(){ bFiring = !bDead; }
void AFPSCharacter::StopFire(){ bFiring = false; }

void AFPSCharacter::Tick(float Dt) {
  Super::Tick(Dt);
  if (bDead) return;
  Dt = FMath::Min(Dt, 0.1f); // cegah lonjakan interpolasi saat frame drop
  AimAlpha = FMath::FInterpTo(AimAlpha, bAim?1.f:0.f, Dt, 12.f);
  Cam->SetFieldOfView(FMath::Lerp(90.f, 65.f, AimAlpha));
  WeaponSway = FMath::Vector2DInterpTo(WeaponSway, -LookDelta*2.f, Dt, 10.f);
  LookDelta = FMath::Vector2DInterpTo(LookDelta, FVector2D::ZeroVector, Dt, 15.f);
  FVector2D Back = FMath::Vector2DInterpTo(RecoilTarget, FVector2D::ZeroVector, Dt, 8.f);
  FVector2D Applied = RecoilTarget - Back;
  AddControllerPitchInput(-Applied.Y);
  AddControllerYawInput(Applied.X);
  RecoilTarget = Back;
  // Animasi senjata: ayun saat menoleh, hentakan saat menembak, geser ke tengah saat membidik
  GunKick = FMath::FInterpTo(GunKick, 0.f, Dt, 15.f);
  const FVector Rest(45.f, 18.f, -16.f), AimPos(32.f, 0.f, -12.f);
  const float SwayX = FMath::Clamp((float)WeaponSway.X, -6.f, 6.f), SwayY = FMath::Clamp((float)WeaponSway.Y, -6.f, 6.f);
  Gun->SetRelativeLocation(FMath::Lerp(Rest, AimPos, AimAlpha) + FVector(-GunKick, -SwayX * 0.5f, SwayY * 0.5f));
  if (bFiring && !bReloading && GetWorld()->GetTimeSeconds() >= NextFire) FireOnce();
}

void AFPSCharacter::FireOnce() {
  AController* C = GetController();
  if (!C || !GetWorld()) return; // belum/tidak lagi dikontrol: jangan crash
  if (Ammo <= 0) { Reload(); return; }
  NextFire = GetWorld()->GetTimeSeconds() + FireRate;
  --Ammo;
  GunKick = 7.f;
  RecoilTarget.Y += RecoilPitch * FMath::Lerp(1.f, 0.5f, AimAlpha);
  RecoilTarget.X += FMath::FRandRange(-0.15f, 0.15f);
  FVector Loc; FRotator Rot;
  C->GetPlayerViewPoint(Loc, Rot);
  const FVector Dir = Rot.Vector();
  FHitResult Hit; FCollisionQueryParams P(SCENE_QUERY_STAT(Fire), true, this);
  if (GetWorld()->LineTraceSingleByChannel(Hit, Loc, Loc + Dir*Range, ECC_Visibility, P)) {
    if (AActor* A = Hit.GetActor())
      UGameplayStatics::ApplyPointDamage(A, Damage, Dir, Hit, C, this, nullptr);
  }
}

void AFPSCharacter::Reload() {
  if (bDead || bReloading || Ammo >= MagSize || Reserve <= 0) return;
  bReloading = true;
  GetWorldTimerManager().SetTimer(ReloadTimer, this, &AFPSCharacter::FinishReload, ReloadTime);
}
void AFPSCharacter::FinishReload() {
  bReloading = false;
  if (bDead) return;
  const int32 Take = FMath::Min(MagSize - Ammo, Reserve);
  Ammo += Take; Reserve -= Take;
}

float AFPSCharacter::TakeDamage(float D, FDamageEvent const& E, AController* I, AActor* C) {
  if (bDead || D <= 0.f) return 0.f;
  const float Dmg = Super::TakeDamage(D, E, I, C);
  LastDamageTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
  Health = FMath::Max(0.f, Health - Dmg);
  if (Health <= 0.f) Die();
  return Dmg;
}

void AFPSCharacter::Die() {
  bDead = true; bFiring = false; bAim = false; bReloading = false;
  GetWorldTimerManager().ClearTimer(ReloadTimer);
  if (APlayerController* PC = Cast<APlayerController>(GetController())) DisableInput(PC);
  GetCharacterMovement()->DisableMovement();
  if (AFPSGameMode* GM = GetWorld()->GetAuthGameMode<AFPSGameMode>()) GM->OnPlayerDied();
}
