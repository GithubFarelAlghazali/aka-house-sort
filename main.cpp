#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <cstdlib> // Untuk system() memanggil Python otomatis, exit()
#include <random>   // Untuk menghasilkan data acak (average case)
#include <map>      // Untuk mencari nilai bedrooms terbanyak (worst case Quick Sort)

using namespace std;

struct houseData {
    string id, condition;
    double price;
    double floors;
    int bedrooms;
    double bathrooms;
    int yr_built;
};

// Data ringkas yang benar-benar diurutkan (8 byte). Memindahkan houseData utuh
// (berisi 2 string) jauh lebih mahal, padahal kunci urutnya hanya bedrooms.
struct SortItem {
    int bedrooms;
    int row; // posisi baris asli di dataset
};

// Interface Strategy Pattern
class SortStrategy {
public:
    virtual void sort(vector<SortItem> &data, long long &comparison, bool isAscending) = 0;
    virtual string getName() const = 0;
    virtual ~SortStrategy() = default;
};

// 1. SHELL SORT (ITERATIF - Knuth Gap Sequence, berdasarkan bedrooms)
class ShellSortStrategy : public SortStrategy {
public:
    string getName() const override {
        return "Shell Sort (Iteratif)";
    }

    void sort(vector<SortItem> &data, long long &comparison, bool isAscending) override {
        size_t n = data.size();
        if (n < 2) return;

        size_t gap = 1;
        while (gap < n / 3) {
            gap = 3 * gap + 1;
        }

        for (; gap >= 1; gap /= 3) {
            for (size_t i = gap; i < n; i++) {
                SortItem temp = data[i];
                size_t j = i;
                while (j >= gap) {
                    comparison++;
                    bool shouldStop = isAscending
                        ? (data[j - gap].bedrooms <= temp.bedrooms)
                        : (data[j - gap].bedrooms >= temp.bedrooms);
                    if (shouldStop) break;
                    data[j] = data[j - gap];
                    j -= gap;
                }
                data[j] = temp;
            }
        }
    }
};

// 2. QUICK SORT (REKURSIF - Partisi Lomuto + Middle Pivot, berdasarkan bedrooms)
class QuickSortStrategy : public SortStrategy {
private:
    int partition(vector<SortItem> &data, int low, int high, long long &comparison, bool isAscending) {
        int mid = low + (high - low) / 2;
        swap(data[mid], data[high]);

        int pivot = data[high].bedrooms;
        int i = low - 1;

        for (int j = low; j < high; j++) {
            comparison++;
            bool condition = isAscending
                ? (data[j].bedrooms <= pivot)
                : (data[j].bedrooms >= pivot);
            if (condition) {
                i++;
                swap(data[i], data[j]);
            }
        }
        swap(data[i + 1], data[high]);
        return i + 1;
    }

    void quickSort(vector<SortItem> &data, int low, int high, long long &comparison, bool isAscending) {
        if (low < high) {
            int p = partition(data, low, high, comparison, isAscending);
            quickSort(data, low, p - 1, comparison, isAscending);
            quickSort(data, p + 1, high, comparison, isAscending);
        }
    }

public:
    string getName() const override {
        return "Quick Sort (Rekursif)";
    }

    void sort(vector<SortItem> &data, long long &comparison, bool isAscending) override {
        if (data.size() < 2) return;
        quickSort(data, 0, (int)data.size() - 1, comparison, isAscending);
    }
};

// --- HELPER CSV ---
string cleanField(string s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ')) s.pop_back();
    size_t start = 0;
    while (start < s.size() && s[start] == ' ') start++;
    return s.substr(start);
}

vector<string> splitCsvLine(const string &line) {
    vector<string> cols;
    stringstream ss(line);
    string item;
    while (getline(ss, item, ',')) cols.push_back(cleanField(item));
    return cols;
}

vector<houseData> loadCSV(const string &filename, int maxRows = -1) {
    vector<houseData> houses;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Gagal membuka file: " << filename << endl;
        return houses;
    }

    string line;
    getline(file, line); // Lewati header

    while (getline(file, line)) {
        if (line.empty()) continue;
        if (maxRows != -1 && (int)houses.size() >= maxRows) break;

        vector<string> cols = splitCsvLine(line);
        if (cols.size() < 15) continue;

        try {
            houseData h;
            h.id = cols[0];
            h.price = stod(cols[2]);
            h.bedrooms = stoi(cols[3]);
            h.bathrooms = stod(cols[4]);
            h.floors = stod(cols[7]);
            h.condition = cols[10];
            h.yr_built = stoi(cols[14]);
            houses.push_back(h);
        } catch (...) {}
    }
    file.close();
    return houses;
}

double runAndMeasure(SortStrategy *strategy, vector<SortItem> &data, long long &comparisons, bool isAscending) {
    comparisons = 0;
    auto start = chrono::high_resolution_clock::now();
    strategy->sort(data, comparisons, isAscending);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duration = end - start;
    return duration.count();
}

// ============================================================================
// GENERATOR KASUS UJI (BEST / AVERAGE / WORST CASE)
// Semua generator bekerja untuk SEMUA input N dan SEMUA arah pengurutan,
// karena kasus ditentukan dari susunan data, bukan dari isi file CSV.
// Kunci pengurutan: kolom "bedrooms".
// ============================================================================

// BEST CASE : data sudah terurut sesuai arah yang diminta.
// Shell Sort : elemen berhenti pada langkah pertama -> perbandingan paling sedikit.
// Quick Sort : pivot elemen tengah bekerja paling baik pada data terurut.
vector<SortItem> makeBestCase(const vector<SortItem> &base, bool isAscending) {
    vector<SortItem> v = base;
    long long unused = 0;
    QuickSortStrategy().sort(v, unused, isAscending); // sort buatan sendiri, tidak ikut diukur
    return v;
}

// AVERAGE CASE : data diacak (shuffle) dengan seed tetap agar hasil uji
// selalu reproducible untuk input N yang sama.
vector<SortItem> makeAverageCase(const vector<SortItem> &base, bool isAscending) {
    vector<SortItem> v = base;
    unsigned seed = 123456789u + (unsigned)v.size() * 2654435761u + (isAscending ? 1u : 0u);
    mt19937 rng(seed);
    shuffle(v.begin(), v.end(), rng);
    return v;
}

// WORST CASE SHELL SORT : data terurut dengan urutan TERBALIK (reverse sorted).
// Pada shell sort data terbalik memaksa pemindahan elemen paling jauh sehingga
// jumlah perbandingan mendekati batas kasus terburuknya.
vector<SortItem> makeReverseCase(const vector<SortItem> &base, bool isAscending) {
    vector<SortItem> v = makeBestCase(base, isAscending);
    reverse(v.begin(), v.end());
    return v;
}

// WORST CASE QUICK SORT (partisi Lomuto + pivot elemen tengah):
// seluruh nilai bedrooms dibuat SAMA (modus pada subset).
// Karena semua elemen selalu <= pivot, partisi selalu berakhir di ujung kanan
// sehingga ukuran masalah menyusut hanya 1 elemen -> kompleksitas O(n^2).
// Data "semua nilai sama" juga termasuk data yang sudah terurut, sehingga
// tetap sesuai skenario "worst case saat data sudah/hampir terurut".
vector<SortItem> makeAllEqualCase(const vector<SortItem> &base) {
    vector<SortItem> v = base;
    if (v.empty()) return v;

    map<int, int> freq;
    for (const SortItem &h : v) freq[h.bedrooms]++;

    int mode = v[0].bedrooms, modeCount = -1;
    for (const auto &p : freq) {
        if (p.second > modeCount) {
            modeCount = p.second;
            mode = p.first;
        }
    }

    for (SortItem &h : v) h.bedrooms = mode;
    return v;
}

// Jumlah pengulangan per pengukuran (n <= 1000 sangat cepat, sekali ukur tidak stabil)
const int REPEAT = 50;

double measureAverage(SortStrategy &strategy, const vector<SortItem> &input,
                      long long &comparisons, bool isAscending, int repeat) {
    double total = 0;
    for (int r = 0; r < repeat; r++) {
        vector<SortItem> temp = input; // penyalinan tidak ikut diukur
        total += runAndMeasure(&strategy, temp, comparisons, isAscending);
    }
    return total / repeat;
}

// Baca angka dalam rentang [low, high]; input salah akan ditanya ulang
int readInt(const string &prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) return value;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Masukkan angka " << low << " - " << high << ".\n";
    }
}

vector<SortItem> takeFirst(const vector<houseData> &houses, int n) {
    vector<SortItem> keys;
    keys.reserve(n);
    for (int i = 0; i < n; i++) keys.push_back({houses[i].bedrooms, i});
    return keys;
}

// Fitur utama: urutkan n rumah dengan kedua algoritma sekaligus
void sortHouseList(const vector<houseData> &houses, int n, SortStrategy &shell, SortStrategy &quick, bool isAscending) {
    SortStrategy *strategies[2] = {&shell, &quick};
    vector<SortItem> keys;

    cout << "\nHasil pengurutan " << n << " rumah:\n";
    for (SortStrategy *strategy : strategies) {
        keys = takeFirst(houses, n);
        long long comparisons = 0;
        double timeMs = runAndMeasure(strategy, keys, comparisons, isAscending);
        cout << " " << left << setw(24) << strategy->getName() << "| waktu: " << fixed << setprecision(4)
             << timeMs << " ms | perbandingan: " << comparisons << "\n";
    }

    int shown = min(n, 20);
    cout << "\n" << left << setw(13) << "ID" << right << setw(7) << "Kamar" << setw(13) << "Kamar mandi"
         << setw(10) << "Dibangun" << setw(12) << "Harga" << "\n";
    for (int i = 0; i < shown; i++) {
        const houseData &h = houses[keys[i].row];
        cout << left << setw(13) << h.id << right << setw(7) << h.bedrooms
             << fixed << setprecision(2) << setw(13) << h.bathrooms
             << setw(10) << h.yr_built << setprecision(0) << setw(12) << h.price << "\n";
    }
    cout << "(menampilkan " << shown << " dari " << n << " rumah)\n";
}

// Uji kedua algoritma pada 10 ukuran data sampai maxN untuk best, average, dan worst case
void runBenchmark(const vector<houseData> &houses, int maxN, SortStrategy &shell, SortStrategy &quick, bool isAscending) {
    ofstream csvOut("hasil_benchmark.csv");
    csvOut << "N,"
           << "ShellSort_Best_ms,ShellSort_Avg_ms,ShellSort_Worst_ms,"
           << "QuickSort_Best_ms,QuickSort_Avg_ms,QuickSort_Worst_ms,"
           << "ShellSort_Best_Comp,ShellSort_Avg_Comp,ShellSort_Worst_Comp,"
           << "QuickSort_Best_Comp,QuickSort_Avg_Comp,QuickSort_Worst_Comp\n";

    // Data besar cukup diukur sekali supaya program tidak lama
    int repeat = maxN <= 1000 ? REPEAT : 1;
    cout << "\nWaktu (ms) = rata-rata dari " << repeat << " kali pengukuran\n";
    const char *label[3] = {"Best", "Average", "Worst"};

    for (int step = 1; step <= 10; step++) {
        int n = maxN * step / 10;
        vector<SortItem> subset = takeFirst(houses, n);
        vector<SortItem> best = makeBestCase(subset, isAscending);
        vector<SortItem> average = makeAverageCase(subset, isAscending);
        const vector<SortItem> shellCase[3] = {best, average, makeReverseCase(subset, isAscending)};
        const vector<SortItem> quickCase[3] = {best, average, makeAllEqualCase(subset)};

        double tShell[3], tQuick[3];
        long long cShell[3], cQuick[3];
        for (int k = 0; k < 3; k++) {
            tShell[k] = measureAverage(shell, shellCase[k], cShell[k], isAscending, repeat);
            tQuick[k] = measureAverage(quick, quickCase[k], cQuick[k], isAscending, repeat);
        }

        csvOut << n;
        for (double t : tShell) csvOut << "," << t;
        for (double t : tQuick) csvOut << "," << t;
        for (long long c : cShell) csvOut << "," << c;
        for (long long c : cQuick) csvOut << "," << c;
        csvOut << "\n";

        cout << "\n N = " << n << "\n";
        cout << left << setw(11) << " KASUS" << right << setw(12) << "Shell (ms)" << setw(12) << "Shell Comp"
             << setw(12) << "Quick (ms)" << setw(12) << "Quick Comp" << "\n";
        for (int k = 0; k < 3; k++) {
            cout << left << setw(11) << (string(" ") + label[k]) << right << fixed << setprecision(4)
                 << setw(12) << tShell[k] << setw(12) << cShell[k]
                 << setw(12) << tQuick[k] << setw(12) << cQuick[k] << "\n";
        }
    }
    csvOut.close();

    cout << "\nBest = data terurut, Average = diacak (seed tetap),\n"
         << "Worst = terbalik (Shell) / semua bedrooms sama (Quick)\n";
    cout << "\nMembuka grafik perbandingan...\n";
    if (system("uv run --with pandas --with matplotlib plot_grafik.py") != 0) {
        if (system("python plot_grafik.py") != 0) cout << "Grafik gagal dibuat.\n";
    }
}

int main() {
    vector<houseData> houses = loadCSV("house_prices.csv", -1);
    if (houses.size() < 10) return 1;

    ShellSortStrategy shell;
    QuickSortStrategy quick;

    int n = readInt("Masukkan n [10 - " + to_string(houses.size()) + "]: ", 10, (int)houses.size());
    bool isAscending = readInt("Urutan (1. Ascending, 2. Descending): ", 1, 2) == 1;

    sortHouseList(houses, n, shell, quick, isAscending);
    runBenchmark(houses, n, shell, quick, isAscending);
    return 0;
}