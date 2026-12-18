#include "FPSHUD.h"
#include "FPSCharacter.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
void UFPSHUDWidget::NativeTick(const FGeometry& G, float Dt) {
  Super::NativeTick(G, Dt);
  if (auto* C = Cast<AFPSCharacter>(GetOwningPlayerPawn())) {
    if (AmmoText) AmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), C->Ammo, C->Reserve)));
    if (HealthBar) HealthBar->SetPercent(FMath::Clamp(C->Health/100.f, 0.f, 1.f));
  }
}
