#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPSCharacter.generated.h"
class UCameraComponent; class USkeletalMeshComponent;

UCLASS()
class AFPSCharacter : public ACharacter {
  GENERATED_BODY()
public:
  AFPSCharacter();
  virtual void Tick(float Dt) override;
  UFUNCTION(BlueprintCallable) void MoveInput(FVector2D V);
  UFUNCTION(BlueprintCallable) void LookInput(FVector2D V);
  UFUNCTION(BlueprintCallable) void StartFire();
  UFUNCTION(BlueprintCallable) void StopFire();
  UFUNCTION(BlueprintCallable) void SetAiming(bool b);
  UFUNCTION(BlueprintCallable) void Reload();
  UPROPERTY(VisibleAnywhere) UCameraComponent* Cam;
  UPROPERTY(VisibleAnywhere) USkeletalMeshComponent* Arms;
  UPROPERTY(BlueprintReadOnly) int32 Ammo = 30;
  UPROPERTY(BlueprintReadOnly) int32 Reserve = 120;
  UPROPERTY(BlueprintReadOnly) float Health = 100.f;
  UPROPERTY(BlueprintReadOnly) FVector2D WeaponSway;
  UPROPERTY(BlueprintReadOnly) float AimAlpha = 0.f;
  UPROPERTY(EditAnywhere) float FireRate = 0.1f;
  UPROPERTY(EditAnywhere) float Damage = 20.f;
  UPROPERTY(EditAnywhere) float Range = 10000.f;
  UPROPERTY(EditAnywhere) float RecoilPitch = 0.6f;
private:
  bool bAim=false, bFiring=false, bReloading=false;
  float NextFire=0.f; FVector2D LookDelta; FVector2D RecoilTarget, RecoilCur;
  void FireOnce(); void FinishReload();
  FTimerHandle ReloadTimer;
};
