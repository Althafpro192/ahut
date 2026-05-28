# ahut
---

# 📦 SmartStock Enterprise - Integrated Warehouse & Supply Chain Optimizer

**SmartStock** adalah aplikasi manajemen gudang dan rantai pasok berbasis konsol (CLI) yang dibangun menggunakan C++. Sistem ini dirancang untuk mengoptimalkan pengelolaan inventaris melalui **analisis prediktif** (EOQ & Reorder Point), **klasifikasi inventaris** (ABC Analysis), dan **manajemen data yang persisten** (CSV & Auto-backup).

Aplikasi ini tidak hanya berfungsi sebagai pencatat stok (CRUD), tetapi juga sebagai alat bantu keputusan bisnis (Business Intelligence) yang membantu gudang meminimalisir biaya penyimpanan dan mencegah kehabisan stok.

---

## ✨ Fitur Utama & Logika Bisnis

### 1. Manajemen Inventaris Cerdas
*   **Data Structure:** Menggunakan **Doubly Linked List** untuk efisiensi penambahan dan penghapusan data secara dinamis.
*   **Algoritma Sorting:** Implementasi **Quick Sort** untuk mengurutkan ribuan data produk berdasarkan ID.
*   **Search & Filter:** Pencarian produk berdasarkan ID, Nama (partial match), Kategori, dan Rentang Harga.
*   **ABC Analysis:** Otomatis mengklasifikasikan barang menjadi Kelas A, B, atau C berdasarkan nilai konsumsi tahunan untuk menentukan prioritas pengawasan.

### 2. Prediksi & Perencanaan Stok
*   **Economic Order Quantity (EOQ):** Menggunakan formula *Wilson* untuk menghitung jumlah pesanan paling optimal agar biaya minim.
*   **Reorder Point Calculation:** Sistem menghitung kapan harus memesan ulang berdasarkan kecepatan penjualan (`Sales Velocity`) dan waktu tunggu pengiriman (`Lead Time`).
*   **Alert System:** Visualisasi status stok (CRITICAL, WARNING, STABLE, OVERSTOCK) dengan indikator warna.

### 3. Supplier & Purchase Order (PO)
*   **Supplier Database:** Manajemen data pemasok dengan metrik performa (Delivery Days & Reliability Score).
*   **Auto-Generate PO:** Membuat file Purchase Order (`.txt`) otomatis dengan rincian biaya, pajak, dan estimasi kedatangan.

### 4. Integritas Data & Sistem
*   **Strict Validation:** Sistem anti-crash dengan validasi input ketat (integer, double, string).
*   **Audit Trail:** Mencatat setiap aktivitas sistem ke file `audit_trail.txt`.
*   **Auto-Backup:** Membuat cadangan data otomatis ke folder `./backups/` dengan timestamp saat aplikasi ditutup.

---

## 🚀 Cara Menjalankan Program

Pastikan Anda memiliki compiler C++ (G++) terinstall di sistem Anda.

### 1. Clone atau Download Source Code
Unduh file `final_project.cpp` ke dalam folder kerja Anda.

### 2. Compile (Kompilasi)
Jalankan perintah berikut di terminal (Linux/Mac) atau Command Prompt (Windows):

```bash
# Compile dengan standar C++11
g++ -std=c++11 -o smartstock final_project.cpp
```

### 3. Jalankan Aplikasi
*   **Linux/Mac:**
    ```bash
    ./smartstock
    ```
*   **Windows:**
    ```cmd
    smartstock.exe
    ```

### 4. Penggunaan
Setelah aplikasi berjalan, ikuti instruksi di menu utama. Gunakan menu **4 (System Utilities)** untuk menyimpan data ke CSV atau memuat data yang sudah ada.

---

## 📂 Struktur File & Penyimpanan Data

Program ini menyimpan data secara **Lokal (Flat File)** di direktori yang sama dengan file executable agar mudah diakses dan dimigrasikan.

| Nama File | Format | Penjelasan Isi Data |
| :--- | :---: | :--- |
| `inventory_data.csv` | CSV | **Data Produk Utama.** Berisi ID, Nama, Kategori, Stok, Harga Beli/Jual, EOQ, Reorder Point, dan Klasifikasi ABC. |
| `suppliers_data.csv` | CSV | **Database Pemasok.** Berisi ID Supplier, Nama, Kontak, Kategori, dan Skor Keandalan. |
| `transactions_data.csv` | CSV | **Riwayat Transaksi.** Log setiap pembelian (Restock) atau penjualan yang terjadi di sistem. |
| `smartstock.cfg` | Text | **Konfigurasi Sistem.** Menyimpan settingan user seperti nama perusahaan, tarif pajak, dan path backup. |
| `audit_trail.txt` | Text | **Log Aktivitas.** Riwayat jejak digital setiap aksi user (Login, Tambah Produk, Hapus, dll) beserta timestamp. |
| `PO_xxxx.txt` | Text | **Surat Pesanan.** File Purchase Order yang di-generate saat user melakukan permintaan ke supplier. |
| `./backups/` | Folder | **Folder Backup Otomatis.** Berisi salinan data CSV yang dibuat otomatis setiap kali program ditutup (Exit). |

### 🔄 Alur Penyimpanan Data (Data Persistence)

1.  **Saat Input Data:** Data disimpan sementara di memori (RAM) menggunakan `Node` (Linked List) dan `Vector`.
2.  **Saat Save (Menu 4.1):** Program akan menulis ulang seluruh isi memori ke dalam file CSV di atas.
3.  **Saat Load (Menu 4.2):** Program membaca file CSV dan mengubahnya kembali menjadi objek Linked List di memori.
4.  **Saat Exit (Menu 0):**
    *   Program otomatis memanggil fungsi `saveAllData()` (jika diaktifkan) untuk memastikan data terakhir tersimpan.
    *   Program menyalin file CSV ke folder `./backups/` dengan format nama `backup_[tanggal]_[waktu].csv`.

---

## 🛠️ Teknologi & Algoritma yang Digunakan

*   **Bahasa:** C++ (C++11 Standard).
*   **Struktur Data:** Doubly Linked List (Produk), Vector (Supplier & Transaksi).
*   **Algoritma:** Quick Sort (Sorting), Linear Search (Pencarian).
*   **Rumus Bisnis:** Wilson EOQ, Pareto (ABC), Reorder Point Formula.
*   **File Handling:** `fstream` (CSV parsing & generation).

---
<img width="288" height="260" alt="image" src="https://github.com/user-attachments/assets/ac548439-da89-4f9b-bdd7-65bcf018fa88" />

## 👨💻 Developer
