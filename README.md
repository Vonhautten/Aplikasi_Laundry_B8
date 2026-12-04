# Laundry Management System

Program **Laundry Management System** merupakan aplikasi berbasis bahasa C/C++ yang dirancang untuk mengelola transaksi laundry secara terstruktur. Program ini menerapkan konsep pemrograman modular, array, pengolahan data, perhitungan biaya, serta manipulasi file untuk menyimpan dan membaca data transaksi.

## Fitur Utama

### 1. Pencatatan Transaksi (Input Data)

Pengguna dapat menambahkan transaksi laundry baru melalui menu input transaksi.

Setiap transaksi akan mendapatkan ID unik yang dibuat secara otomatis dengan format `L001`, `L002`, `L003`, dan seterusnya.

**Data transaksi yang dimasukkan meliputi:**

| Data | Ketentuan Validasi |
|---|---|
| Nama Pelanggan | Tidak boleh kosong |
| Nomor Telepon | Diinput oleh pengguna |
| Jenis Layanan | Harus memilih 1, 2, atau 3 |
| Berat Cucian | Harus lebih besar dari 0 kg |

**Ketentuan proses:**
- Jika seluruh data valid, transaksi akan ditambahkan ke dalam array data laundry.
- Jika terdapat data yang tidak valid, program akan menampilkan pesan kesalahan dan meminta pengguna memasukkan data kembali.

### 2. Perhitungan Biaya Laundry

Biaya laundry dihitung berdasarkan jenis layanan dan berat cucian yang dimasukkan oleh pengguna.

**Daftar Jenis Layanan**

| No. | Jenis Layanan | Tarif per Kg |
|---|---|---:|
| 1 | Cuci Kering | Rp5.000 |
| 2 | Cuci Setrika | Rp7.000 |
| 3 | Express | Rp10.000 |

**Ketentuan Diskon**

Pelanggan mendapatkan diskon sebesar **10%** apabila berat cucian lebih dari 5 kg.

Rumus perhitungan:

- Biaya Awal = Berat Cucian × Tarif Layanan
- Jika Berat Cucian > 5 kg:

  Total Bayar = Biaya Awal − (Biaya Awal × 10%)

- Jika Berat Cucian ≤ 5 kg:

  Total Bayar = Biaya Awal

**Contoh Perhitungan:**

Pelanggan menggunakan layanan Cuci Kering dengan berat cucian 6 kg.

- Biaya Awal = 6 × Rp5.000 = Rp30.000
- Diskon = 10% × Rp30.000 = Rp3.000
- Total Bayar = Rp30.000 − Rp3.000 = **Rp27.000**

### 3. Rekapitulasi Laundry

Program menyediakan proses rekapitulasi untuk mengetahui ringkasan keseluruhan transaksi laundry.

Informasi yang dihitung meliputi:

1. **Jumlah Transaksi** — menghitung seluruh transaksi yang tersimpan.
2. **Total Berat Cucian** — menjumlahkan berat cucian dari seluruh transaksi.
3. **Jumlah Transaksi Diskon** — menghitung transaksi yang memperoleh diskon.
4. **Total Pendapatan** — menjumlahkan seluruh biaya transaksi setelah diskon.

Rumus perhitungan total pendapatan:

`TotalPendapatan = TotalBiaya1 + TotalBiaya2 + ... + TotalBiayaN`

### 4. Menampilkan Data Laundry

Program menyediakan fitur untuk menampilkan informasi transaksi dan laporan laundry.

Terdapat tiga jenis tampilan yang dapat dipilih:

**A. Menampilkan Seluruh Transaksi**

Menampilkan seluruh data transaksi laundry yang tersimpan.

**B. Menampilkan Transaksi Berdasarkan Jenis Layanan**

Menampilkan transaksi berdasarkan kategori layanan yang dipilih:

- Cuci Kering
- Cuci Setrika
- Express

**C. Menampilkan Rekapitulasi Laundry**

Menampilkan ringkasan data berupa:
- Jumlah transaksi.
- Total berat cucian.
- Jumlah transaksi yang memperoleh diskon.
- Total pendapatan laundry.

Proses penampilan data dan laporan dibuat dalam modul tersendiri, kemudian dipanggil melalui program utama dengan menerapkan pendekatan pemrograman modular.

### 5. Manipulasi File (File Handling)

Program menggunakan file eksternal `data_laundry.txt` sebagai media penyimpanan agar data transaksi tetap tersedia meskipun aplikasi ditutup.

**A. Penyimpanan Data ke File**

Seluruh transaksi laundry akan disimpan ke dalam file teks `data_laundry.txt`.

Format penyimpanan setiap transaksi:

`ID|Nama|NomorTelepon|JenisLayanan|Berat|TotalBiaya`

Contoh isi file:

```text
L001|Andi Septiawan|081321558777|Cuci Kering|3|15000
L002|Budi Rahmawan|081234567890|Cuci Setrika|4|28000
L003|Citra Lestari|085257668123|Express|2|20000
L004|Dinda Fauziah|081321324861|Cuci Kering|6|27000
L005|Eko Darmawan|086784465001|Cuci Setrika|2|14000
```

**B. Pembacaan Data dari File**

Ketika program dijalankan, sistem akan membaca file `data_laundry.txt` dan memuat seluruh transaksi yang tersimpan ke dalam array.

Ketentuan pembacaan data:
- Jika file tersedia, program membaca dan memuat data transaksi.
- Jika file belum tersedia, program akan membuat file baru secara otomatis.
- Data transaksi yang berhasil dibaca dapat digunakan kembali untuk proses pengelolaan laundry.

### 6. Program Utama (Main Program)

Program utama berfungsi sebagai pengendali seluruh modul pengelolaan aplikasi laundry dengan menggunakan sistem menu.

**Menu Utama:**

```text
=================================
       LAUNDRY MANAGEMENT SYSTEM
=================================
1. Input Transaksi
2. Cetak Data Laundry
3. Keluar Program
=================================
Pilih Menu:
```

**Alur Kerja Program:**

1. Program dijalankan dan membaca data transaksi dari file `data_laundry.txt`.
2. Pengguna memilih menu yang tersedia.
3. Jika memilih **Input Transaksi**, pengguna memasukkan data transaksi baru.
4. Program melakukan validasi data yang dimasukkan.
5. Jika data valid, program menghasilkan ID transaksi, menghitung biaya laundry, dan memperbarui rekapitulasi.
6. Transaksi baru ditambahkan ke dalam array dan disimpan ke file eksternal.
7. Jika memilih **Cetak Data Laundry**, program menampilkan pilihan untuk mencetak seluruh transaksi, transaksi berdasarkan jenis layanan, atau rekapitulasi.
8. Jika memilih **Keluar Program**, aplikasi akan dihentikan.

Setiap transaksi yang berhasil ditambahkan akan langsung diproses dan disimpan ke dalam file eksternal agar perubahan data tetap tersimpan.

---

## Konsep Pemrograman yang Diterapkan

Dalam pengembangan program ini, terdapat beberapa konsep dasar pemrograman yang diterapkan:

- **Modular Programming** — membagi program menjadi beberapa fungsi atau prosedur berdasarkan tugasnya.
- **Array** — menyimpan kumpulan data transaksi laundry.
- **Conditional Statement** — melakukan percabangan berdasarkan pilihan menu, jenis layanan, dan ketentuan diskon.
- **Looping** — melakukan pengulangan pada proses input, validasi, dan penampilan data.
- **Function and Procedure** — memisahkan proses pengolahan data ke dalam modul tersendiri.
- **File Handling** — membaca dan menulis data transaksi menggunakan file eksternal.
- **Data Processing** — melakukan perhitungan biaya dan rekapitulasi transaksi.

## Struktur Data Transaksi

Setiap transaksi laundry memiliki atribut sebagai berikut:

| Atribut | Deskripsi |
|---|---|
| ID Transaksi | Identitas unik setiap transaksi |
| Nama Pelanggan | Nama pelanggan laundry |
| Nomor Telepon | Nomor kontak pelanggan |
| Jenis Layanan | Kategori layanan laundry |
| Berat Cucian | Berat cucian dalam kilogram |
| Total Biaya | Total pembayaran setelah perhitungan diskon |

## Tujuan Pengembangan

Program ini dibuat sebagai implementasi materi dasar pemrograman untuk membangun aplikasi pengelolaan transaksi laundry dengan menerapkan konsep modular, pengolahan data menggunakan array, proses perhitungan, serta penyimpanan data melalui file eksternal.
