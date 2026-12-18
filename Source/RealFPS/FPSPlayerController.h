#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FPSPlayerController.generated.h"

// Kontrol sentuh lewat C++ (joystick kiri, geser kanan untuk melihat, 4 tombol), tanpa aset Blueprint
UCLASS()
class AFPSPlayerController : public APlayerController {
  GENERATED_BODY()
public:
  AFPSPlayerController();
  virtual void BeginPlay() override;
  virtual void SetupInputComponent() override;
  virtual void PlayerTick(float Dt) override;
  // dibaca HUD
  bool bStickActive = false;
  FVector2D StickOrigin = FVector2D::ZeroVector;
  FVector2D StickPos = FVector2D::ZeroVector;
  bool bBtnDown[4] = {false, false, false, false};
  UPROPERTY(EditAnywhere) float LookSensitivity = 0.12f;
private:
  int32 MoveFinger = -1, LookFinger = -1;
  int32 BtnFinger[4] = {-1, -1, -1, -1};
  FVector2D LastLook = FVector2D::ZeroVector, PendingLook = FVector2D::ZeroVector;
  FVector2D Viewport() const;
  void ApplyButton(int32 B, bool bDown);
  void OnTouchPressed(ETouchIndex::Type F, FVector L);
  void OnTouchMoved(ETouchIndex::Type F, FVector L);
  void OnTouchReleased(ETouchIndex::Type F, FVector L);
};
