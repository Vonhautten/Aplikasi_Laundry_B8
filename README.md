# Crazy Killer Laundry (Laundry Management System)

Program **Crazy Killer Laundry** merupakan aplikasi berbasis bahasa C yang dirancang untuk mengelola transaksi laundry secara terstruktur. Program ini menerapkan konsep pemrograman modular, array of struct, pengolahan data, perhitungan biaya dengan fitur interaktif **Gacha Diskon Tambahan**, peringkat pelanggan (**Leaderboard**), serta manipulasi file untuk menyimpan dan membaca data transaksi.

## Fitur Utama

### 1. Pencatatan Transaksi (Input Data)

Pengguna dapat menambahkan transaksi laundry baru melalui menu **Input Transaksi**.

Setiap transaksi akan mendapatkan ID unik yang dibuat secara otomatis dengan format `L001`, `L002`, `L003`, dan seterusnya (kapasitas maksimal `MAX_TRANSAKSI = 300`).

**Data transaksi yang dimasukkan meliputi:**

| Data | Ketentuan Validasi |
| --- | --- |
| Nama Pelanggan | Tidak boleh kosong, tidak boleh mengandung angka, dan tidak boleh mengandung karakter \` |
| Nomor Telepon | Tidak boleh kosong dan tidak boleh mengandung karakter \` |
| Jenis Layanan | Harus memilih `1`, `2`, atau `3` |
| Berat Cucian | Harus berupa angka lebih besar dari `0` kg |

**Ketentuan proses:**

* Jika seluruh data valid, program akan mengarahkan pengguna ke layar **Gacha Diskon Tambahan**, menghitung total biaya, menambahkan transaksi ke dalam array `data[]`, lalu langsung menyimpannya ke file `data_laundry.txt`.
* Jika terdapat data yang tidak valid, program akan menampilkan pesan peringatan dan meminta pengguna memasukkan data kembali.

### 2. Gacha Diskon Tambahan

Setelah data input transaksi dinyatakan valid, setiap pelanggan berkesempatan mendapatkan diskon tambahan secara acak dengan menekan tombol `[Enter]` pada layar undian.

| Angka Undian | Hasil | Bobot Peluang |
| --- | --- | ---: |
| `0` | Zonk (`0%`) | 50% |
| `1` | Diskon tambahan `5%` | 25% |
| `2` | Diskon tambahan `10%` | 15% |
| `3` | Diskon tambahan `15%` | 10% |

### 3. Perhitungan Biaya Laundry

Biaya laundry dihitung berdasarkan jenis layanan, berat cucian, diskon berat, dan hasil gacha diskon tambahan.

**Daftar Jenis Layanan**

| No. | Jenis Layanan | Tarif per Kg |
| --- | --- | ---: |
| 1 | Cuci Kering | Rp5.000 |
| 2 | Cuci Setrika | Rp7.000 |
| 3 | Express | Rp10.000 |

**Ketentuan Diskon**

1. **Diskon Berat:** Pelanggan mendapatkan diskon sebesar **10%** apabila berat cucian lebih dari **5 kg**.
2. **Diskon Gacha:** Pelanggan berkesempatan mendapatkan diskon tambahan **0%**, **5%**, **10%**, atau **15%** yang dihitung dari **total biaya setelah diskon berat**.

**Rumus perhitungan:**

* `Biaya Awal = Berat Cucian × Tarif Layanan`
* Jika `Berat Cucian > 5 kg`:
  * `Diskon Berat = Biaya Awal × 10%`
  * `Total Sementara = Biaya Awal − Diskon Berat`
* Jika `Berat Cucian ≤ 5 kg`:
  * `Diskon Berat = 0`
  * `Total Sementara = Biaya Awal`
* `Diskon Gacha = Total Sementara × Persentase Gacha`
* `Total Potongan Diskon = Diskon Berat + Diskon Gacha`
* `Total Bayar = Total Sementara − Diskon Gacha`

**Contoh Perhitungan:**

Pelanggan menggunakan layanan **Cuci Kering** dengan berat cucian **6 kg** dan mendapatkan angka gacha **`2` (10%)**.

* Biaya Awal = `6 × Rp5.000` = `Rp30.000`
* Diskon Berat = `10% × Rp30.000` = `Rp3.000`
* Total Sementara = `Rp30.000 − Rp3.000` = `Rp27.000`
* Diskon Gacha = `10% × Rp27.000` = `Rp2.700`
* Total Bayar = `Rp27.000 − Rp2.700` = **Rp24.300**

### 4. Rekapitulasi Laundry

Program menyediakan proses rekapitulasi untuk mengetahui ringkasan keseluruhan transaksi laundry.

Informasi yang dihitung meliputi:

1. **Jumlah Total Transaksi** — menghitung seluruh transaksi yang tersimpan.
2. **Total Berat Cucian** — menjumlahkan berat cucian dari seluruh transaksi (kg).
3. **Jumlah Transaksi Dengan Diskon** — menghitung banyaknya transaksi yang memperoleh potongan diskon (`potonganDiskon > 0`, baik dari diskon berat maupun gacha).
4. **Total Pendapatan Bersih** — menjumlahkan seluruh biaya akhir transaksi setelah diskon.

Rumus perhitungan total pendapatan:

`TotalPendapatanBersih = TotalBiaya1 + TotalBiaya2 + ... + TotalBiayaN`

### 5. Menampilkan Data Laundry

Program menyediakan sub-menu untuk menampilkan informasi transaksi dan laporan laundry:

1. **Cetak Seluruh Transaksi** — menampilkan seluruh riwayat transaksi dalam bentuk tabel.
2. **Filter Transaksi Berdasarkan Jenis Layanan** — menyaring dan menampilkan transaksi berdasarkan kategori **Cuci Kering**, **Cuci Setrika**, atau **Express**.
3. **Cetak Rekapitulasi Transaksi** — menampilkan ringkasan statistik transaksi dan pendapatan bersih.
4. **Kembali ke Menu Utama** — keluar dari sub-menu laporan kembali ke menu utama.

### 6. Leaderboard Pelanggan Setia

Program mengelompokkan seluruh riwayat transaksi berdasarkan kesamaan **Nama Pelanggan** dan **Nomor Telepon**, kemudian mengakumulasi:

* Frekuensi transaksi (`jumlahTransaksi`)
* Total berat cucian (`totalBerat`)
* Total biaya belanja (`totalBelanja`)

Daftar pelanggan diurutkan secara menurun (*descending*) berdasarkan **`totalBelanja`** menggunakan metode **Bubble Sort**. Tiga peringkat teratas ditampilkan dengan label podium:

* `1 GOLD`
* `2 SILVER`
* `3 BRONZE`

### 7. Manipulasi File (File Handling)

Program menggunakan file eksternal `data_laundry.txt` sebagai media penyimpanan agar data transaksi tetap tersedia meskipun aplikasi ditutup.

**A. Penyimpanan Data ke File**

Seluruh transaksi laundry disimpan ke dalam file teks `data_laundry.txt` dengan baris header pada baris pertama dan pemisah karakter pipe (`|`).

Format penyimpanan:

`ID|Nama|NomorTelepon|JenisLayanan|Berat|TotalBiaya`

Contoh isi file:

```text
ID|Nama|NomorTelepon|JenisLayanan|Berat|TotalBiaya
L001|Andi Septiawan|081321558777|Cuci Kering|3.00|15000
L002|Budi Rahmawan|081234567890|Cuci Setrika|4.00|28000
L003|Citra Lestari|085257668123|Express|2.00|20000
L004|Dinda Fauziah|081321324861|Cuci Kering|6.00|27000
L005|Eko Darmawan|086784465001|Cuci Setrika|2.00|14000
```

**B. Pembacaan Data dari File**

* Saat program dijalankan, `CekFile()` memeriksa keberadaan `data_laundry.txt`.
* Jika file belum tersedia, `BuatFile()` akan membuat file baru secara otomatis beserta baris header.
* `BacaFile()` memuat seluruh data transaksi ke dalam array `data[]`, melewati baris header (atau melakukan `rewind` jika file lama tidak memiliki header), serta menghitung ulang `potonganDiskon` agar data rekapitulasi tetap akurat.

### 8. Program Utama (Main Program)

Program utama berfungsi sebagai pengendali seluruh modul pengelolaan aplikasi laundry dengan sistem menu.

**Menu Utama:**

```text
===================================================
                CRAZY KILLER LAUNDRY
===================================================
MENU UTAMA :
1. Input Transaksi
2. Cetak Data Laundry
3. Leaderboard
4. Keluar Program
---------------------------------------------------
Masukkan pilihan menu (1-4) :
```

**Alur Kerja Program:**

1. Program dimulai dan menginisialisasi `MAX_TRANSAKSI = 300`, `NAMA_FILE = "data_laundry.txt"`, serta *seed* angka acak `srand(time(NULL))`.
2. Memanggil `CekFile()`. Jika `data_laundry.txt` belum ada, memanggil `BuatFile()`.
3. Memanggil `BacaFile()` untuk memuat seluruh data transaksi ke dalam array `data[]`.
4. Menampilkan **Menu Utama** dan memvalidasi pilihan `1–4` menggunakan `ValidasiInput()`.
5. Jika memilih **1. Input Transaksi**, program membuat ID otomatis, memvalidasi input, menjalankan **Gacha Diskon Tambahan**, menghitung total biaya, menambahkan data ke array, dan langsung menyimpannya ke file dengan `SimpanFile()`.
6. Jika memilih **2. Cetak Data Laundry**, program menampilkan sub-menu cetak seluruh transaksi, filter layanan, rekapitulasi, atau kembali ke menu utama.
7. Jika memilih **3. Leaderboard**, program menghitung dan menampilkan peringkat pelanggan setia berdasarkan total biaya belanja tertinggi.
8. Jika memilih **4. Keluar Program**, program menampilkan pesan terima kasih dan berhenti.

---

## Konsep Pemrograman yang Diterapkan

* **Modular Programming** — membagi program ke dalam fungsi dan prosedur terpisah (25 modul).
* **Struct & Array** — menyimpan data menggunakan `struct Transaksi`, `struct Rekap`, dan `struct PelangganRank`.
* **Conditional Statement & Looping** — mengatur alur menu, validasi input, filter layanan, dan perhitungan diskon.
* **Sorting & Aggregation** — mengelompokkan transaksi per pelanggan dan mengurutkan leaderboard menggunakan *Bubble Sort*.
* **Randomization** — mengacak hasil gacha diskon berdasarkan bobot peluang menggunakan `rand()` dan `srand(time(NULL))`.
* **File Handling** — membaca dan menulis data transaksi secara otomatis menggunakan `data_laundry.txt`.

## Struktur Data

### 1. `Transaksi`

| Atribut | Tipe Data | Deskripsi |
| --- | --- | --- |
| `id` | `char[10]` | Identitas unik transaksi (`L001`, `L002`, dst.) |
| `nama` | `char[50]` | Nama pelanggan laundry |
| `telepon` | `char[20]` | Nomor telepon pelanggan |
| `layanan` | `char[30]` | Jenis layanan (`Cuci Kering`, `Cuci Setrika`, `Express`) |
| `berat` | `float` | Berat cucian dalam kilogram (`> 0`) |
| `potonganDiskon` | `long` | Total nominal potongan diskon (diskon berat + gacha) |
| `totalBiaya` | `long` | Total pembayaran akhir setelah diskon |

### 2. `Rekap`

| Atribut | Tipe Data | Deskripsi |
| --- | --- | --- |
| `jumlahTransaksi` | `int` | Total banyaknya transaksi yang tercatat |
| `totalBerat` | `float` | Akumulasi berat cucian seluruh transaksi (kg) |
| `jumlahDiskon` | `int` | Banyaknya transaksi yang memperoleh potongan diskon |
| `totalPendapatanBersih` | `long` | Akumulasi total biaya akhir seluruh transaksi (Rp) |

### 3. `PelangganRank`

| Atribut | Tipe Data | Deskripsi |
| --- | --- | --- |
| `nama` | `char[50]` | Nama pelanggan |
| `telepon` | `char[20]` | Nomor telepon pelanggan |
| `jumlahTransaksi` | `int` | Akumulasi frekuensi transaksi pelanggan |
| `totalBerat` | `float` | Akumulasi berat cucian pelanggan (kg) |
| `totalBelanja` | `long` | Akumulasi total biaya belanja pelanggan (dasar pengurutan *Leaderboard*) |

## Tujuan Pengembangan

Program ini dibuat sebagai implementasi mata kuliah **Dasar-Dasar Pemrograman** (Politeknik Negeri Bandung) untuk membangun aplikasi pengelolaan transaksi laundry yang interaktif, terstruktur, dan persisten menggunakan bahasa C.
