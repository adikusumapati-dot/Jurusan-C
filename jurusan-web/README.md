# Pemilih Jurusan Kuliah (Bubble Sort + Linear Search dalam C)

Web untuk membantu siswa SMA memilih jurusan. Pengguna menjawab 10 pertanyaan (skala 1-5), skor tiap jurusan dihitung, lalu hasilnya diurutkan dan bisa dicari.

Semua logika ditulis dalam **bahasa C** (`src/jurusan.c`), lalu di-compile ke **WebAssembly** supaya bisa berjalan di browser dan di-deploy ke Vercel.

## Letak algoritma (untuk presentasi)

| Algoritma | Fungsi | File | Dipakai untuk |
|---|---|---|---|
| Bubble sort | `bubbleSort()` | `src/jurusan.c` | Meranking jurusan dari skor tertinggi |
| Linear search | `linearSearch()` | `src/jurusan.c` | Mencari satu jurusan berdasarkan nama |

- **Bubble sort**: bandingkan dua elemen bersebelahan, tukar jika urutannya salah, ulangi sampai urut. Waktu O(n^2).
- **Linear search**: periksa elemen satu per satu dari awal sampai ketemu. Waktu O(n).
- Alur: jawaban -> `jawab()` menambah skor -> `hitung()` memanggil `bubbleSort()` -> `cari()` memanggil `linearSearch()`.

## Struktur folder

```
src/jurusan.c       logika C (bubble sort, linear search, data pertanyaan)
src/jurusan_cli.c   versi terminal, memakai jurusan.c yang sama
public/index.html   tampilan web
public/jurusan.wasm hasil compile jurusan.c (sudah disertakan)
vercel.json         memberi tahu Vercel bahwa isi web ada di folder public
build.sh            compile ulang ke wasm (opsional)
```

## Menjalankan di komputer

Versi terminal (butuh gcc):

```
gcc src/jurusan_cli.c -o jurusan
./jurusan
```

Versi web: buka folder ini di VS Code, pasang ekstensi **Live Server**, klik kanan `public/index.html` lalu **Open with Live Server**. (Membuka file dengan klik dua kali tidak bisa karena browser memblokir WebAssembly dari file lokal.)

## Upload ke GitHub

```
git init
git add .
git commit -m "Pemilih jurusan: bubble sort dan linear search"
git branch -M main
git remote add origin https://github.com/USERNAME/NAMA-REPO.git
git push -u origin main
```

## Deploy ke Vercel

1. Masuk ke vercel.com dengan akun GitHub, klik **Add New > Project**, pilih repo ini.
2. Framework Preset: **Other**. Biarkan Build Command kosong. `vercel.json` sudah mengatur folder `public`.
3. Klik **Deploy**.

## Compile ulang (opsional)

Hanya perlu jika mengubah `src/jurusan.c`. Butuh LLVM clang + wasm-ld:

```
sh build.sh
```

Hasil sebelumnya sudah ada di `public/jurusan.wasm`, jadi langkah ini boleh dilewati.
