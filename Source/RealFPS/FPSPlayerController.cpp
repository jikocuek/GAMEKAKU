#include "FPSPlayerController.h"
#include "FPSCharacter.h"
#include "FPSTouch.h"
#include "Components/InputComponent.h"

AFPSPlayerController::AFPSPlayerController() {}

void AFPSPlayerController::BeginPlay() {
  Super::BeginPlay();
  ActivateTouchInterface(nullptr); // sembunyikan joystick bawaan engine, kita pakai milik sendiri
  bShowMouseCursor = false;
  SetInputMode(FInputModeGameOnly());
}

void AFPSPlayerController::SetupInputComponent() {
  Super::SetupInputComponent();
  if (!InputComponent) return;
  InputComponent->BindTouch(IE_Pressed, this, &AFPSPlayerController::OnTouchPressed);
  InputComponent->BindTouch(IE_Repeat, this, &AFPSPlayerController::OnTouchMoved);
  InputComponent->BindTouch(IE_Released, this, &AFPSPlayerController::OnTouchReleased);
}

FVector2D AFPSPlayerController::Viewport() const {
  int32 X = 0, Y = 0; GetViewportSize(X, Y);
  return FVector2D(FMath::Max(X, 1), FMath::Max(Y, 1));
}

void AFPSPlayerController::ApplyButton(int32 B, bool bDown) {
  AFPSCharacter* C = Cast<AFPSCharacter>(GetPawn());
  if (!C) return;
  switch (B) {
    case FPSTouch::Fire:   if (bDown) C->StartFire(); else C->StopFire(); break;
    case FPSTouch::Aim:    if (bDown) C->SetAiming(!C->IsAiming()); break;
    case FPSTouch::Reload: if (bDown) C->Reload(); break;
    case FPSTouch::Jump:   if (bDown) C->Jump(); else C->StopJumping(); break;
    default: break;
  }
}

void AFPSPlayerController::OnTouchPressed(ETouchIndex::Type F, FVector L) {
  const int32 Id = (int32)F;
  const FVector2D P(L.X, L.Y), Vp = Viewport();
  const int32 B = FPSTouch::HitButton(P, Vp);
  if (B != INDEX_NONE) {
    if (BtnFinger[B] < 0) { BtnFinger[B] = Id; bBtnDown[B] = true; ApplyButton(B, true); }
    return;
  }
  if (P.X < Vp.X * 0.45f) {
    if (MoveFinger < 0) { MoveFinger = Id; bStickActive = true; StickOrigin = P; StickPos = P; }
  } else if (LookFinger < 0) {
    LookFinger = Id; LastLook = P;
  }
}

void AFPSPlayerController::OnTouchMoved(ETouchIndex::Type F, FVector L) {
  const int32 Id = (int32)F;
  const FVector2D P(L.X, L.Y);
  if (Id == MoveFinger) {
    FVector2D D = P - StickOrigin;
    const float R = FPSTouch::StickRadius(Viewport());
    if (D.Size() > R) D = D.GetSafeNormal() * R;
    StickPos = StickOrigin + D;
  } else if (Id == LookFinger) {
    PendingLook += P - LastLook;
    LastLook = P;
  }
}

void AFPSPlayerController::OnTouchReleased(ETouchIndex::Type F, FVector L) {
  const int32 Id = (int32)F;
  if (Id == MoveFinger) { MoveFinger = -1; bStickActive = false; }
  if (Id == LookFinger) { LookFinger = -1; }
  for (int32 B = 0; B < FPSTouch::Count; ++B) {
    if (BtnFinger[B] == Id) { BtnFinger[B] = -1; bBtnDown[B] = false; ApplyButton(B, false); }
  }
}

void AFPSPlayerController::PlayerTick(float Dt) {
  Super::PlayerTick(Dt);
  AFPSCharacter* C = Cast<AFPSCharacter>(GetPawn());
  if (!C || C->IsDead()) { PendingLook = FVector2D::ZeroVector; return; }
  FVector2D Move = FVector2D::ZeroVector;
  if (MoveFinger >= 0) {
    FVector2D D = (StickPos - StickOrigin) / FPSTouch::StickRadius(Viewport());
    if (D.Size() > 0.12f) Move = FVector2D(D.X, -D.Y);
  }
  C->MoveInput(Move);
  const float Sens = LookSensitivity * (C->IsAiming() ? 0.6f : 1.f);
  C->LookInput(PendingLook * Sens);
  PendingLook = FVector2D::ZeroVector;
}
