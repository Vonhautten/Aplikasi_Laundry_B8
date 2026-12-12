
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Deklarasi Struktur Data
typedef struct
{
    char id[10];
    char nama[50];
    char telepon[20];
    char layanan[30];
    float berat;
    long potonganDiskon;
    long totalBiaya;
} Transaksi;

typedef struct
{
    int jumlahTransaksi;
    float totalBerat;
    long totalPotonganDiskon;
    long totalPendapatanBersih;
} Rekap;

//Deklarasi Variabel Global
const int MAX_TRANSAKSI = 300;
const char NAMA_FILE[] = "data_laundry.txt";

// Deklarasi Modul
int CekFile();
void BuatFile();
void BacaFile(Transaksi data[], int *jumlah);
void SimpanFile(Transaksi data[], int jumlah);
void CetakDataLaundry(Transaksi data[], int jumlah);
void TampilkanMenuCetak();
int InputPilihanCetak();
void CetakSeluruhTransaksi(Transaksi data[], int jumlah);
int InputJenisLayananFilter();
void FilterTransaksi(Transaksi data[], int jumlah, int pilihan, Transaksi hasilFilter[], int *jumlahFilter, char targetLayanan[]);
void CetakHasilFilter(Transaksi data[], int jumlah);
Rekap HitungRekapitulasi(Transaksi data[], int jumlah);
void CetakRekapitulasi(Transaksi data[], int jumlah);

void JedaLayar();
void BersihkanLayar();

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
// 11. FUNCTION MENGHITUNG REKAPITULASI DATA
// Menghitung dan merekap total seluruh data transaksi
// ==========================================

Rekap HitungRekapitulasi(Transaksi data[], int jumlah)
{
    
    // Deklarasi Variabel
    int i;
    Rekap dataRekap;

    // inisialisasi dataRekap
    dataRekap.jumlahTransaksi = jumlah;
    dataRekap.totalBerat = 0;
    dataRekap.totalPotonganDiskon = 0;
    dataRekap.totalPendapatanBersih = 0;

    for (i = 0; i < jumlah; i++)
    {
        dataRekap.totalBerat = dataRekap.totalBerat + data[i].berat;
        //dataRekap.totalPotonganDiskon = dataRekap.totalPotonganDiskon + data[i].potonganDiskon;
        dataRekap.totalPendapatanBersih = dataRekap.totalPendapatanBersih + data[i].totalBiaya;
    }

    return dataRekap;
    
}

// ==========================================
// 12. PROCEDURE MENU CETAK DATA LAUNDRY
// Mengkoordinasikan pilihan pencetakan laporan data laundry.
// ==========================================

void CetakDataLaundry(Transaksi data[], int jumlah)
{

    // Deklarasi Variabel
    int pilihan;

    // Menu Cetak Data Laundry
    do
    {
        // Bersihkan layar diawal
        BersihkanLayar();

        // Menampilkan menu cetak
        TampilkanMenuCetak();

        // Menerima input pilihan menu cetak
        pilihan = InputPilihanCetak();

        // Menjalankan sub-modul berdasarkan pilihan
        switch (pilihan)
        {
        case 1:
            BersihkanLayar();
            CetakSeluruhTransaksi(data,jumlah);
            JedaLayar();
        break;
        case 2:
            BersihkanLayar();
            CetakHasilFilter(data,jumlah);
            JedaLayar();
        break;
        case 3:
            BersihkanLayar();
            CetakRekapitulasi(data,jumlah);
            JedaLayar();
        break;
        case 4:
            printf("[INFO] Kembali Ke Menu Utama\n");
        break;
        }

    } while (pilihan != 4);
    
}

// ==========================================
// 13. PROCEDURE TAMPILKAN MENU CETAK DATA
// Menampilkan menu cetak data laundry
// ==========================================

void TampilkanMenuCetak()
{
    // Menu Cetak Data Laundry
    printf("================================================\n");
    printf("           SUB-MENU CETAK DATA LAUNDRY\n");
    printf("================================================\n");
    printf("1. Cetak Seluruh Transaksi\n");
    printf("2. Filter Transaksi Berdasarkan Jenis Layanan\n");
    printf("3. Cetak Rekapitulasi\n");
    printf("4. Kembali Ke Menu Utama\n");
    printf("------------------------------------------------\n");

}

// ==========================================
// 14. FUNCTION INPUT PILIHAN CETAK DATA
// Menerima input pilihan cetak data dan melakukan validasi input.
// ==========================================

int InputPilihanCetak()
{

    // Deklarasi Variabel
    int pilihan;
    int karakter;

    // Validasi Input
    do
    {
        printf("Pilih Jenis Laporan dengan 1 - 3, atau 4 untuk kembali ke Menu Utama : ");
        if (scanf("%d", &pilihan) != 1)
        {
            printf("[PERINGATAN] Input tidak valid! Masukkan 1-3 untuk memilih jenis laporan, atau 4 untuk kembali ke Menu Utama\n");

            // Membersihkan buffer
            while ((karakter = getchar()) != '\n' && karakter != EOF);
            pilihan = 0;
        } else
        {
            if (pilihan < 1 || pilihan > 4)
            {
                printf("[PERINGATAN] Input tidak valid! Masukkan 1-3 untuk memilih jenis laporan, atau 4 untuk kembali ke Menu Utama\n");
            }
            
        }
        
    } while (pilihan < 1 || pilihan > 4);
    
    return pilihan;

}

// ==========================================
// 15. PROCEDURE menampilkan seluruh transaksi.
// Menampilkkan seluruh data transaksi ke layar
// ==========================================

void CetakSeluruhTransaksi(Transaksi data[], int jumlah)
{
    // Deklarasi Variabel
    int i;

    // Header seluruh transaksi
    printf("---------------------------------------------------------------------------------------------------\n");
    printf("                                      DAFTAR SELURUH TRANSAKSI\n");
    printf("---------------------------------------------------------------------------------------------------\n");

    // Jika jumlah data 0
    if (jumlah == 0)
    {
        printf("                                  Belum ada data transaksi\n");
    }
    // Menampilkan seluruh transaksi
    else
    {
        printf("| %-5s | %-20s | %-15s | %-15s | %11s | %14s |\n", "ID", "Nama", "Nomor Telepon", "Jenis Layanan", "Berat", "Total Biaya");
        printf("---------------------------------------------------------------------------------------------------\n");

        for (i = 0; i < jumlah; i++)
        {
            printf("| %-5s | %-20.20s | %-15.15s | %-15.15s | %8.2f kg | Rp. %10ld |\n", data[i].id, data[i].nama,
                data[i].telepon, data[i].layanan, data[i].berat, data[i].totalBiaya);
        }
        printf("---------------------------------------------------------------------------------------------------\n");
        printf("Total Data Ditampilkan : %d transaksi\n", jumlah);
    }

}

// ==========================================
// 16. FUNCTION Input filter berdasarkan jenis layanan
// Menampilkan menu pilihan jenis layanan yang akan difilter, dan melakukan validasi pada input.
// ==========================================

int InputJenisLayananFilter()
{

    // Deklarasi Variabel
    int pilihan;
    int karakter;

    // Menampilkan Menu Pilih Jenis Layanan
    printf("===============================================\n");
    printf("       FILTER BERDASARKAN JENIS LAYANAN\n");
    printf("===============================================\n");
    printf("1. Cuci Kering\n");
    printf("2. Cuci Setrika\n");
    printf("3. Express\n");
    printf("-----------------------------------------------\n");

    // Input pilihan dan validasi input
    do
    {
        printf("Pilih Jenis Layanan (1-3) : ");
        if (scanf("%d", &pilihan) != 1)
        {
            printf("[PERINGATAN] Input tidak valid! Masukkan 1-3 untuk memilih jenis layanan filter\n");

            // Membersihkan buffer
            while ((karakter = getchar()) != '\n' && karakter != EOF);
            pilihan = 0;
        } else
        {
            if (pilihan < 1 || pilihan > 3)
            {
                 printf("[PERINGATAN] Input tidak valid! Masukkan 1-3 untuk memilih jenis layanan filter\n");
            }
            
        }
        
    } while (pilihan < 1 || pilihan > 3);
    
    return pilihan;

}

// ==========================================
// 17. PROCEDURE Filter Transaksi
// Melakukan filtrasi berdasarkan jenis layanan yang dipilih
// ==========================================

void FilterTransaksi(Transaksi data[], int jumlah, int pilihan, Transaksi hasilFilter[], int *jumlahFilter, char targetLayanan[])
{
    
    // Deklarasi Variabel
    int i;

    // Mengubah pilihan menjadi string ke dalam targetLayanan
    switch (pilihan)
    {
    case 1:
        strcpy(targetLayanan, "Cuci Kering");
        break;
    case 2:
        strcpy(targetLayanan, "Cuci Setrika");
        break;
    case 3:
        strcpy(targetLayanan, "Express");
        break;
    }

    *jumlahFilter = 0;
    
    // Proses seleksi data yang sesuai dengan targetLayanan
    for (i = 0; i < jumlah; i++)
    {
        if (strcmp(data[i].layanan, targetLayanan) == 0)
        {
            hasilFilter[*jumlahFilter] = data[i];
            (*jumlahFilter)++;
        }
        
    }
    
}

// ==========================================
// 18. PROCEDURE Cetak Hasil Filter
// Menampilkan hasil filter ke layar
// ==========================================

void CetakHasilFilter(Transaksi data[], int jumlah)
{
    // Deklarasi Variabel
    int i;
    int pilihan;
    int jumlahFilter;
    Transaksi hasilFilter[MAX_TRANSAKSI];
    char targetLayanan[30];
    
    
    // Jika data tidak ada
    if (jumlah == 0)
    { 
        printf("----------------------------------------------------------------------------------\n");
        printf("                                Belum ada transaksi\n");
        printf("----------------------------------------------------------------------------------\n");
    }
    else
    {
        pilihan = InputJenisLayananFilter();

        FilterTransaksi(data, jumlah, pilihan, hasilFilter, &jumlahFilter, targetLayanan);
        printf("===DATA TRANSAKSI LAYANAN: %s ===\n", targetLayanan);
        printf("----------------------------------------------------------------------------------\n");
        
        if (jumlahFilter == 0)
        {
            printf("                               Data tidak ditemukan\n");
        }
        else
        {
            printf("| %-5s | %-20s | %-15s | %11s | %14s |\n", "ID", "Nama", "Nomor Telepon", "Berat", "Total Biaya");
        printf("----------------------------------------------------------------------------------\n");
    
            for (i = 0; i < jumlahFilter; i++)
            {
                printf("| %-5s | %-20.20s | %-15.15s | %8.2f kg | Rp. %10ld |\n", hasilFilter[i].id, hasilFilter[i].nama,
                    hasilFilter[i].telepon, hasilFilter[i].berat, hasilFilter[i].totalBiaya);
            }
            printf("----------------------------------------------------------------------------------\n");
            printf("Jumlah Transaksi ditemukan : %d transaksi\n", jumlahFilter);
        }
        
    }
    
}

// ==========================================
// 19. PROCEDURE Cetak Hasil Rekapitulasi
// Menampilkan hasil HitungRekapitulasi di layar
// ==========================================

void CetakRekapitulasi(Transaksi data[], int jumlah)
{
    
    // Deklarasi Variabel
    Rekap hasilRekap;

    // pengisian array hasilRekap oleh fungsi HitungRekapitulasi
    hasilRekap = HitungRekapitulasi(data, jumlah);
    
    // Header Rekapitulasi
    printf("==========================================================================\n");
    printf("                      REKAPITULASI TRANSAKSI LAUNDRY\n");
    printf("==========================================================================\n");
    // Jika belum ada transaksi
    if (jumlah == 0)
    {
        printf("                                        Belum ada transaksi\n");
    }
    // tampilkan data hasil rekapitulasi
    else
    {
        printf("%-25s : %d Transaksi\n", "Jumlah Total Transaksi", hasilRekap.jumlahTransaksi);
        printf("%-25s : %.2f kg\n", "Total Berat Cucian", hasilRekap.totalBerat);
        //printf("%-25s : Rp. %ld\n", "Total Potongan Diskon", hasilRekap.totalPotonganDiskon);
        printf("%-25s : Rp. %ld\n", "Total Pendapatan Bersih", hasilRekap.totalPendapatanBersih);
    }
    printf("==========================================================================\n");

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
    BersihkanLayar();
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
            CetakDataLaundry(data, jumlah);
            BersihkanLayar();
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

// ==========================================
// PROCEDURE UTILITAS MEMBERSIHKAN LAYAR
// membersihkan terminal dari command sebelumnya
// ==========================================

void BersihkanLayar()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ==========================================
// PROCEDURE UTILITAS PAUSE LAYAR
// Pause layar agar saat menampilkan data tidak langsung kembali ke menu.
// ==========================================

void JedaLayar()
{
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF);
    
    printf("\nTekan [Enter] untuk melanjutkan...");
    getchar();
}

