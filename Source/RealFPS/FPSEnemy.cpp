#include "FPSEnemy.h"
#include "FPSCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
AFPSEnemy::AFPSEnemy() {
  PrimaryActorTick.bCanEverTick = true;
  // Tanpa controller, CharacterMovement tidak jalan: pastikan musuh yang di-spawn juga dapat AI controller
  AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
  GetCharacterMovement()->MaxWalkSpeed = 350.f;
  bUseControllerRotationYaw = false;
  GetCharacterMovement()->bOrientRotationToMovement = true;
  // Capsule bawaan mengabaikan channel Visibility, jadi tembakan hitscan tembus. Buat jadi Block.
  GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
  GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}
void AFPSEnemy::Tick(float Dt) {
  Super::Tick(Dt);
  if (bDead) return;
  AFPSCharacter* P = Cast<AFPSCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
  if (!P || P->IsDead()) return;
  FVector To = P->GetActorLocation() - GetActorLocation(); To.Z = 0;
  const float Dist = To.Size();
  if (Dist > AttackRange) { AddMovementInput(To.GetSafeNormal()); }
  else if (GetWorld()->GetTimeSeconds() >= NextAttack) {
    NextAttack = GetWorld()->GetTimeSeconds() + AttackCooldown;
    UGameplayStatics::ApplyDamage(P, AttackDamage, GetController(), this, nullptr);
  }
}
float AFPSEnemy::TakeDamage(float D, FDamageEvent const& E, AController* I, AActor* C) {
  if (bDead || D <= 0.f) return 0.f;
  const float Dmg = Super::TakeDamage(D, E, I, C);
  Health -= Dmg;
  if (Health <= 0.f) Die();
  return Dmg;
}
void AFPSEnemy::Die() {
  bDead = true;
  GetCharacterMovement()->StopMovementImmediately();
  GetCharacterMovement()->DisableMovement();
  GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); // mayat tidak menghalangi
  DetachFromControllerPendingDestroy();
  SetLifeSpan(3.f);
}
