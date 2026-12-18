# Analisis Kompleksitas Algoritma — Faktorial Urutan Penendang Adu Penalti

Repositori Tugas Besar Mata Kuliah **Analisis Kompleksitas Algoritma (CII2C2)**, Program Studi S1 Teknik Informatika, Fakultas Informatika, Telkom University Purwokerto (Kelas `S1IF-13-01 [DCA]`).

## Anggota Kelompok
1. **Yudwitama Ahlan Putra Hayuning Bawana** (`109082530016`)
2. **Muhammad Farrel Argiyanto** (`109082500018`)
3. **Mukhammad Ari Trianirto** (`109082530027`)

## Topik Studi Kasus
Menghitung banyaknya kemungkinan urutan penendang pada adu penalti dari sejumlah kecil pemain (`n!`), dengan skala jumlah pemain dari sumber **FIFA / EA FC 26 Player Stats Dataset** (`FC26_20250921.csv`), menggunakan algoritma **Faktorial versi Iteratif dan Rekursif**.

- **Kompleksitas Waktu**: Kedua algoritma memiliki operasi dasar perkalian sebanyak $C(n) = n \in \Theta(n)$.
- **Kompleksitas Ruang**: Iteratif $O(1)$ (*auxiliary space*), sedangkan Rekursif $O(n)$ karena alokasi *activation record* pada *call stack*.

## Struktur Repositori
```text
aka-penalty-factorial/
├── index.html                        # Antarmuka web (HTML, Tailwind CSS, JavaScript, Chart.js)
├── backend/
│   ├── factorial_engine.cpp          # Backend C++17 (Iteratif, Rekursif, std::chrono benchmark)
│   └── benchmark_results.json        # Hasil pengukuran nyata dari g++ -O2
├── data/
│   └── FC26_20250921_sample100.csv   # Sampel 100 penendang penalti terbaik FC26
└── README.md
```

> **Catatan Dataset Penuh**: Letakkan file asli `FC26_20250921.csv` (11 MB, 18.405 pemain) di folder root repositori (sejajar dengan `index.html`). Saat di-hosting di GitHub Pages, website otomatis mendeteksi dan mengunduh file penuh tersebut ketika tombol **Unduh CSV** ditekan.

## Menjalankan Backend C++17 (Windows 11 PowerShell)
Pastikan compiler `g++` (MinGW-w64 / MSYS2) sudah terpasang:

```powershell
g++ -O2 -std=c++17 .\backend\factorial_engine.cpp -o .\backend\factorial_engine.exe
.\backend\factorial_engine.exe .\FC26_20250921.csv .\backend\benchmark_results.json
```

## Hosting Gratis via GitHub Pages (Windows 11 PowerShell)
1. Buat repositori baru di GitHub (misalnya `aka-penalty-factorial`, visibilitas **Public**).
2. Salin file `FC26_20250921.csv` ke folder root proyek ini.
3. Jalankan perintah berikut di PowerShell dari dalam folder proyek:

```powershell
git init
git add .
git commit -m "Initial commit: Website & Backend C++ Tugas Besar AKA"
git branch -M main
git remote add origin https://github.com/<username-github>/aka-penalty-factorial.git
git push -u origin main
```

4. Di GitHub, buka **Settings → Pages → Build and deployment → Source: Deploy from a branch**, pilih branch `main` dan folder `/ (root)`, lalu klik **Save**.
5. Tunggu ~1 menit hingga tautan `https://<username-github>.github.io/aka-penalty-factorial/` aktif dan siap dibagikan ke dosen pengampu.
