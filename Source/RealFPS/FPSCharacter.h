#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Engine/TimerHandle.h"
#include "FPSCharacter.generated.h"
class UCameraComponent; class USkeletalMeshComponent; class UStaticMeshComponent;

UCLASS(Blueprintable)
class AFPSCharacter : public ACharacter {
  GENERATED_BODY()
public:
  AFPSCharacter();
  virtual void BeginPlay() override;
  virtual void EndPlay(const EEndPlayReason::Type Reason) override;
  virtual void Tick(float Dt) override;
  virtual float TakeDamage(float D, struct FDamageEvent const& E, AController* I, AActor* C) override;
  UFUNCTION(BlueprintCallable) void MoveInput(FVector2D V);
  UFUNCTION(BlueprintCallable) void LookInput(FVector2D V);
  UFUNCTION(BlueprintCallable) void StartFire();
  UFUNCTION(BlueprintCallable) void StopFire();
  UFUNCTION(BlueprintCallable) void SetAiming(bool b);
  UFUNCTION(BlueprintCallable) void Reload();
  UFUNCTION(BlueprintPure) bool IsDead() const { return bDead; }
  UFUNCTION(BlueprintPure) bool IsAiming() const { return bAim; }
  UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Cam;
  UPROPERTY(VisibleAnywhere) TObjectPtr<USkeletalMeshComponent> Arms;
  UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Gun;
  UPROPERTY(BlueprintReadOnly) float LastDamageTime = -100.f;
  UPROPERTY(BlueprintReadOnly) int32 Ammo = 30;
  UPROPERTY(BlueprintReadOnly) int32 Reserve = 120;
  UPROPERTY(BlueprintReadOnly) float Health = 100.f;
  UPROPERTY(EditAnywhere) int32 MagSize = 30;
  UPROPERTY(EditAnywhere) float MaxHealth = 100.f;
  UPROPERTY(EditAnywhere) float ReloadTime = 2.f;
  UPROPERTY(BlueprintReadOnly) FVector2D WeaponSway;
  UPROPERTY(BlueprintReadOnly) float AimAlpha = 0.f;
  UPROPERTY(EditAnywhere) float FireRate = 0.1f;
  UPROPERTY(EditAnywhere) float Damage = 20.f;
  UPROPERTY(EditAnywhere) float Range = 10000.f;
  UPROPERTY(EditAnywhere) float RecoilPitch = 0.6f;
private:
  bool bAim=false, bFiring=false, bReloading=false, bDead=false;
  float NextFire=0.f; float GunKick=0.f; FVector2D LookDelta; FVector2D RecoilTarget;
  void FireOnce(); void FinishReload(); void Die();
  FTimerHandle ReloadTimer;
};
