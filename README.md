# RealFPS Mobile (Unreal Engine 5.5)

Starter project FPS mobile: karakter FPS (C++), tembak hitscan, recoil halus, sway senjata, ADS dengan FOV interpolasi, reload, HUD UMG (ammo + health), dan config mobile (Vulkan, ASTC, arm64).

## Langkah
1. Pasang UE 5.5 + Android Studio/NDK (Project Settings > Platforms > Android > Configure).
2. Klik kanan `RealFPS.uproject` > Generate Visual Studio project files, build, buka editor.
3. Buat map `/Game/Maps/MainMap`, Blueprint dari `AFPSCharacter` (pasang skeletal mesh lengan + AnimBP), GameMode yang memakai karakter itu.
4. Buat Widget Blueprint turunan `UFPSHUDWidget` dengan TextBlock `AmmoText` dan ProgressBar `HealthBar`.
5. Bind Enhanced Input ke MoveInput/LookInput/StartFire/StopFire/SetAiming/Reload; tambah kontrol sentuh via UMG (maks 5-6 tombol).
6. Untuk realisme: aset PBR, lightmap di-bake, lengan + animasi dari Lyra/Fab pack, Inertialization di AnimBP.
7. Push ke GitHub (aktifkan Git LFS: `git lfs install`). Workflow butuh self-hosted runner Windows berlabel `unreal` dengan UE terpasang.

## Catatan
- Uji di perangkat nyata (Development build) dan profil dengan Unreal Insights.
- Aset (mesh, animasi, map) tidak disertakan; ambil dari Fab/Lyra sesuai lisensi.
