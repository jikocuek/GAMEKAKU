#include "FPSCanvasHUD.h"
#include "FPSCharacter.h"
#include "FPSEnemy.h"
#include "FPSGameMode.h"
#include "FPSPlayerController.h"
#include "FPSTouch.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/World.h"
#include "EngineUtils.h"

void AFPSCanvasHUD::DrawHUD() {
  Super::DrawHUD();
  if (!Canvas || !GetWorld()) return;
  AFPSCharacter* C = Cast<AFPSCharacter>(GetOwningPawn());
  AFPSPlayerController* PC = Cast<AFPSPlayerController>(GetOwningPlayerController());
  AFPSGameMode* GM = GetWorld()->GetAuthGameMode<AFPSGameMode>();
  if (!C) return;

  const FVector2D Vp(Canvas->SizeX, Canvas->SizeY);
  const float U = FPSTouch::Unit(Vp);
  UFont* Big = GEngine ? GEngine->GetLargeFont() : nullptr;
  UFont* Med = GEngine ? GEngine->GetMediumFont() : nullptr;
  const float Now = GetWorld()->GetTimeSeconds();

  auto Text = [&](const FString& S, float X, float Y, FLinearColor Col, UFont* F, float Sc, bool bCenter) {
    float W = 0.f, H = 0.f;
    if (bCenter) GetTextSize(S, W, H, F, Sc);
    DrawText(S, FLinearColor(0, 0, 0, 0.6f * Col.A), X - W * 0.5f + 1.5f, Y - H * 0.5f + 1.5f, F, Sc);
    DrawText(S, Col, X - W * 0.5f, Y - H * 0.5f, F, Sc);
  };
  auto Ring = [&](FVector2D Ctr, float R, FLinearColor Col, float Th) {
    const int32 N = 40;
    for (int32 i = 0; i < N; ++i) {
      const float A0 = 2.f * PI * i / N, A1 = 2.f * PI * (i + 1) / N;
      DrawLine(Ctr.X + R * FMath::Cos(A0), Ctr.Y + R * FMath::Sin(A0), Ctr.X + R * FMath::Cos(A1), Ctr.Y + R * FMath::Sin(A1), Col, Th);
    }
  };
  auto Disc = [&](FVector2D Ctr, float R, FLinearColor Col) {
    for (float dy = -R; dy <= R; dy += 2.f) {
      const float HW = FMath::Sqrt(FMath::Max(R * R - dy * dy, 0.f));
      DrawRect(Col, Ctr.X - HW, Ctr.Y + dy, HW * 2.f, 2.f);
    }
  };

  // Kilatan merah saat terkena damage
  const float SinceHit = Now - C->LastDamageTime;
  if (SinceHit < 0.4f) {
    const float A = 0.35f * (1.f - SinceHit / 0.4f);
    const float T = 28.f * U;
    DrawRect(FLinearColor(0.9f, 0.05f, 0.05f, A), 0, 0, Vp.X, T);
    DrawRect(FLinearColor(0.9f, 0.05f, 0.05f, A), 0, Vp.Y - T, Vp.X, T);
    DrawRect(FLinearColor(0.9f, 0.05f, 0.05f, A), 0, 0, T, Vp.Y);
    DrawRect(FLinearColor(0.9f, 0.05f, 0.05f, A), Vp.X - T, 0, T, Vp.Y);
  }

  // Crosshair
  {
    const FVector2D M(Vp.X * 0.5f, Vp.Y * 0.5f);
    const float Gap = FMath::Lerp(14.f, 5.f, C->AimAlpha) * U, Len = 12.f * U;
    const FLinearColor Col(1.f, 1.f, 1.f, 0.9f);
    DrawLine(M.X - Gap - Len, M.Y, M.X - Gap, M.Y, Col, 2.f * U);
    DrawLine(M.X + Gap, M.Y, M.X + Gap + Len, M.Y, Col, 2.f * U);
    DrawLine(M.X, M.Y - Gap - Len, M.X, M.Y - Gap, Col, 2.f * U);
    DrawLine(M.X, M.Y + Gap, M.X, M.Y + Gap + Len, Col, 2.f * U);
    DrawRect(FLinearColor(1, 0.2f, 0.2f, 0.9f), M.X - U, M.Y - U, 2.f * U, 2.f * U);
  }

  // Health (kiri atas)
  {
    const float X = 30.f * U, Y = 28.f * U, W = 360.f * U, H = 26.f * U;
    const float Pct = FMath::Clamp(C->Health / FMath::Max(C->MaxHealth, 1.f), 0.f, 1.f);
    DrawRect(FLinearColor(0, 0, 0, 0.5f), X - 4 * U, Y - 4 * U, W + 8 * U, H + 8 * U);
    DrawRect(FLinearColor(FMath::Lerp(0.9f, 0.2f, Pct), FMath::Lerp(0.1f, 0.85f, Pct), 0.15f, 0.95f), X, Y, W * Pct, H);
    Text(FString::Printf(TEXT("HP %d"), FMath::CeilToInt(C->Health)), X + 10 * U, Y + H * 0.5f, FLinearColor::White, Med, 0.9f * U, false);
  }

  // Amunisi (kanan atas, di bawah minimap)
  {
    const FString S = C->Reserve >= 0 ? FString::Printf(TEXT("%d / %d"), C->Ammo, C->Reserve) : TEXT("");
    Text(S, Vp.X - 120.f * U, 300.f * U, C->Ammo == 0 ? FLinearColor(1, 0.3f, 0.2f, 1) : FLinearColor::White, Big, 1.2f * U, true);
  }

  // Skor (tengah atas)
  if (GM) {
    Text(FString::Printf(TEXT("KILL %d     GELOMBANG %d"), GM->Kills, GM->Wave()), Vp.X * 0.5f, 40.f * U, FLinearColor(1, 0.85f, 0.3f, 1), Big, 1.0f * U, true);
  }

  // Minimap (kanan atas)
  if (GM) {
    const float S = 210.f * U, X0 = Vp.X - S - 24.f * U, Y0 = 24.f * U;
    const FVector2D Ctr(X0 + S * 0.5f, Y0 + S * 0.5f);
    const float Scale = S / (2.f * GM->ArenaHalfSize);
    DrawRect(FLinearColor(0, 0, 0, 0.45f), X0, Y0, S, S);
    DrawLine(X0, Y0, X0 + S, Y0, FLinearColor::White, 2.f);
    DrawLine(X0, Y0 + S, X0 + S, Y0 + S, FLinearColor::White, 2.f);
    DrawLine(X0, Y0, X0, Y0 + S, FLinearColor::White, 2.f);
    DrawLine(X0 + S, Y0, X0 + S, Y0 + S, FLinearColor::White, 2.f);
    auto ToMap = [&](const FVector& W) {
      return FVector2D(FMath::Clamp(Ctr.X + W.Y * Scale, X0 + 3.f, X0 + S - 3.f), FMath::Clamp(Ctr.Y - W.X * Scale, Y0 + 3.f, Y0 + S - 3.f));
    };
    for (TActorIterator<AFPSEnemy> It(GetWorld()); It; ++It) {
      if (It->IsDead()) continue;
      const FVector2D P = ToMap(It->GetActorLocation());
      DrawRect(FLinearColor(1, 0.15f, 0.15f, 1), P.X - 3.f * U, P.Y - 3.f * U, 6.f * U, 6.f * U);
    }
    const FVector2D PP = ToMap(C->GetActorLocation());
    const float Yaw = FMath::DegreesToRadians(C->GetActorRotation().Yaw);
    DrawLine(PP.X, PP.Y, PP.X + FMath::Sin(Yaw) * 16.f * U, PP.Y - FMath::Cos(Yaw) * 16.f * U, FLinearColor(0.3f, 1, 0.4f, 1), 2.f * U);
    DrawRect(FLinearColor(0.3f, 1, 0.4f, 1), PP.X - 4.f * U, PP.Y - 4.f * U, 8.f * U, 8.f * U);
  }

  // Kontrol sentuh
  if (PC && !C->IsDead()) {
    const FLinearColor Base(1, 1, 1, 0.22f), Ln(1, 1, 1, 0.55f);
    const FVector2D SC = PC->bStickActive ? PC->StickOrigin : FPSTouch::StickCenter(Vp);
    const float SR = FPSTouch::StickRadius(Vp);
    Disc(SC, SR, Base); Ring(SC, SR, Ln, 3.f * U);
    const FVector2D Knob = PC->bStickActive ? PC->StickPos : SC;
    Disc(Knob, SR * 0.42f, FLinearColor(1, 1, 1, 0.45f));
    static const TCHAR* Labels[4] = {TEXT("TEMBAK"), TEXT("BIDIK"), TEXT("ISI"), TEXT("LOMPAT")};
    const FLinearColor Cols[4] = {FLinearColor(0.9f, 0.2f, 0.2f), FLinearColor(0.2f, 0.5f, 1.f), FLinearColor(0.95f, 0.7f, 0.1f), FLinearColor(0.2f, 0.8f, 0.4f)};
    for (int32 B = 0; B < FPSTouch::Count; ++B) {
      const FVector2D P = FPSTouch::BtnCenter(B, Vp);
      const float R = FPSTouch::BtnRadius(B, Vp);
      FLinearColor F = Cols[B]; F.A = (PC->bBtnDown[B] || (B == FPSTouch::Aim && C->IsAiming())) ? 0.75f : 0.35f;
      Disc(P, R, F); Ring(P, R, FLinearColor(1, 1, 1, 0.7f), 3.f * U);
      Text(Labels[B], P.X, P.Y, FLinearColor::White, Med, (B == FPSTouch::Fire ? 1.1f : 0.8f) * U, true);
    }
  }

  // Layar kalah
  if (C->IsDead()) {
    DrawRect(FLinearColor(0, 0, 0, 0.55f), 0, 0, Vp.X, Vp.Y);
    Text(TEXT("KAMU KALAH"), Vp.X * 0.5f, Vp.Y * 0.42f, FLinearColor(1, 0.25f, 0.2f, 1), Big, 2.2f * U, true);
    if (GM) Text(FString::Printf(TEXT("Total kill: %d   -   mengulang..."), GM->Kills), Vp.X * 0.5f, Vp.Y * 0.55f, FLinearColor::White, Med, 1.2f * U, true);
  }
}
