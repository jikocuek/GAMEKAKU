#pragma once
#include "CoreMinimal.h"
// Tata letak kontrol sentuh, dipakai bersama oleh HUD (menggambar) dan PlayerController (hit-test)
namespace FPSTouch {
  enum EBtn { Fire = 0, Aim = 1, Reload = 2, Jump = 3, Count = 4 };
  inline float Unit(const FVector2D& Vp) { return (float)Vp.Y * 0.001f; }
  inline FVector2D StickCenter(const FVector2D& Vp) { const float U = Unit(Vp); return FVector2D(230.f * U, Vp.Y - 260.f * U); }
  inline float StickRadius(const FVector2D& Vp) { return 140.f * Unit(Vp); }
  inline FVector2D BtnCenter(int32 B, const FVector2D& Vp) {
    const float U = Unit(Vp);
    switch (B) {
      case Fire:   return FVector2D(Vp.X - 190.f * U, Vp.Y - 230.f * U);
      case Aim:    return FVector2D(Vp.X - 420.f * U, Vp.Y - 150.f * U);
      case Reload: return FVector2D(Vp.X - 420.f * U, Vp.Y - 330.f * U);
      default:     return FVector2D(Vp.X - 150.f * U, Vp.Y - 450.f * U);
    }
  }
  inline float BtnRadius(int32 B, const FVector2D& Vp) { return (B == Fire ? 110.f : 70.f) * Unit(Vp); }
  inline int32 HitButton(const FVector2D& P, const FVector2D& Vp) {
    for (int32 i = 0; i < Count; ++i) {
      const float R = BtnRadius(i, Vp) * 1.2f;
      if (FVector2D::DistSquared(P, BtnCenter(i, Vp)) <= R * R) return i;
    }
    return INDEX_NONE;
  }
}
