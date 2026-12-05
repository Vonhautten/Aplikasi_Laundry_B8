
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSAKSI 300
#define NAMA_FILE "data_laundry.txt"

// Deklarasi Struktur Data
typedef struct
{
    char id[10];
    char nama[50];
    char telepon[20];
    char layanan[30];
    float berat;
    long totalBiaya;
} Transaksi;

// Deklarasi Modul
int CekFile();
void BuatFile();
void BacaFile(Transaksi data[], int *jumlah);
void SimpanFile(Transaksi data[], int jumlah);

// ==========================================
// 1. FUNCTION CEK FILE
// Memeriksa keberadaan file laundry
// ==========================================

int CekFile()
{
    FILE *file;

    file = fopen(NAMA_FILE, "r");

    if (file != NULL)
    {
        fclose(file);
        return 1;
    }

    return 0;
}

// ==========================================
// 2. PROCEDURE BUAT FILE
// Membuat file jika belum tersedia
// ==========================================

void BuatFile()
{
    FILE *file;

    file = fopen(NAMA_FILE, "w");

    if (file != NULL)
    {
        printf("File laundry berhasil dibuat.\n");
        fclose(file);
    }
    else
    {
        printf("Gagal membuat file laundry.\n");
    }
}

// ==========================================
// 3. PROCEDURE BACA FILE
// Membaca transaksi dari file ke array
// ==========================================

void BacaFile(Transaksi data[], int *jumlah)
{
    FILE *file;
    char baris[256];
    int hasil;

    *jumlah = 0;

    file = fopen(NAMA_FILE, "r");

    if (file == NULL)
    {
        printf("File tidak dapat dibuka.\n");
        return;
    }

    while (fgets(baris, sizeof(baris), file) != NULL)
    {

        if (*jumlah >= MAX_TRANSAKSI)
        {
            printf("Kapasitas transaksi penuh.\n");
            break;
        }

        hasil = sscanf(baris,
                       "%9[^|]|%49[^|]|%19[^|]|%29[^|]|%f|%ld",
                       data[*jumlah].id,
                       data[*jumlah].nama,
                       data[*jumlah].telepon,
                       data[*jumlah].layanan,
                       &data[*jumlah].berat,
                       &data[*jumlah].totalBiaya);

        if (hasil == 6)
        {
            (*jumlah)++;
        }
    }

    fclose(file);

    printf("Berhasil membaca %d transaksi.\n", *jumlah);
}

// ==========================================
// 4. PROCEDURE SIMPAN FILE
// Menyimpan seluruh transaksi ke file
// ==========================================

void SimpanFile(Transaksi data[], int jumlah)
{
    FILE *file;
    int i;

    file = fopen(NAMA_FILE, "w");

    if (file == NULL)
    {
        printf("Gagal menyimpan data laundry.\n");
        return;
    }

    for (i = 0; i < jumlah; i++)
    {

        fprintf(file, "%s|%s|%s|%s|%.2f|%ld\n",
                data[i].id,
                data[i].nama,
                data[i].telepon,
                data[i].layanan,
                data[i].berat,
                data[i].totalBiaya);
    }

    fclose(file);

    printf("Data laundry berhasil disimpan.\n");
}

// ==========================================
// 5. MAIN PROGRAM
// Mengatur keseluruhan jalannya program
// ==========================================

int main()
{

    // Deklarasi Variabel
    Transaksi data[MAX_TRANSAKSI];
    int jumlah;
    int pilihan;

    // Memeriksa keberadaan file
    if (CekFile() == 0)
    {
        BuatFile();
    }

    // Membaca data dari file
    BacaFile(data, &jumlah);

    // Menu Utama
    do
    {
        printf("\n");
        printf("================================\n");
        printf("         PROGRAM LAUNDRY\n");
        printf("================================\n");
        printf("1. Input Transaksi\n");
        printf("2. Cetak Data Laundry\n");
        printf("3. Keluar Program\n");
        printf("================================\n");
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) != 1)
        {

            printf("Input tidak valid!\n");

            int karakter;

            while ((karakter = getchar()) != '\n' &&
                   karakter != EOF)
                ;

            pilihan = 0;
            continue;
        }

        switch (pilihan)
        {

        case 1:
            printf("Modul Input Transaksi belum dibuat.\n");
            break;

        case 2:
            printf("Modul Cetak Data belum dibuat.\n");
            break;

        case 3:
            printf("Terima kasih telah menggunakan program.\n");
            break;

        default:
            printf("Pilihan tidak tersedia!\n");
        }

    } while (pilihan != 3);

    return 0;
}
