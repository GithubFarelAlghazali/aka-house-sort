# Penjelasan Kode Program

## Overview Tugas

Kode pada repo ini dibuat untuk memenuhi tugas besar mata kuliah Analisis Kompleksitas Algoritma prodi S1 RPL Telkom University Purwokerto. Tujuan utama tugas ini ialah untuk merancang dan menganalisa penggunaan algoritma rekursif dan iteratif dalam pengolahan data. Berikut rincian dari usecase yang diambil oleh kelompok kami:

- **Usecase Dataset :** House Pricing Dataset (King County)
- **Link Dataset :** https://kaggle.com/datasets/alyelbadry/house-pricing-dataset
- **Judul :** Fitur Urutkan Rumah berdasarkan Jumlah kamar (aplikasi listing properti)
- **Kolom yang dipakai :** id, bedrooms, bathrooms, price, floors, yr_built, condition
- **Aloritma Iteratif :** Shell Sort
- **Aloritma Rekursif :** Quick Sort
- **User Story :** "Sebagai agen properti digital, saya ingin mengurutkan daftar rumah berdasarkan jumlah kamar, sehingga saya bisa menyaring rumah sesuai kebutuhan jumlah kamar."
- **Requirement :**
     - Import dataset House Pricing Dataset (King County), ambil minimal kolom bedrooms (jumlah kamar tidur) dan kolom pendukung lain yang relevan (yr_built, bathrooms).
     - Fitur urutkan daftar rumah berdasarkan jumlah kamar, dengan dua mode algoritma yang bisa dipilih pengguna.
     - Algoritma wajib: Shell Sort (iteratif) dan Quick Sort (rekursif).
     - Tampilkan waktu eksekusi (dan jumlah perbandingan, jika relevan) setiap kali pengurutan dijalankan.
     - Kedua algoritma diakses lewat satu interface/kontrak yang sama (Strategy Pattern) agar bisa saling ditukar tanpa mengubah kode pemanggil.
- **Perintah Pengerjaan :**
     1. Implementasikan Shell Sort dan Quick Sort sendiri (dilarang pakai fungsi sort bawaan bahasa pemrograman).
     2. Bangun aplikasi sederhana yang menjalankan fitur di atas, dengan data diambil (sampling/duplikasi bila perlu) dari dataset House Pricing Dataset (King County).
     3. Uji kedua algoritma pada minimal 6 ukuran data (n = 100 s.d. 1000), dengan skenario best case, average case, dan worst case (perhatikan worst case Quick Sort saat data sudah/hampir terurut).
     4. Sajikan hasil pengujian dalam grafik waktu eksekusi vs ukuran data.
     5. Buat mini ADR (Architecture Decision Record): kombinasi mana yang lebih stabil dipakai pada sistem yang datanya terus diperbarui, mempertimbangkan konsistensi performa Shell Sort vs performa rata-rata Quick Sort yang lebih cepat namun berisiko worst case.
