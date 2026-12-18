/**
 * Tugas Besar Analisis Kompleksitas Algoritma (CII2C2)
 * Topik: Menghitung Banyaknya Kemungkinan Urutan Penendang pada Adu Penalti
 *        (Faktorial n! — Versi Iteratif vs Rekursif)
 * Dataset: FC26_20250921.csv (FIFA / EA FC 26 Player Stats Dataset)
 *
 * Kelompok:
 *  1. Yudwitama Ahlan Putra Hayuning Bawana (109082530016)
 *  2. Muhammad Farrel Argiyanto             (109082500018)
 *  3. Mukhammad Ari Trianirto               (109082530027)
 *
 * Kompilasi (Windows 11 PowerShell / Linux g++):
 *   g++ -O2 -std=c++17 backend/factorial_engine.cpp -o backend/factorial_engine.exe
 *   .\backend\factorial_engine.exe FC26_20250921.csv
 */

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

// Modulo prima besar agar setiap operasi dasar perkalian tetap O(1)
// sehingga kompleksitas empiris benar-benar mencerminkan Theta(n) sesuai Materi AKA.
constexpr uint64_t MOD_PRIME = 1000000007ULL;

struct Player {
    std::string id;
    std::string short_name;
    std::string positions;
    int overall = 0;
    int penalties = 0;
    std::string club;
    std::string nationality;
};

struct BenchmarkRow {
    int n;
    uint64_t basic_ops;
    std::string exact_or_sci;
    int digit_count;
    double iter_us;
    double rec_us;
    double ratio;
    int trials;
};

// ============================================================================
// 1. ALGORITMA FAKTORIAL ITERATIF
//    Basic operation: perkalian (*) sebanyak n kali -> C(n) = n in Theta(n)
//    Space complexity: O(1) auxiliary space
// ============================================================================
uint64_t factorial_iterative_mod(int n) {
    uint64_t result = 1ULL;
    for (int i = 2; i <= n; ++i) {
        result = (result * static_cast<uint64_t>(i)) % MOD_PRIME;
    }
    return result;
}

uint64_t factorial_iterative_exact(int n) {
    uint64_t result = 1ULL;
    for (int i = 2; i <= n; ++i) {
        result *= static_cast<uint64_t>(i);
    }
    return result;
}

// ============================================================================
// 2. ALGORITMA FAKTORIAL REKURSIF
//    Relasi rekurens: C(0) = 0, C(n) = C(n-1) + 1 -> C(n) = n in Theta(n)
//    Space complexity: O(n) call stack (activation record pada setiap pemanggilan)
//    Catatan: __attribute__((noinline)) mencegah optimasi tail-call/inlining
//    agar perilaku rekursi murni tetap terukur secara jujur.
// ============================================================================
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline))
#endif
uint64_t factorial_recursive_mod(int n) {
    if (n <= 1) {
        return 1ULL;
    }
    return (static_cast<uint64_t>(n) * factorial_recursive_mod(n - 1)) % MOD_PRIME;
}

// Hitung representasi eksak (n <= 20) atau notasi ilmiah & jumlah digit (n > 20)
std::pair<std::string, int> format_factorial_magnitude(int n) {
    if (n <= 20) {
        uint64_t val = factorial_iterative_exact(n);
        std::string s = std::to_string(val);
        return {s, static_cast<int>(s.size())};
    }
    double log10_fact = std::lgamma(static_cast<double>(n) + 1.0) / std::log(10.0);
    int exponent = static_cast<int>(std::floor(log10_fact));
    double mantissa = std::pow(10.0, log10_fact - exponent);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4) << mantissa << " x 10^" << exponent;
    return {oss.str(), exponent + 1};
}

// Parser sederhana baris CSV dengan dukungan tanda kutip ganda
std::vector<std::string> parse_csv_line(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool in_quotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (in_quotes && i + 1 < line.size() && line[i + 1] == '"') {
                field.push_back('"');
                ++i;
            } else {
                in_quotes = !in_quotes;
            }
        } else if (c == ',' && !in_quotes) {
            fields.push_back(field);
            field.clear();
        } else if (c != '\r') {
            field.push_back(c);
        }
    }
    fields.push_back(field);
    return fields;
}

int count_players_in_csv(const std::string& csv_path) {
    std::ifstream file(csv_path);
    if (!file.is_open()) return 0;
    std::string line;
    int count = 0;
    if (std::getline(file, line)) { // skip header
        while (std::getline(file, line)) {
            if (!line.empty()) ++count;
        }
    }
    return count;
}

int main(int argc, char* argv[]) {
    std::string csv_path = (argc >= 2) ? argv[1] : "FC26_20250921.csv";
    std::string json_out = (argc >= 3) ? argv[2] : "benchmark_results.json";

    int total_players = count_players_in_csv(csv_path);

    // Variasi input size beragam: skenario terbaik (n kecil: 1, 2, 3, 5),
    // skenario standar adu penalti (5, 10, 11), menengah (15, 20, 50, 100, 250, 500),
    // hingga skenario beban besar / terburuk (1000, 2000, 3000, 5000, 7500, 10000).
    std::vector<int> input_sizes = {
        1, 2, 3, 5, 8, 10, 11, 15, 20, 50, 100, 250, 500, 1000, 2000, 3000, 5000, 7500, 10000
    };

    volatile uint64_t sink = 0;
    std::vector<BenchmarkRow> results;

    // Warm-up CPU cache
    for (int w = 0; w < 5000; ++w) {
        sink ^= factorial_iterative_mod(100);
        sink ^= factorial_recursive_mod(100);
    }

    for (int n : input_sizes) {
        int trials = (n <= 50) ? 20000 : (n <= 500 ? 5000 : (n <= 2000 ? 1500 : 400));

        // Ukur Iteratif
        auto t0 = Clock::now();
        for (int t = 0; t < trials; ++t) {
            sink ^= factorial_iterative_mod(n);
        }
        auto t1 = Clock::now();
        double iter_us = std::chrono::duration<double, std::micro>(t1 - t0).count() / trials;

        // Ukur Rekursif
        auto t2 = Clock::now();
        for (int t = 0; t < trials; ++t) {
            sink ^= factorial_recursive_mod(n);
        }
        auto t3 = Clock::now();
        double rec_us = std::chrono::duration<double, std::micro>(t3 - t2).count() / trials;

        auto [mag_str, digits] = format_factorial_magnitude(n);
        double ratio = (iter_us > 1e-9) ? (rec_us / iter_us) : 1.0;

        results.push_back({
            n,
            static_cast<uint64_t>(n > 0 ? n : 0),
            mag_str,
            digits,
            iter_us,
            rec_us,
            ratio,
            trials
        });
    }

    // Tampilkan tabel ringkas di terminal
    std::cout << "=== C++17 Benchmark: Faktorial Adu Penalti (Iteratif vs Rekursif) ===\n";
    std::cout << "Dataset: " << csv_path << " (" << total_players << " pemain terbaca)\n";
    std::cout << std::left << std::setw(8) << "n"
              << std::setw(14) << "Iteratif(us)"
              << std::setw(14) << "Rekursif(us)"
              << std::setw(10) << "Rasio"
              << "n!\n";
    for (const auto& r : results) {
        std::cout << std::left << std::setw(8) << r.n
                  << std::fixed << std::setprecision(4)
                  << std::setw(14) << r.iter_us
                  << std::setw(14) << r.rec_us
                  << std::setprecision(2) << std::setw(10) << r.ratio
                  << r.exact_or_sci << "\n";
    }

    // Simpan ke JSON agar dapat dibaca langsung oleh frontend HTML/JS
    std::ofstream jf(json_out);
    jf << "{\n";
    jf << "  \"engine\": \"C++17 (g++ -O2, std::chrono::high_resolution_clock)\",\n";
    jf << "  \"dataset_file\": \"FC26_20250921.csv\",\n";
    jf << "  \"total_players_loaded\": " << total_players << ",\n";
    jf << "  \"benchmarks\": [\n";
    for (size_t i = 0; i < results.size(); ++i) {
        const auto& r = results[i];
        jf << "    {\"n\": " << r.n
           << ", \"basic_ops\": " << r.basic_ops
           << ", \"factorial_display\": \"" << r.exact_or_sci << "\""
           << ", \"digits\": " << r.digit_count
           << ", \"iter_us\": " << std::fixed << std::setprecision(5) << r.iter_us
           << ", \"rec_us\": " << std::fixed << std::setprecision(5) << r.rec_us
           << ", \"ratio\": " << std::fixed << std::setprecision(3) << r.ratio
           << ", \"trials\": " << r.trials << "}"
           << (i + 1 < results.size() ? "," : "") << "\n";
    }
    jf << "  ]\n";
    jf << "}\n";
    jf.close();

    std::cout << "\nHasil benchmark tersimpan di: " << json_out << "\n";
    return 0;
}
