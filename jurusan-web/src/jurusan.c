/*
 * jurusan.c  -  INTI LOGIKA PROGRAM (bahasa C)
 *
 * Berisi dua algoritma tugas Algoritma & Pemrograman:
 *   1. BUBBLE SORT   -> fungsi bubbleSort()   (mengurutkan jurusan dari skor tertinggi)
 *   2. LINEAR SEARCH -> fungsi linearSearch() (mencari satu jurusan berdasarkan nama)
 *
 * File ini dipakai oleh dua program:
 *   - Web  : di-compile ke WebAssembly (public/jurusan.wasm)
 *   - Terminal : src/jurusan_cli.c (untuk demo / uji dengan gcc)
 *
 * Sengaja TIDAK memakai library standar (stdio.h, string.h) supaya bisa
 * di-compile ke WebAssembly tanpa tambahan apa pun.
 */

#ifdef __wasm__
  #define EXPORT(n) __attribute__((export_name(n)))
#else
  #define EXPORT(n)
#endif

#define JML_JURUSAN 8
#define JML_TANYA   10

/* ------------------------------------------------------------------ */
/* DATA                                                                */
/* ------------------------------------------------------------------ */

typedef struct {
    const char *nama;
    int skor;
} Jurusan;

/* Urutan kolom pada tabel BOBOT mengikuti urutan nama ini */
static const char *NAMA[JML_JURUSAN] = {
    "Teknik Informatika",
    "Kedokteran",
    "Manajemen Bisnis",
    "Desain Komunikasi Visual",
    "Teknik Elektro dan Otomasi",
    "Hukum",
    "Psikologi",
    "Pendidikan Guru"
};

static const char *PERTANYAAN[JML_TANYA] = {
    "Aku senang memecahkan soal logika dan matematika.",
    "Aku tertarik dengan biologi, tubuh manusia, dan dunia kesehatan.",
    "Aku suka menggambar, mendesain, atau mengutak-atik hal visual.",
    "Aku senang berbicara, berdebat, dan menyampaikan argumen.",
    "Aku suka memimpin, berjualan, atau membuat usaha.",
    "Aku suka mengutak-atik alat elektronik atau robot.",
    "Aku peduli dengan perasaan orang dan suka mendengarkan curhat.",
    "Aku senang mengajar atau menjelaskan sesuatu ke orang lain.",
    "Aku betah membaca teks panjang, aturan, dan detail kecil.",
    "Aku penasaran cara membuat program, aplikasi, atau website."
};

/* BOBOT[pertanyaan][jurusan]: seberapa kuat pertanyaan itu mengarah ke jurusan (0-3).
 * Urutan kolom: TI, Kedokteran, Manajemen, DKV, Elektro, Hukum, Psikologi, Pendidikan */
static const int BOBOT[JML_TANYA][JML_JURUSAN] = {
    {3, 0, 1, 0, 3, 0, 0, 0},
    {0, 3, 0, 0, 0, 0, 1, 0},
    {0, 0, 0, 3, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 3, 1, 0},
    {0, 0, 3, 0, 0, 1, 0, 0},
    {1, 0, 0, 0, 3, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 3, 1},
    {0, 0, 0, 0, 0, 0, 1, 3},
    {0, 1, 0, 0, 0, 3, 0, 0},
    {3, 0, 0, 1, 1, 0, 0, 0}
};

static Jurusan data[JML_JURUSAN];   /* array yang diurutkan & dicari */
static char buf_cari[64];           /* tempat JavaScript menulis kata kunci pencarian */
static int  jml_banding = 0;        /* statistik bubble sort: jumlah perbandingan */
static int  jml_tukar   = 0;        /* statistik bubble sort: jumlah penukaran    */
static int  jml_langkah = 0;        /* statistik linear search: elemen yg diperiksa */

/* ------------------------------------------------------------------ */
/* ALGORITMA 1: BUBBLE SORT                                            */
/* ------------------------------------------------------------------ */
/*
 * Cara kerja:
 *  - Loop luar (i) mengulang proses sebanyak n-1 putaran.
 *  - Loop dalam (j) membandingkan dua elemen yang bersebelahan: a[j] dan a[j+1].
 *  - Jika urutannya salah (skor kiri < skor kanan), kedua elemen DITUKAR.
 *  - Setiap satu putaran, elemen dengan skor terkecil "menggelembung"
 *    ke posisi paling kanan, sehingga putaran berikutnya
 *    boleh berhenti satu elemen lebih awal (n - i - 1).
 * Hasil: array terurut MENURUN (skor tertinggi di indeks 0 = peringkat 1).
 * Kompleksitas waktu: O(n^2).
 */
static void bubbleSort(Jurusan a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            jml_banding++;
            if (a[j].skor < a[j + 1].skor) {
                Jurusan temp = a[j];
                a[j]     = a[j + 1];
                a[j + 1] = temp;
                jml_tukar++;
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* ALGORITMA 2: LINEAR SEARCH                                          */
/* ------------------------------------------------------------------ */

static char hurufKecil(char c)
{
    return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
}

/* Bandingkan dua teks tanpa membedakan huruf besar/kecil. 1 = sama, 0 = beda */
static int samaNama(const char *a, const char *b)
{
    while (*a && *b) {
        if (hurufKecil(*a) != hurufKecil(*b)) return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/*
 * Cara kerja:
 *  - Periksa elemen satu per satu mulai dari indeks 0.
 *  - Jika nama sama dengan yang dicari, langsung kembalikan indeksnya.
 *  - Jika sampai elemen terakhir tidak ketemu, kembalikan -1.
 * Karena array sudah diurutkan bubble sort, indeks + 1 = peringkat jurusan itu.
 * Kompleksitas waktu: O(n).
 */
static int linearSearch(Jurusan a[], int n, const char *cari)
{
    jml_langkah = 0;
    for (int i = 0; i < n; i++) {
        jml_langkah++;
        if (samaNama(a[i].nama, cari)) {
            return i;
        }
    }
    return -1;
}

/* ------------------------------------------------------------------ */
/* FUNGSI YANG DIPANGGIL OLEH WEB (JavaScript) / PROGRAM TERMINAL      */
/* ------------------------------------------------------------------ */

EXPORT("jumlah_pertanyaan")
int jumlah_pertanyaan(void) { return JML_TANYA; }

EXPORT("jumlah_jurusan")
int jumlah_jurusan(void) { return JML_JURUSAN; }

EXPORT("teks_pertanyaan")
const char *teks_pertanyaan(int i) { return PERTANYAAN[i]; }

/* Kosongkan skor & kembalikan urutan awal jurusan */
EXPORT("mulai_ulang")
void mulai_ulang(void)
{
    for (int i = 0; i < JML_JURUSAN; i++) {
        data[i].nama = NAMA[i];
        data[i].skor = 0;
    }
    jml_banding = jml_tukar = jml_langkah = 0;
}

/* Simpan jawaban (1-5) untuk pertanyaan ke-q, tambahkan ke skor tiap jurusan */
EXPORT("jawab")
void jawab(int q, int nilai)
{
    for (int j = 0; j < JML_JURUSAN; j++) {
        data[j].skor += nilai * BOBOT[q][j];
    }
}

/* Urutkan hasil dengan BUBBLE SORT */
EXPORT("hitung")
void hitung(void)
{
    jml_banding = 0;
    jml_tukar = 0;
    bubbleSort(data, JML_JURUSAN);
}

EXPORT("nama_peringkat")
const char *nama_peringkat(int i) { return data[i].nama; }

EXPORT("skor_peringkat")
int skor_peringkat(int i) { return data[i].skor; }

EXPORT("banding_sort")
int banding_sort(void) { return jml_banding; }

EXPORT("tukar_sort")
int tukar_sort(void) { return jml_tukar; }

/* Alamat buffer teks pencarian (JavaScript menulis kata kunci ke sini) */
EXPORT("alamat_buffer")
char *alamat_buffer(void) { return buf_cari; }

/* Cari jurusan dengan LINEAR SEARCH. Mengembalikan peringkat (1..n) atau 0 jika tidak ada */
EXPORT("cari")
int cari(void)
{
    int idx = linearSearch(data, JML_JURUSAN, buf_cari);
    return idx + 1;
}

EXPORT("langkah_cari")
int langkah_cari(void) { return jml_langkah; }
