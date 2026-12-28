---
name: alkimorf
description: Animasi 3D ganti-materi: satu pelari tanpa potongan, dunianya berubah jadi neon hujan, titik lidar, tenun, krom cair, gravir, riso; bisa mengikuti rekaman suara. Pakai saat user minta Alkimorf, Transmutasi, cyberpunk, atau animasi eksperimental.
---

# Alkimorf

**by : Jhonsescobar**

Satu gerakan, banyak materi. Subjek dan kamera tidak pernah dipotong. Yang berganti adalah bahan dunianya, dibawa gelombang 3D yang merambat dari tubuh subjek.

Mesinnya ray marcher C++ mandiri, tanpa GPU, Blender, atau browser. Di 2 inti CPU, 1080x1920 sekitar 2-3 detik per frame (video 50 detik kira-kira 50 menit).

## Aturan inti

1. Siluet subjek harus terbaca di setiap gaya.
2. Tiap gaya mengubah cara cahaya dan permukaan bekerja, bukan sekadar ganti warna.
3. Pergantian lewat gelombang di ruang 3D, bukan cut atau fade layar.
4. Musik 180 bpm (3 langkah per detik); pergantian gaya jatuh di ketukan.
5. Jangan membuat lebih dari 3 pergantian per detik (penonton peka cahaya).

## Gaya

| No | Gaya | Pakai untuk |
|---|---|---|
| 0 | Neon Hujan | teknologi, gim, malam |
| 1 | Titik Lidar | AI, data, keamanan siber |
| 2 | Tenun | budaya, kriya, sejarah lokal |
| 3 | Krom Cair | produk, fesyen, musik |
| 4 | Gravir | sejarah, biografi, keuangan |
| 5 | Riso Krono | olahraga, poster, acara |

Rincian: `references/gaya.md`. Menambah gaya: `references/tambah-gaya.md`.

## Pilih alur

- **Ada rekaman suara atau naskah VO:** ikuti `references/alur-vo.md`.
- **Tanpa suara (loop musik):** salin `scripts/jadwal_contoh.txt`, ubah, lalu
  `python3 musik.py jadwal.txt musik.wav` dan
  `python3 rakit.py --jadwal jadwal.txt --musik musik.wav --keluar hasil`.
  `DUR` 26 detik atau kelipatannya supaya loop mulus. Uji dulu dengan `--still 1.5,6,10`.

Salin `scripts` dan `assets` ke folder kerja (tetap bersebelahan). Jangan mengubah skill aslinya.

Kebutuhan: `g++` dengan OpenMP, `ffmpeg`, Python dengan numpy, scipy, opencv-python-headless, pillow.

## Batasan

- Hanya bentuk 3D yang ditulis sebagai kode (SDF). Tidak membaca foto, video, atau model.
- Subjek bawaan hanya pelari. Subjek lain: ganti `subjek_pelari.h` dengan antarmuka yang sama.
- Teks papan nama ada di `atlas.py`. Jangan pakai merek asli.
