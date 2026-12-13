# Pemilih Jurusan Kuliah (Bubble Sort + Linear Search dalam C)

Web untuk membantu siswa SMA memilih jurusan. Pengguna menjawab 10 pertanyaan (skala 1-5), skor 14 jurusan dihitung, lalu hasilnya diurutkan dan bisa dicari. Tiap jurusan menampilkan kampus unggulan beserta perkiraan skor UTBK dan rata-rata rapor SNBP.

Semua logika ditulis dalam **bahasa C** (`src/jurusan.c`), lalu di-compile ke **WebAssembly** supaya bisa berjalan di browser dan di-deploy ke Vercel.

## Letak algoritma (untuk presentasi)

Tampilan web sengaja tidak memuat label algoritma. Cara menjelaskannya ada di `PENJELASAN_PRESENTASI.md`.

| Algoritma | Fungsi | File | Dipakai untuk |
|---|---|---|---|
| Bubble sort | `bubbleSort()` | `src/jurusan.c` | Meranking jurusan dari skor tertinggi |
| Linear search | `linearSearch()` | `src/jurusan.c` | Mencari satu jurusan berdasarkan nama |

- **Bubble sort**: bandingkan dua elemen bersebelahan, tukar jika urutannya salah, ulangi sampai urut. Waktu O(n^2).
- **Linear search**: periksa elemen satu per satu dari awal sampai ketemu. Waktu O(n).
- Alur: jawaban -> `jawab()` menambah skor -> `hitung()` memanggil `bubbleSort()` -> `cari()` memanggil `linearSearch()`.

## Catatan data kampus

Tidak ada nilai minimum resmi. SNBT diperingkat sesuai kuota prodi, dan SNBP dinilai dari rapor, TKA, dan kuota sekolah. Angka UTBK dan SNBP di `src/jurusan.c` adalah **perkiraan** dari media pendidikan (Mamikos, Tirto, Pojoksatu), dan antar sumber bisa berbeda puluhan poin. Tanda -1 pada data berarti belum ada data. Cek angka resmi di snpmb.id dan situs kampus sebelum dijadikan acuan. Untuk memperbarui, ubah tabel `UNIV` di `src/jurusan.c` lalu jalankan `sh build.sh`.

## Struktur folder

```
src/jurusan.c       logika C (bubble sort, linear search, data pertanyaan, jurusan, kampus)
src/jurusan_cli.c   versi terminal, memakai jurusan.c yang sama
index.html          tampilan web (harus di folder paling luar repo)
jurusan.wasm        hasil compile jurusan.c (sudah disertakan)
build.sh            compile ulang ke wasm (opsional)
PENJELASAN_PRESENTASI.md  catatan menjelaskan bubble sort dan linear search
```

## Menjalankan di komputer

Versi terminal (butuh gcc):

```
gcc src/jurusan_cli.c -o jurusan
./jurusan
```

Versi web: buka folder ini di VS Code, pasang ekstensi **Live Server**, klik kanan `index.html` lalu **Open with Live Server**. (Membuka file dengan klik dua kali tidak bisa karena browser memblokir WebAssembly dari file lokal.)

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
2. Framework Preset: **Other**. Biarkan Build Command dan Output Directory kosong, dan Root Directory tetap `./`.
3. Klik **Deploy**.

Kalau muncul **404 NOT_FOUND**, penyebab paling sering adalah `index.html` tidak berada di folder paling luar repo GitHub (misalnya repo berisi folder `jurusan-web/` lagi di dalamnya). Buka repo di GitHub: `index.html` dan `jurusan.wasm` harus langsung terlihat di halaman utama repo. Kalau tidak, push ulang dari dalam folder yang berisi `index.html`, atau ubah **Root Directory** di Vercel (Settings > General) ke folder tersebut lalu Redeploy.

## Compile ulang (opsional)

Hanya perlu jika mengubah `src/jurusan.c`. Butuh LLVM clang + wasm-ld:

```
sh build.sh
```

Hasil sebelumnya sudah ada di `jurusan.wasm`, jadi langkah ini boleh dilewati.
