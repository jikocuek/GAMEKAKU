#include "FPSEnemy.h"
#include "FPSCharacter.h"
#include "FPSGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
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

  // Wujud musuh dari bentuk dasar engine (tanpa aset eksternal): badan silinder + kepala bola
  static ConstructorHelpers::FObjectFinder<UStaticMesh> Cyl(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
  static ConstructorHelpers::FObjectFinder<UStaticMesh> Sph(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
  Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
  Body->SetupAttachment(GetCapsuleComponent());
  Body->SetRelativeLocation(FVector(0.f, 0.f, -2.f));
  Body->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.7f));
  Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  if (Cyl.Succeeded()) Body->SetStaticMesh(Cyl.Object);
  Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
  Head->SetupAttachment(GetCapsuleComponent());
  Head->SetRelativeLocation(FVector(0.f, 0.f, 98.f));
  Head->SetRelativeScale3D(FVector(0.42f));
  Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  if (Sph.Succeeded()) Head->SetStaticMesh(Sph.Object);
}
void AFPSEnemy::BeginPlay() {
  Super::BeginPlay();
  if (Body && Body->GetStaticMesh())
    if (UMaterialInstanceDynamic* M = Body->CreateAndSetMaterialInstanceDynamic(0)) M->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.75f, 0.08f, 0.08f));
  if (Head && Head->GetStaticMesh())
    if (UMaterialInstanceDynamic* M = Head->CreateAndSetMaterialInstanceDynamic(0)) M->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.9f, 0.75f, 0.6f));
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
  if (AFPSGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFPSGameMode>() : nullptr) GM->AddKill();
  SetLifeSpan(3.f);
}
