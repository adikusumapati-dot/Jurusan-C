/*
 * jurusan_cli.c - versi TERMINAL dari program pemilih jurusan.
 * Memakai logika yang sama persis dengan versi web (src/jurusan.c).
 *
 * Compile : gcc src/jurusan_cli.c -o jurusan
 * Jalankan: ./jurusan   (di Windows: jurusan.exe)
 */
#include <stdio.h>
#include <string.h>
#include "jurusan.c"

int main(void)
{
    mulai_ulang();

    printf("=== PEMILIH JURUSAN ===\n");
    printf("Jawab 1 (tidak sama sekali) sampai 5 (sangat setuju)\n\n");

    for (int q = 0; q < jumlah_pertanyaan(); q++) {
        int nilai = 0;
        while (nilai < 1 || nilai > 5) {
            printf("%d. %s\n   Jawaban (1-5): ", q + 1, teks_pertanyaan(q));
            if (scanf("%d", &nilai) != 1) return 1;
        }
        jawab(q, nilai);
    }

    hitung();   /* BUBBLE SORT */

    printf("\n--- Rekomendasi (diurutkan Bubble Sort) ---\n");
    for (int i = 0; i < jumlah_jurusan(); i++) {
        printf("%d. %-28s skor %d\n", i + 1, nama_peringkat(i), skor_peringkat(i));
    }
    printf("Bubble sort: %d perbandingan, %d penukaran\n", banding_sort(), tukar_sort());

    printf("\nCari jurusan (ketik \"selesai\" untuk keluar)\n");
    while (1) {
        printf("Nama jurusan: ");
        if (scanf(" %63[^\n]", buf_cari) != 1) break;
        if (strcmp(buf_cari, "selesai") == 0) break;

        int peringkat = cari();   /* LINEAR SEARCH */
        if (peringkat > 0)
            printf("-> %s ada di peringkat %d (memeriksa %d elemen)\n",
                   buf_cari, peringkat, langkah_cari());
        else
            printf("-> %s tidak ditemukan (memeriksa %d elemen)\n",
                   buf_cari, langkah_cari());
    }
    return 0;
}
