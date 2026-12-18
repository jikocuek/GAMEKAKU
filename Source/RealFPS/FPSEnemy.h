#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPSEnemy.generated.h"
class UStaticMeshComponent;
UCLASS(Blueprintable)
class AFPSEnemy : public ACharacter {
  GENERATED_BODY()
public:
  AFPSEnemy();
  virtual void BeginPlay() override;
  virtual void Tick(float Dt) override;
  UFUNCTION(BlueprintPure) bool IsDead() const { return bDead; }
  UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Body;
  UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Head;
  virtual float TakeDamage(float D, struct FDamageEvent const& E, AController* I, AActor* C) override;
  UPROPERTY(EditAnywhere) float Health = 100.f;
  UPROPERTY(EditAnywhere) float AttackDamage = 10.f;
  UPROPERTY(EditAnywhere) float AttackRange = 150.f;
  UPROPERTY(EditAnywhere) float AttackCooldown = 1.0f;
private:
  bool bDead = false;
  float NextAttack = 0.f;
  void Die();
};
