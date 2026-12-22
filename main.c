#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ==========================================
// DEKLARASI STRUKTUR DATA
// ==========================================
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
    int jumlahDiskon;
    long totalPendapatanBersih;
} Rekap;

typedef struct
{
    char nama[50];
    char telepon[20];
    int jumlahTransaksi;
    float totalBerat;
    long totalBelanja;
} PelangganRank;

// ==========================================
// DEKLARASI KONSTANTA GLOBAL
// ==========================================
const int MAX_TRANSAKSI = 300;
const char NAMA_FILE[] = "data_laundry.txt";

// ==========================================
// DEKLARASI PROTOTYPE MODUL
// ==========================================
int CekFile();
void BuatFile();
void BacaFile(Transaksi data[], int *jumlah);
void SimpanFile(Transaksi data[], int jumlah);

void TampilkanMenuUtama();

void InputTransaksi(Transaksi *trxBaru, int *kodeLayanan);
char *GenerateID(int jumlahData, char id[]);
long HitungBiaya(int kodeLayanan, float berat, int kodeGacha, long *potonganDiskon);
int UndiAngkaGacha();
int ProsesGachaDiskon();
void TambahTransaksi(Transaksi data[], int *jumlah);

Rekap HitungRekapitulasi(Transaksi data[], int jumlah);
void CetakDataLaundry(Transaksi data[], int jumlah);
void TampilkanMenuCetak();
void CetakSeluruhTransaksi(Transaksi data[], int jumlah);
void TampilkanMenuJenisLayananFilter();
void FilterTransaksi(Transaksi data[], int jumlah, int pilihan, Transaksi hasilFilter[], int *jumlahFilter, char targetLayanan[]);
void CetakHasilFilter(Transaksi data[], int jumlah);
void CetakRekapitulasi(Transaksi data[], int jumlah);

void TampilkanLeaderboard(Transaksi data[], int jumlah);
void HitungRankingPelanggan(Transaksi data[], int jumlah, PelangganRank rankList[], int *jmlPelanggan);

int ValidasiInput(int batasBawah, int batasAtas, char messageInput[]);
void BersihkanBuffer();
void BersihkanLayar();
void JedaLayar();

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
        fprintf(file, "ID|Nama|NomorTelepon|JenisLayanan|Berat|TotalBiaya\n");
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
    int penuh = 0;
    long tarifPerKg, biayaAwal;

    *jumlah = 0;

    file = fopen(NAMA_FILE, "r");

    if (file == NULL)
    {
        printf("File tidak dapat dibuka.\n");
        return;
    }

    if (fgets(baris, sizeof(baris), file) != NULL)
    {
        // Jika baris pertama BUKAN header (tanpa header), kembalikan pointer ke awal file
        if (strncmp(baris, "ID|", 3) != 0)
        {
            rewind(file);
        }
    }

    while (fgets(baris, sizeof(baris), file) != NULL && !penuh)
    {
        if (*jumlah >= MAX_TRANSAKSI)
        {
            printf("Kapasitas transaksi penuh.\n");
            penuh = 1;
        }
        else
        {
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
                // Hitung ulang potongan diskon berdasarkan layanan dan berat agar akurat saat direkap
                if (strcmp(data[*jumlah].layanan, "Cuci Kering") == 0)
                    tarifPerKg = 5000;
                else if (strcmp(data[*jumlah].layanan, "Cuci Setrika") == 0)
                    tarifPerKg = 7000;
                else
                    tarifPerKg = 10000;

                biayaAwal = (long)(data[*jumlah].berat * tarifPerKg + 0.5f);
                data[*jumlah].potonganDiskon = biayaAwal - data[*jumlah].totalBiaya;
                if (data[*jumlah].potonganDiskon < 0)
                {
                    data[*jumlah].potonganDiskon = 0;
                }

                (*jumlah)++;
            }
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

    fprintf(file, "ID|Nama|NomorTelepon|JenisLayanan|Berat|TotalBiaya\n");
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

    printf("[SUKSES] Data berhasil disimpan.\n");
}

// ==========================================
// 5. PROCEDURE TAMPILKAN MENU UTAMA
// Menampilkan daftar pilihan menu utama aplikasi laundry
// ==========================================
void TampilkanMenuUtama()
{
    printf("===================================================\n");
    printf("                CRAZY KILLER LAUNDRY                \n");
    printf("===================================================\n");
    printf("MENU UTAMA :\n");
    printf("1. Input Transaksi\n");
    printf("2. Cetak Data Laundry\n");
    printf("3. Leaderboard\n");
    printf("4. Keluar Program\n");
    printf("---------------------------------------------------\n");
}

// ==========================================
// 6. PROCEDURE INPUT TRANSAKSI
// Meminta dan memvalidasi masukan data transaksi (nama, telepon, jenis layanan, berat)
// ==========================================
void InputTransaksi(Transaksi *trxBaru, int *kodeLayanan)
{
    int valid;
    int adaAngka;
    int adaHuruf;

    do
    {
        valid = 1;

        printf("Masukkan Nama Pelanggan      : ");
        if (fgets(trxBaru->nama, sizeof(trxBaru->nama), stdin) != NULL)
        {
            if (strchr(trxBaru->nama, '\n') == NULL)
            {
                BersihkanBuffer();
            }
            trxBaru->nama[strcspn(trxBaru->nama, "\n")] = '\0';
        }

        printf("Masukkan Nomor Telepon       : ");
        if (fgets(trxBaru->telepon, sizeof(trxBaru->telepon), stdin) != NULL)
        {
            if (strchr(trxBaru->telepon, '\n') == NULL)
            {
                BersihkanBuffer();
            }
            trxBaru->telepon[strcspn(trxBaru->telepon, "\n")] = '\0';
        }

        printf("Pilih Jenis Layanan :\n");
        printf("  1. Cuci Kering  (Rp. 5.000/kg)\n");
        printf("  2. Cuci Setrika (Rp. 7.000/kg)\n");
        printf("  3. Express      (Rp. 10.000/kg)\n");
        printf("Pilihan Layanan (1-3)        : ");
        if (scanf("%d", kodeLayanan) != 1)
        {
            *kodeLayanan = 0;
        }
        BersihkanBuffer();

        printf("Masukkan Berat Cucian (kg)   : ");
        if (scanf("%f", &trxBaru->berat) != 1)
        {
            trxBaru->berat = 0;
        }
        BersihkanBuffer();

        adaAngka = 0;
        for (int i = 0; trxBaru->nama[i] != '\0'; i++)
        {
            if (trxBaru->nama[i] >= '0' && trxBaru->nama[i] <= '9')
            {
                adaAngka = 1;
            }
        }

        adaHuruf = 0;
        for (int i = 0; trxBaru->telepon[i] != '\0'; i++)
        {
            if ((trxBaru->telepon[i] >= 'a' && trxBaru->telepon[i] <= 'z') ||
                (trxBaru->telepon[i] >= 'A' && trxBaru->telepon[i] <= 'Z'))
            {
                adaHuruf = 1;
            }
        }

        if (strlen(trxBaru->nama) == 0)
        {
            printf("[PERINGATAN] Nama pelanggan tidak boleh kosong!\n");
            valid = 0;
        }

        if (adaAngka)
        {
            printf("[PERINGATAN] Nama pelanggan tidak boleh mengandung angka!\n");
            valid = 0;
        }

        if (adaHuruf)
        {
            printf("[PERINGATAN] Nomor telepon tidak boleh mengandung huruf!\n");
            valid = 0;
        }

        if (strlen(trxBaru->telepon) == 0)
        {
            printf("[PERINGATAN] Nomor telepon tidak boleh kosong!\n");
            valid = 0;
        }

        if (strchr(trxBaru->nama, '|') != NULL || strchr(trxBaru->telepon, '|') != NULL)
        {
            printf("[PERINGATAN] Nama dan nomor telepon tidak boleh mengandung karakter '|'!\n");
            valid = 0;
        }
        if (*kodeLayanan < 1 || *kodeLayanan > 3)
        {
            printf("[PERINGATAN] Pilihan layanan tidak valid! Pilih 1, 2, atau 3.\n");
            valid = 0;
        }
        if (trxBaru->berat <= 0)
        {
            printf("[PERINGATAN] Berat cucian harus lebih dari 0 kg!\n");
            valid = 0;
        }
        if (!valid)
        {
            printf("Silakan masukkan data transaksi kembali.\n\n");
        }
    } while (valid != 1);

    switch (*kodeLayanan)
    {
    case 1:
        strcpy(trxBaru->layanan, "Cuci Kering");
        break;
    case 2:
        strcpy(trxBaru->layanan, "Cuci Setrika");
        break;
    case 3:
        strcpy(trxBaru->layanan, "Express");
        break;
    default:
        strcpy(trxBaru->layanan, "");
        break;
    }
}

// ==========================================
// 7. FUNCTION GENERATE ID
// Menghasilkan ID transaksi otomatis (L001, L002, dst.) berdasarkan jumlah transaksi
// ==========================================
char *GenerateID(int jumlahData, char id[])
{
    int nomorUrut;

    nomorUrut = jumlahData + 1;

    if (nomorUrut < 10)
    {
        sprintf(id, "L00%d", nomorUrut);
    }
    else if (nomorUrut < 100)
    {
        sprintf(id, "L0%d", nomorUrut);
    }
    else
    {
        sprintf(id, "L%d", nomorUrut);
    }

    return id;
}

// ==========================================
// 8. FUNCTION HITUNG BIAYA
// Menghitung biaya laundry, diskon berat > 5 kg, serta diskon tambahan dari hasil gacha
// ==========================================
long HitungBiaya(int kodeLayanan, float berat, int kodeGacha, long *potonganDiskon)
{
    long tarifPerKg = 0;
    long biayaAwal;
    long totalBayar;
    long diskonGacha;
    int persenGacha = 0;

    switch (kodeLayanan)
    {
    case 1:
        tarifPerKg = 5000;
        break;
    case 2:
        tarifPerKg = 7000;
        break;
    case 3:
        tarifPerKg = 10000;
        break;
    default:
        tarifPerKg = 0;
        break;
    }

    biayaAwal = (long)(berat * tarifPerKg + 0.5f);

    if (berat > 5.0f)
    {
        *potonganDiskon = (long)(biayaAwal * 0.10f + 0.5f);
        totalBayar = biayaAwal - *potonganDiskon;
    }
    else
    {
        *potonganDiskon = 0;
        totalBayar = biayaAwal;
    }

    switch (kodeGacha)
    {
    case 1:
        persenGacha = 5;
        break;
    case 2:
        persenGacha = 10;
        break;
    case 3:
        persenGacha = 15;
        break;
    default:
        persenGacha = 0;
        break;
    }

    diskonGacha = (long)(totalBayar * (persenGacha / 100.0f) + 0.5f);
    *potonganDiskon += diskonGacha;
    totalBayar -= diskonGacha;

    if (totalBayar < 0)
    {
        totalBayar = 0;
    }

    return totalBayar;
}

// ==========================================
// 9. FUNCTION UNDI ANGKA GACHA
// Mengacak angka hasil gacha (0 = Zonk, 1 = 5%, 2 = 10%, 3 = 15%) sesuai bobot peluang
// ==========================================
int UndiAngkaGacha()
{
    const int BOBOT_ZONK = 50;
    const int BOBOT_1 = 25;
    const int BOBOT_2 = 15;
    const int BOBOT_3 = 10;

    int totalBobot = BOBOT_ZONK + BOBOT_1 + BOBOT_2 + BOBOT_3;
    int roll = rand() % totalBobot;

    if (roll < BOBOT_ZONK)
    {
        return 0;
    }
    else if (roll < BOBOT_ZONK + BOBOT_1)
    {
        return 1;
    }
    else if (roll < BOBOT_ZONK + BOBOT_1 + BOBOT_2)
    {
        return 2;
    }
    else
    {
        return 3;
    }
}

// ==========================================
// 10. FUNCTION PROSES GACHA DISKON
// Menangani interaksi tekan Enter untuk mengundi dan menampilkan hasil gacha diskon tambahan
// ==========================================
int ProsesGachaDiskon()
{
    int hasil;

    printf("===================================================\n");
    printf("                  GACHA DISKON TAMBAHAN            \n");
    printf("===================================================\n");
    printf("Hadiah Undian :\n");
    printf("  0 -> Zonk (0%%)\n");
    printf("  1 -> Diskon tambahan 5%%\n");
    printf("  2 -> Diskon tambahan 10%%\n");
    printf("  3 -> Diskon tambahan 15%%\n");
    printf("---------------------------------------------------\n");

    printf("Tekan [Enter] untuk melakukan gacha...");
    getchar();

    hasil = UndiAngkaGacha();

    printf("Angka undian keluar : %d\n", hasil);
    switch (hasil)
    {
    case 1:
        printf("[GACHA] Selamat! Kamu dapat diskon tambahan 5%%!\n");
        break;
    case 2:
        printf("[GACHA] Mantap! Kamu dapat diskon tambahan 10%%!\n");
        break;
    case 3:
        printf("[GACHA] Jackpot! Kamu dapat diskon tambahan 15%%!\n");
        break;
    default:
        printf("[GACHA] Zonk! Belum dapat diskon tambahan kali ini.\n");
        break;
    }

    return hasil;
}

// ==========================================
// 11. PROCEDURE TAMBAH TRANSAKSI
// Mengkoordinasikan input transaksi, gacha diskon, perhitungan biaya, dan penyimpanan data baru
// ==========================================
void TambahTransaksi(Transaksi data[], int *jumlah)
{
    Transaksi trxBaru;
    int kodeLayanan;
    int kodeGacha;

    printf("===================================================\n");
    printf("               INPUT TRANSAKSI BARU                \n");
    printf("===================================================\n");

    if (*jumlah >= MAX_TRANSAKSI)
    {
        printf("[PERINGATAN] Kapasitas penyimpanan penuh (Maksimal %d transaksi)!\n", MAX_TRANSAKSI);
        return;
    }

    GenerateID(*jumlah, trxBaru.id);
    printf("ID Transaksi Otomatis        : %s\n", trxBaru.id);

    InputTransaksi(&trxBaru, &kodeLayanan);

    BersihkanLayar();

    kodeGacha = ProsesGachaDiskon();
    JedaLayar();

    trxBaru.totalBiaya = HitungBiaya(kodeLayanan, trxBaru.berat, kodeGacha, &trxBaru.potonganDiskon);

    data[*jumlah] = trxBaru;
    (*jumlah)++;

    BersihkanLayar();

    printf("\n---------------------------------------------------\n");
    printf("RINCIAN TRANSAKSI:\n");
    printf("ID Transaksi  : %s\n", trxBaru.id);
    printf("Nama          : %s\n", trxBaru.nama);
    printf("Nomor Telepon : %s\n", trxBaru.telepon);
    printf("Jenis Layanan : %s\n", trxBaru.layanan);
    printf("Berat Cucian  : %.2f kg\n", trxBaru.berat);
    printf("Diskon        : Rp. %ld\n", trxBaru.potonganDiskon);
    printf("Total Biaya   : Rp. %ld\n", trxBaru.totalBiaya);
    printf("---------------------------------------------------\n");
    printf("[SUKSES] Data transaksi berhasil ditambahkan!\n");
}

// ==========================================
// 12. FUNCTION HITUNG REKAPITULASI
// Menghitung jumlah transaksi, total berat, jumlah diskon, dan pendapatan bersih
// ==========================================
Rekap HitungRekapitulasi(Transaksi data[], int jumlah)
{
    int i;
    Rekap dataRekap;

    dataRekap.jumlahTransaksi = jumlah;
    dataRekap.totalBerat = 0;
    dataRekap.jumlahDiskon = 0;
    dataRekap.totalPendapatanBersih = 0;

    for (i = 0; i < jumlah; i++)
    {
        dataRekap.totalBerat = dataRekap.totalBerat + data[i].berat;
        if (data[i].potonganDiskon > 0)
        {
            dataRekap.jumlahDiskon = dataRekap.jumlahDiskon + 1;
        }
        dataRekap.totalPendapatanBersih = dataRekap.totalPendapatanBersih + data[i].totalBiaya;
    }

    return dataRekap;
}

// ==========================================
// 13. PROCEDURE CETAK DATA LAUNDRY
// Mengkoordinasikan pilihan pencetakan laporan data laundry
// ==========================================
void CetakDataLaundry(Transaksi data[], int jumlah)
{
    int pilihan;

    do
    {
        BersihkanLayar();
        TampilkanMenuCetak();
        pilihan = ValidasiInput(1, 4, "Pilih jenis laporan (1-4) : ");

        switch (pilihan)
        {
        case 1:
            BersihkanLayar();
            CetakSeluruhTransaksi(data, jumlah);
            JedaLayar();
            break;
        case 2:
            BersihkanLayar();
            CetakHasilFilter(data, jumlah);
            JedaLayar();
            break;
        case 3:
            BersihkanLayar();
            CetakRekapitulasi(data, jumlah);
            JedaLayar();
            break;
        case 4:
            printf("[INFO] Kembali ke Menu Utama...\n");
            JedaLayar();
            BersihkanLayar();
            break;
        }

    } while (pilihan != 4);
}

// ==========================================
// 14. PROCEDURE TAMPILKAN MENU CETAK
// Menampilkan pilihan sub-menu cetak data laundry
// ==========================================
void TampilkanMenuCetak()
{
    printf("===================================================\n");
    printf("            SUB-MENU CETAK DATA LAUNDRY\n");
    printf("===================================================\n");
    printf("1. Cetak Seluruh Transaksi\n");
    printf("2. Filter Transaksi Berdasarkan Jenis Layanan\n");
    printf("3. Cetak Rekapitulasi Transaksi\n");
    printf("4. Kembali ke Menu Utama\n");
    printf("---------------------------------------------------\n");
}

// ==========================================
// 15. PROCEDURE CETAK SELURUH TRANSAKSI
// Menampilkan seluruh data transaksi ke layar
// ==========================================
void CetakSeluruhTransaksi(Transaksi data[], int jumlah)
{
    int i;

    printf("---------------------------------------------------------------------------------------------------\n");
    printf("                                      DAFTAR SELURUH TRANSAKSI\n");
    printf("---------------------------------------------------------------------------------------------------\n");

    if (jumlah == 0)
    {
        printf("                                      Belum ada data transaksi\n");
    }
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
// 16. PROCEDURE TAMPILKAN MENU JENIS LAYANAN FILTER
// Menampilkan menu pilihan jenis layanan untuk penyaringan transaksi
// ==========================================
void TampilkanMenuJenisLayananFilter()
{
    printf("===================================================\n");
    printf("         FILTER TRANSAKSI BERDASARKAN LAYANAN      \n");
    printf("===================================================\n");
    printf("Pilih Layanan Filter :\n");
    printf("  1. Cuci Kering\n");
    printf("  2. Cuci Setrika\n");
    printf("  3. Express\n");
    printf("---------------------------------------------------\n");
}

// ==========================================
// 17. PROCEDURE FILTER TRANSAKSI
// Menyeleksi transaksi berdasarkan jenis layanan yang dipilih
// ==========================================
void FilterTransaksi(Transaksi data[], int jumlah, int pilihan, Transaksi hasilFilter[], int *jumlahFilter, char targetLayanan[])
{
    int i;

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
// 18. PROCEDURE CETAK HASIL FILTER
// Menampilkan hasil seleksi transaksi berdasarkan jenis layanan
// ==========================================
void CetakHasilFilter(Transaksi data[], int jumlah)
{
    int i;
    int pilihan;
    int jumlahFilter;
    Transaksi hasilFilter[MAX_TRANSAKSI];
    char targetLayanan[30];

    if (jumlah == 0)
    {
        printf("----------------------------------------------------------------------------------\n");
        printf("                                Belum ada transaksi\n");
        printf("----------------------------------------------------------------------------------\n");
    }
    else
    {
        TampilkanMenuJenisLayananFilter();
        pilihan = ValidasiInput(1, 3, "Pilihan Layanan (1-3) : ");

        FilterTransaksi(data, jumlah, pilihan, hasilFilter, &jumlahFilter, targetLayanan);
        BersihkanLayar();
        printf("\n=== DATA TRANSAKSI LAYANAN: %s ===\n", targetLayanan);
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
            printf("Jumlah Transaksi Ditemukan : %d transaksi\n", jumlahFilter);
        }
    }
}

// ==========================================
// 19. PROCEDURE CETAK REKAPITULASI
// Menampilkan hasil rekapitulasi transaksi ke layar
// ==========================================
void CetakRekapitulasi(Transaksi data[], int jumlah)
{
    Rekap hasilRekap;

    hasilRekap = HitungRekapitulasi(data, jumlah);

    printf("==========================================================================\n");
    printf("                      REKAPITULASI TRANSAKSI LAUNDRY\n");
    printf("==========================================================================\n");

    if (jumlah == 0)
    {
        printf("                            Belum ada transaksi\n");
    }
    else
    {
        printf("%-40s : %d transaksi\n", "Jumlah Total Transaksi", hasilRekap.jumlahTransaksi);
        printf("%-40s : %.2f kg\n", "Total Berat Cucian", hasilRekap.totalBerat);
        printf("%-40s : %d transaksi\n", "Jumlah Transaksi Dengan Diskon", hasilRekap.jumlahDiskon);
        printf("%-40s : Rp. %ld\n", "Total Pendapatan Bersih", hasilRekap.totalPendapatanBersih);
    }
    printf("==========================================================================\n");
}

// ==========================================
// 20. PROCEDURE TAMPILKAN LEADERBOARD
// Mengkoordinasikan perhitungan, pengurutan, dan tampilan peringkat pelanggan
// ==========================================
void TampilkanLeaderboard(Transaksi data[], int jumlah)
{
    PelangganRank rankList[MAX_TRANSAKSI];
    int jmlPelanggan, i;
    const char *medali[] = {"1 GOLD", "2 SILVER", "3 BRONZE"};

    printf("+===============================================================================================+\n");
    printf("|                           *  *  *   L E A D E R B O A R D   *  *  *                           |\n");
    printf("|                                    PELANGGAN SETIA LAUNDRY                                    |\n");
    printf("|                            ~ ~ ~  Cuci bersih, hati senang  ~ ~ ~                             |\n");
    printf("+===============================================================================================+\n");

    if (jumlah == 0)
    {
        printf("|                                                                                               |\n");
        printf("|                        (._.)  Belum ada data transaksi yang tercatat.                         |\n");
        printf("|                                                                                               |\n");
        printf("+===============================================================================================+\n");
        return;
    }

    HitungRankingPelanggan(data, jumlah, rankList, &jmlPelanggan);

    printf("| %-9s | %-20s | %-15s | %-9s | %11s | %14s |\n",
           "Peringkat", "Nama Pelanggan", "Nomor Telepon", "Transaksi", "Total Berat", "Total Biaya");
    printf("+-----------------------------------------------------------------------------------------------+\n");

    for (i = 0; i < jmlPelanggan; i++)
    {
        /* kolom peringkat: top 3 pakai medali, sisanya angka */
        if (i < 3)
            printf("| %-9s ", medali[i]);
        else
            printf("| %-9d ", i + 1);

        printf("| %-20.20s | %-15.15s | %-5dKali | %8.2f kg | Rp. %10ld |\n",
               rankList[i].nama,
               rankList[i].telepon,
               rankList[i].jumlahTransaksi,
               rankList[i].totalBerat,
               rankList[i].totalBelanja);

        /* garis tipis setelah podium (top 3) */
        if (i == 2 && jmlPelanggan > 3)
            printf("+...............................................................................................+\n");
    }
    printf("+...............................................................................................+\n");
}

// ==========================================
// 21. PROCEDURE HITUNG RANKING PELANGGAN
// Mengakumulasi transaksi per pelanggan dan mengurutkannya secara descending berdasarkan total biaya
// ==========================================
void HitungRankingPelanggan(Transaksi data[], int jumlah, PelangganRank rankList[], int *jmlPelanggan)
{
    int i, j, idx;
    int ditemukan;
    PelangganRank temp;

    *jmlPelanggan = 0;

    // Tahap 1: Agregasi data per pelanggan (berdasarkan nama dan nomor telepon)
    for (i = 0; i < jumlah; i++)
    {
        ditemukan = 0;
        for (j = 0; j < *jmlPelanggan && !ditemukan; j++)
        {
            if (strcmp(rankList[j].nama, data[i].nama) == 0 &&
                strcmp(rankList[j].telepon, data[i].telepon) == 0)
            {
                ditemukan = 1;
                idx = j;
            }
        }

        if (ditemukan)
        {
            rankList[idx].jumlahTransaksi++;
            rankList[idx].totalBerat += data[i].berat;
            rankList[idx].totalBelanja += data[i].totalBiaya;
        }
        else
        {
            strcpy(rankList[*jmlPelanggan].nama, data[i].nama);
            strcpy(rankList[*jmlPelanggan].telepon, data[i].telepon);
            rankList[*jmlPelanggan].jumlahTransaksi = 1;
            rankList[*jmlPelanggan].totalBerat = data[i].berat;
            rankList[*jmlPelanggan].totalBelanja = data[i].totalBiaya;
            (*jmlPelanggan)++;
        }
    }

    // Tahap 2: Bubble Sort Descending berdasarkan totalBelanja
    for (i = 0; i < *jmlPelanggan - 1; i++)
    {
        for (j = 0; j < *jmlPelanggan - i - 1; j++)
        {
            if (rankList[j].totalBelanja < rankList[j + 1].totalBelanja)
            {
                temp = rankList[j];
                rankList[j] = rankList[j + 1];
                rankList[j + 1] = temp;
            }
        }
    }
}

// ==========================================
// MAIN PROGRAM
// Mengatur keseluruhan jalannya program
// ==========================================
int main()
{
    Transaksi data[MAX_TRANSAKSI];
    int jumlah = 0;
    int pilihan;

    srand((unsigned int)time(NULL));

    if (CekFile() == 0)
    {
        BuatFile();
    }

    BacaFile(data, &jumlah);

    BersihkanLayar();
    do
    {
        TampilkanMenuUtama();
        pilihan = ValidasiInput(1, 4, "Masukkan pilihan menu (1-4) : ");

        switch (pilihan)
        {
        case 1:
            BersihkanLayar();
            TambahTransaksi(data, &jumlah);
            printf("\nMenyimpan seluruh data transaksi ke file '%s'...\n", NAMA_FILE);
            SimpanFile(data, jumlah);
            JedaLayar();
            BersihkanLayar();
            break;

        case 2:
            CetakDataLaundry(data, jumlah);
            BersihkanLayar();
            break;

        case 3:
            BersihkanLayar();
            TampilkanLeaderboard(data, jumlah);
            JedaLayar();
            BersihkanLayar();
            break;

        case 4:
            printf("Terima kasih telah menggunakan Crazy Killer Laundry!\n");
            break;
        }

    } while (pilihan != 4);

    return 0;
}

// ==========================================
// FUNCTION UTILITAS VALIDASI INPUT
// Menerima input bilangan bulat dalam rentang tertentu dan memvalidasinya
// ==========================================
int ValidasiInput(int batasBawah, int batasAtas, char messageInput[])
{
    int pilihan;
    do
    {
        printf("%s", messageInput);
        if (scanf("%d", &pilihan) != 1)
        {
            printf("[PERINGATAN] Input tidak valid! Masukkan angka %d sampai %d.\n\n", batasBawah, batasAtas);
            BersihkanBuffer();
            pilihan = batasBawah - 1;
        }
        else
        {
            BersihkanBuffer();
            if (pilihan < batasBawah || pilihan > batasAtas)
            {
                printf("[PERINGATAN] Pilihan tidak tersedia! Masukkan angka %d sampai %d.\n\n", batasBawah, batasAtas);
            }
        }

    } while (pilihan < batasBawah || pilihan > batasAtas);

    return pilihan;
}

// ==========================================
// PROCEDURE UTILITAS MEMBERSIHKAN BUFFER
// Membersihkan sisa karakter pada stdin
// ==========================================
void BersihkanBuffer()
{
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF)
        ;
}

// ==========================================
// PROCEDURE UTILITAS MEMBERSIHKAN LAYAR
// Membersihkan terminal dari command sebelumnya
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
// Menahan layar agar pengguna dapat membaca output sebelum kembali ke menu
// ==========================================
void JedaLayar()
{
    printf("\nTekan [Enter] untuk melanjutkan...");
    getchar();
}