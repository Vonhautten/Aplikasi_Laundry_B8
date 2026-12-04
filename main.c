#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char kode[10];
    char layanan[20];
    char nama[60];
    char nomor[25];
    double berat;
    long biaya;
} Transaksi;

Transaksi laundry[100];

void inputKodeTransaksi(Transaksi *trx);
void inputNama(Transaksi *trx);
void inputJenis(Transaksi *trx);
void inputBerat(Transaksi *trx);
void inputNomor(Transaksi *trx);
void hitungBiaya(Transaksi *trx);

void inputNama(Transaksi *trx) {
    printf("Masukkan Nama: ");
    fgets(trx->nama, sizeof(trx->nama), stdin);
    trx->nama[strcspn(trx->nama, "\n")] = 0;
}