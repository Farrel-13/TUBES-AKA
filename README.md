# Analisis Kompleksitas Algoritma — Faktorial Urutan Penendang Adu Penalti

Repositori Tugas Besar Mata Kuliah **Analisis Kompleksitas Algoritma (CII2C2)**, Program Studi S1 Teknik Informatika, Fakultas Informatika, Telkom University Purwokerto (Kelas `S1IF-13-01 [DCA]`).

## Anggota Kelompok

1. **Yudwitama Ahlan Putra Hayuning Bawana** (`109082530016`)
2. **Muhammad Farrel Argiyanto** (`109082500018`)
3. **Mukhammad Ari Trianirto** (`109082530027`)

## Topik Studi Kasus

Menghitung banyaknya kemungkinan urutan penendang pada adu penalti dari sejumlah kecil pemain (`n!`), dengan skala jumlah pemain dari sumber **FIFA / EA FC 26 Player Stats Dataset** (`FC26_20250921.csv`), menggunakan algoritma **Faktorial versi Iteratif dan Rekursif**.

- **Kompleksitas Waktu**: Kedua algoritma memiliki operasi dasar perkalian sebanyak $C(n) = n \in \Theta(n)$.
- **Kompleksitas Ruang**: Iteratif $O(1)$ (_auxiliary space_), sedangkan Rekursif $O(n)$ karena alokasi _activation record_ pada _call stack_.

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
