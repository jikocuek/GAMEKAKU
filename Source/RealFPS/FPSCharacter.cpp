#include "FPSCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

AFPSCharacter::AFPSCharacter() {
  PrimaryActorTick.bCanEverTick = true;
  GetCapsuleComponent()->InitCapsuleSize(40.f, 96.f);
  Cam = CreateDefaultSubobject<UCameraComponent>("Cam");
  Cam->SetupAttachment(GetCapsuleComponent());
  Cam->SetRelativeLocation(FVector(0,0,64));
  Cam->bUsePawnControlRotation = true;
  Arms = CreateDefaultSubobject<USkeletalMeshComponent>("Arms");
  Arms->SetupAttachment(Cam);
  Arms->SetOnlyOwnerSee(true);
  Arms->bCastDynamicShadow = false;
  GetMesh()->SetOwnerNoSee(true);
  GetCharacterMovement()->MaxWalkSpeed = 600.f;
}

void AFPSCharacter::MoveInput(FVector2D V) {
  AddMovementInput(GetActorForwardVector(), V.Y);
  AddMovementInput(GetActorRightVector(), V.X);
}
void AFPSCharacter::LookInput(FVector2D V) {
  LookDelta = V;
  AddControllerYawInput(V.X);
  AddControllerPitchInput(-V.Y);
}
void AFPSCharacter::SetAiming(bool b){ bAim=b; }
void AFPSCharacter::StartFire(){ bFiring=true; }
void AFPSCharacter::StopFire(){ bFiring=false; }

void AFPSCharacter::Tick(float Dt) {
  Super::Tick(Dt);
  AimAlpha = FMath::FInterpTo(AimAlpha, bAim?1.f:0.f, Dt, 12.f);
  Cam->SetFieldOfView(FMath::Lerp(90.f, 65.f, AimAlpha));
  WeaponSway = FMath::Vector2DInterpTo(WeaponSway, -LookDelta*2.f, Dt, 10.f);
  LookDelta = FMath::Vector2DInterpTo(LookDelta, FVector2D::ZeroVector, Dt, 15.f);
  RecoilCur = FMath::Vector2DInterpTo(RecoilCur, RecoilTarget, Dt, 30.f);
  FVector2D Back = FMath::Vector2DInterpTo(RecoilTarget, FVector2D::ZeroVector, Dt, 8.f);
  FVector2D Step = RecoilCur - (RecoilCur - (RecoilTarget - Back));
  AddControllerPitchInput(-(RecoilTarget.Y - Back.Y) * 0.f);
  RecoilTarget = Back;
  if (bFiring && !bReloading && GetWorld()->TimeSeconds >= NextFire) FireOnce();
}

void AFPSCharacter::FireOnce() {
  if (Ammo <= 0) { Reload(); return; }
  NextFire = GetWorld()->TimeSeconds + FireRate;
  --Ammo;
  AddControllerPitchInput(-RecoilPitch * FMath::Lerp(1.f, 0.5f, AimAlpha));
  AddControllerYawInput(FMath::FRandRange(-0.15f, 0.15f));
  RecoilTarget.Y += RecoilPitch;
  FVector Loc; FRotator Rot;
  GetController()->GetPlayerViewPoint(Loc, Rot);
  FHitResult Hit; FCollisionQueryParams P(SCENE_QUERY_STAT(Fire), true, this);
  if (GetWorld()->LineTraceSingleByChannel(Hit, Loc, Loc + Rot.Vector()*Range, ECC_Visibility, P) && Hit.GetActor())
    UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Damage, Rot.Vector(), Hit, GetController(), this, nullptr);
}
void AFPSCharacter::Reload() {
  if (bReloading || Ammo >= 30 || Reserve <= 0) return;
  bReloading = true;
  GetWorldTimerManager().SetTimer(ReloadTimer, this, &AFPSCharacter::FinishReload, 2.0f);
}
void AFPSCharacter::FinishReload() {
  int32 Need = 30 - Ammo, Take = FMath::Min(Need, Reserve);
  Ammo += Take; Reserve -= Take; bReloading = false;
}
