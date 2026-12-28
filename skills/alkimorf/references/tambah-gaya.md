# Menambah gaya ke-7

1. **Cari hukum materinya.** Tulis satu kalimat: "gelap-terang di materi ini berasal dari ...". Contoh: tebal garis (gravir), jarak titik (lidar). Tanpa kalimat itu, jangan mulai.
2. **Tulis fungsi dasar** di `gaya.h`:

```cpp
static v3 gayaBaru(const Hit&h,v3 o,v3 d,const Ctx&C){
    if(h.id==ID_LANGIT) return hex(0x101010);
    float l=cl(dot(h.n,norm(V(.6f,.65f,.55f)))*.6f+.4f)*h.ao;   // terang 0..1
    if(h.id>=10) return mix(hex(0x202020),hex(0xffffff),l);      // subjek
    return hex(0x303030)*(.4f+.6f*l);                            // kota dan lantai
}
```

   Data yang tersedia di `Hit`: `p` posisi, `n` normal, `id` benda, `u` posisi sepanjang ruas (0..1), `v` sudut keliling, `s` panjang ruas dalam meter, `ao` celah gelap, `t` jarak. Lebar satu piksel di permukaan = `h.t*C.pix`; pakai untuk menghaluskan garis.
   Posisi dunia yang ikut bergulir: `h.p.z + C.D.gz`. Pola di lantai harus memakai ini supaya tidak ikut kamera.

3. **Butuh efek berbasis layar?** Simpan data mentah di fungsi dasar, lalu tulis fungsi `akhir` seperti `tenunAkhir` atau `risoAkhir`.
4. **Daftarkan** di `dasar()` (dan `akhir()` bila ada), naikkan `NGAYA`, lalu isi:
   - `HALUS` : true bila tepi perlu supersampling (gaya halus), false untuk gaya berbasis sel
   - `MEKAR` : kuat bloom, 0 untuk gaya kertas
   - `FILM`  : true untuk gaya bercahaya, false untuk gaya cetak
   - `TEPI` di `mesin.cpp` : warna garis gelombang transisi (ubah juga ukuran lariknya)
5. **Label dan suara**: tambah satu baris di `GAYA` dan `PLAT` (`rakit.py`), satu akor di `AK`, satu cabang di `langkah()` (`musik.py`), dan perpanjang larik `[...][g]` di pemanggilan `fm`.
6. **Uji** tiga still: jarak dekat, jarak jauh, tengah transisi. Lolos bila siluet terbaca dalam ukuran jempol.

Ide yang belum dibuat: sinar-X, kertas berlapis, termal, mozaik kaca, pasir, pena bola biru.
