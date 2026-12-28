# Alur dari rekaman suara

1. **Naskah dulu.** Tulis seperti `contoh/naskah.txt`, lalu minta persetujuan sebelum render.
   - `JUDUL: BARIS 1 | BARIS 2` (maksimal dua baris pendek)
   - `AJAKAN: ...` teks kecil di layar pilihan (boleh kosong)
   - `[gaya 0]` sampai `[gaya 5]` mengawali tiap bagian
   - `[penutup]` (opsional): frasa kedua memulai potongan cepat enam gaya, frasa terakhir membuka layar enam pilihan
2. **Rekaman harus membaca naskah itu persis.** Waktu kata diperkirakan dari jeda dan jumlah suku kata, bukan pengenalan suara. Jadi wajib didengar ulang oleh manusia.
3. Jalankan dari folder `scripts` (folder kerja bebas):

```bash
python3 suara.py naskah.txt rekaman.wav kerja     # jeda dirapatkan, jadwal dan kamera dibuat
python3 musik.py kerja/jadwal.txt kerja/musik.wav
python3 campur.py kerja                           # musik mengecil saat ada suara
python3 rakit_suara.py kerja --still 2,11,23,29   # uji dulu, lihat kerja/uji_916.jpg
python3 rakit_suara.py kerja                      # hasil_9x16.mp4 dan hasil_4x5.mp4
```

4. **Perbaiki kamera** di `kerja/jadwal.txt` bila kepala terpotong atau tertutup label:
   `KAM detik azimut jarak tinggi target_tinggi fov`. Jarak diperbesar = subjek mengecil.
5. **Periksa** kedua format: subtitle, label, loop akhir ke awal, dan volume sekitar -14 LUFS.

Render lama: jalankan di latar belakang dan tunggu sampai muncul `SELESAI`.
