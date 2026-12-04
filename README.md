Aplikasi Penghitung Biaya Laundry

program Utama

1. pencatatan transaksi(input data)
- Pengguna dapat menambahkan transaksi laundry baru.
- Setiap transaksi diberi ID transaksi unik secara otomatis, misalnya L001, L002, dan seterusnya.
- Data yang dimasukkan dan validasinya : Nama pelanggan(tidak boleh kosong), Nomor Telepon, Jenis Layanan(1,2,3), Berat cucian(lebih besar dari 0)
- berhasil = transaksi ditambahkan ke data laundry
- gagal = program menampilkan pesan kesalahan dan meminta pengguna memasukkan data kembali.


2. perhitungan biaya laundry
- Cuci Kering dengan Biaya = Berat × 5.000
- Cuci Setrika dengan Biaya = Berat × 7.000
- Express dengan Biaya = Berat × 10.000
note : 
Jika berat cucian lebih dari 5 kg, pelanggan mendapatkan diskon sebesar 10%.
Biaya Awal = Berat × Tarif
Jika Berat > 5 → mendapatkan total bayar = Biaya Awal – (Biaya Awal × 10%) Sebaliknya mendapatkan total = Biaya Awal


3. Rekapitulasi Laundry
- menghitung jumlah seluruh transaksi;
- menghitung total berat cucian;
- menghitung jumlah transaksi yang memperoleh diskon; dan
- menghitung total pendapatan laundry.
note :
Total pendapatan dihitung dengan:
TotalPendapatan = TotalBiaya transaksi 1 + TotalBiaya transaksi 2 + ... + TotalBiaya transaksi N


4. Menampilkan Data Laundry
- Program menyediakan pilihan untuk:
1. Menampilkan seluruh transaksi laundry.
2. Menampilkan transaksi berdasarkan jenis layanan tertentu: Cuci Kering, Cuci Setrika, Express
3.Menampilkan rekapitulasi berupa
- Jumlah transaksi
- Total berat cucian
- Jumlah transaksi yang memperoleh diskon
- Total pendapatan
note :
Proses penampilan laporan dibuat dalam modul tersendiri dan dipanggil dari program utama dengan mengikuti pendekatan modular.


5.Manipulasi File
Agar data transaksi tidak hilang, program memiliki fitur penyimpanan data ke file dan pembacaan data dari file
1. Penyimpanan Data ke Dalam File
- Menulis seluruh transaksi ke file teks data_laundry.txt.
- Setiap transaksi disimpan dengan format: ID|Nama|NomorTelepon|JenisLayanan|Berat|TotalBiaya
- Contoh Data:
L001| Andi Septiawan|081321558777|Cuci Kering|3|15000
L002| Budi Rahmawan||Cuci Setrika|4|28000
L003|Citra Lestari|085257668123|Express|2|20000
L004|Dinda Fauziah|081321324861|Cuci Kering|6|27000
L005|Eko Darmawan|086784465001|Cuci Setrika|2|14000

2. Pembacaan Data dari Dalam File
- Saat program dimulai, program membaca file data_laundry.txt.
- Seluruh transaksi yang tersimpan dimuat kembali ke dalam array.
- Jika file belum tersedia, program membuat file baru secara otomatis.


6. Program utama memanggil modul-modul proses pengelolaan aplikasi laundry dengan kerangka program berdasarkan menu. Program utama memiliki menu:
- Input Transaksi
- Cetak Data laundry
- Keluar Program
note:
Setiap kali selesai melakukan input transaksi laundry, aplikasi akan melakukan perhitungan biaya laundry dan rekapitulasi data dan menyimpannya ke data laundry dalam file external.
