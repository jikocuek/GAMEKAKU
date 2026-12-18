#include "FPSHUD.h"
#include "FPSCharacter.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
void UFPSHUDWidget::NativeTick(const FGeometry& G, float Dt) {
  Super::NativeTick(G, Dt);
  AFPSCharacter* C = Cast<AFPSCharacter>(GetOwningPlayerPawn());
  if (!C) return;
  // Update hanya saat nilai berubah (hindari alokasi string tiap frame)
  if (AmmoText && (C->Ammo != LastAmmo || C->Reserve != LastReserve)) {
    LastAmmo = C->Ammo; LastReserve = C->Reserve;
    AmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), C->Ammo, C->Reserve)));
  }
  if (HealthBar) {
    const float Pct = FMath::Clamp(C->Health / FMath::Max(C->MaxHealth, 1.f), 0.f, 1.f);
    if (!FMath::IsNearlyEqual(Pct, LastHealthPct)) { LastHealthPct = Pct; HealthBar->SetPercent(Pct); }
  }
}
