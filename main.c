#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char kode[10];
    char layanan[20];
    char jenis[5];
    char nama[60];
    char nomor[25];
    double berat;
    long biaya;
} Transaksi;

Transaksi laundry[100];
int jumlahTransaksi = 0;

void buatKodeTransaksi(char kodeOut[], int nomorUrut);
void inputNama(char namaOut[]);
void inputJenis(Transaksi *trx);
void inputBerat(Transaksi *trx);
void inputNomor(Transaksi *trx);
void hitungBiaya(Transaksi *trx);

void buatKodeTransaksi(char kodeOut[], int nomorUrut) {
    int ratusan = (nomorUrut / 100) % 10;
    int puluhan = (nomorUrut / 10) % 10;
    int satuan = nomorUrut % 10;

    kodeOut[0] = 'L';
    kodeOut[1] = '0' + ratusan;
    kodeOut[2] = '0' + puluhan;
    kodeOut[3] = '0' + satuan;
    kodeOut[4] = '\0';
}

void inputNama(char namaOut[]) {
    int valid = 0;
    while (valid == 0) {
        printf("Masukkan Nama Pelanggan: ");
        scanf(" %[^\n]", namaOut);

        if (namaOut[0] == '\0') {
            printf("Nama tidak boleh kosong!\n");
        } else {
            valid = 1;
        }
    }
}