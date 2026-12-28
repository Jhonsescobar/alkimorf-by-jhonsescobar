# Alkimorf by Jhonsescobar

Skill Claude untuk membuat video vertikal 3D (1080x1920 dan 4:5, 30 fps): satu pelari berlari tanpa potongan, sementara dunianya berubah materi. Animasi dibuat dengan kode, tanpa model gambar atau video AI.

![Enam gaya](contoh/enam-gaya.jpg)

![Alur dari suara](contoh/alur-suara.jpg)

## Fitur
- Enam gaya: Neon Hujan, Titik Lidar, Tenun, Krom Cair, Gravir, Riso Krono
- Pergantian gaya berupa gelombang 3D yang menyebar dari tubuh pelari
- Video mengikuti rekaman suara: jeda dirapatkan, subtitle menyorot kata, kamera per kalimat
- Layar penutup enam pilihan bernomor
- Musik dan efek suara disintesis dari kode
- Mesin ray marcher C++ sendiri, tanpa GPU, Blender, atau browser

## Kebutuhan
- `g++` dengan OpenMP
- [FFmpeg](https://ffmpeg.org)
- Python 3: `pip install numpy scipy opencv-python-headless pillow`

Sudah diuji di Linux. Di Windows gunakan WSL; Windows asli belum diuji.

## Pasang di Claude Code
Linux, macOS, atau WSL, dari folder repo ini:
```bash
mkdir -p ~/.claude/skills && cp -r skills/alkimorf ~/.claude/skills/
```
Mulai sesi baru, lalu minta misalnya: "pakai alkimorf, ini VO dan naskahnya".

## Coba tanpa Claude
```bash
cp -r skills/alkimorf proyek-ku
cd proyek-ku/scripts
python3 rakit.py --jadwal jadwal_contoh.txt --keluar uji --still 1.5,6,10   # lembar contoh
python3 musik.py jadwal_contoh.txt musik.wav
python3 rakit.py --jadwal jadwal_contoh.txt --musik musik.wav --keluar hasil
```
Alur dengan rekaman suara: [references/alur-vo.md](skills/alkimorf/references/alur-vo.md).

## Catatan
- Waktu render di 2 inti CPU: video 50 detik kira-kira 50 menit.
- Waktu subtitle diperkirakan dari jeda dan suku kata, jadi dengarkan ulang hasilnya.
- Gaya bergantian cepat di bagian penutup; beri peringatan bila penontonmu peka cahaya.
- Huruf: Dela Gothic One dan DM Mono (SIL OFL, lihat `skills/alkimorf/assets/OFL-*.txt`).
- Kode belum diberi lisensi.
