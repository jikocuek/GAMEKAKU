#include "FPSGameMode.h"
#include "FPSCharacter.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
AFPSGameMode::AFPSGameMode() { DefaultPawnClass = AFPSCharacter::StaticClass(); }
// Pemain mati -> level diulang otomatis supaya game tidak macet dengan input mati
void AFPSGameMode::OnPlayerDied() {
  GetWorldTimerManager().SetTimer(RestartTimer, this, &AFPSGameMode::RestartLevelNow, RestartDelay, false);
}
void AFPSGameMode::RestartLevelNow() {
  UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}
