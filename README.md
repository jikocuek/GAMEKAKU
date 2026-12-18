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

## Update v2
- Recoil dirapikan (kick diterapkan lewat interpolasi, tanpa kode mati).
- Ditambah `AFPSEnemy` (kejar pemain, serang jarak dekat, mati setelah health habis), `AFPSGameMode`, dan damage/health pemain.
- Cara tes: taruh `AFPSEnemy` + NavMesh di map, set GameMode ke `AFPSGameMode`.

## Build di GitHub
Runner gratis GitHub (`ubuntu/windows-latest`) tidak cukup untuk UE (disk ~14 GB, engine tidak tersedia). Pakai self-hosted runner Windows dengan UE 5.5 + Android SDK/NDK terpasang:
Repo > Settings > Actions > Runners > New self-hosted runner, tambahkan label `unreal`. Lalu Actions > "Android Build" > Run workflow. APK ada di Artifacts.

## Update v3 (stabilitas)
Perbaikan bug:
- Tembakan hitscan sebelumnya tembus musuh (capsule mengabaikan channel Visibility); sekarang musuh memblokir Visibility.
- Crash potensial: `GetController()` null saat menembak, `DisableInput(nullptr)` saat mati.
- Pemain/musuh yang mati kini ditangani sekali (tidak diproses ulang), reload dibatalkan saat mati dan saat actor dihancurkan.
- Musuh yang di-spawn lewat kode kini mendapat AI controller (sebelumnya diam di tempat).
- Mayat musuh tidak lagi menghalangi (collision dimatikan); musuh berhenti menyerang pemain yang sudah mati.
- Pemain mati -> level otomatis diulang setelah 3 detik (tidak macet dengan input mati).
- Lengan FPS tidak lagi punya collision; `dt` dibatasi agar tidak melonjak saat frame drop.
- HUD hanya update saat nilai berubah; ukuran magazen, health maks, dan waktu reload bisa diatur.
- Config: konflik MSAA diperbaiki, ProjectID dibuat unik, plugin EnhancedInput eksplisit, CVar yang tidak valid dibuang.
- Workflow: path Windows diperbaiki (sebelumnya `\\` ganda), cek prasyarat (UE dan map), log diunggah saat gagal.

Syarat agar build tidak gagal/crash saat dibuka: map `/Game/Maps/MainMap` HARUS ada dan di-commit (`Content/Maps/MainMap.umap`).

## Build APK: pilih salah satu
- **Lokal (paling mudah):** buka proyek di UE 5.5, Platforms > Android > Package Project.
- **GitHub Actions:** push ke `main` hanya menjalankan job `check` (cepat, runner gratis). Untuk build APK, daftarkan PC Windows (UE 5.5 + Android SDK/NDK) sebagai self-hosted runner berlabel `unreal`, lalu Actions > "Android Build (UE)" > Run workflow. Tanpa runner itu job `build` akan antre terus.
