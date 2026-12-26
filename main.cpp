#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <cstdlib> // Untuk system() memanggil Python otomatis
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

// Interface Strategy Pattern
class SortStrategy {
public:
    virtual void sort(vector<houseData> &data, long long &comparison, bool isAscending) = 0;
    virtual string getName() const = 0;
    virtual ~SortStrategy() = default;
};

// 1. SHELL SORT (ITERATIF - Knuth Gap Sequence, berdasarkan bedrooms)
class ShellSortStrategy : public SortStrategy {
public:
    string getName() const override {
        return "Shell Sort (Iteratif)";
    }

    void sort(vector<houseData> &data, long long &comparison, bool isAscending) override {
        size_t n = data.size();
        if (n < 2) return;

        size_t gap = 1;
        while (gap < n / 3) {
            gap = 3 * gap + 1;
        }

        for (; gap >= 1; gap /= 3) {
            for (size_t i = gap; i < n; i++) {
                houseData temp = data[i];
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
    int partition(vector<houseData> &data, int low, int high, long long &comparison, bool isAscending) {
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

    void quickSort(vector<houseData> &data, int low, int high, long long &comparison, bool isAscending) {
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

    void sort(vector<houseData> &data, long long &comparison, bool isAscending) override {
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

double runAndMeasure(SortStrategy *strategy, vector<houseData> &data, long long &comparisons, bool isAscending) {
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

bool bedroomFirst(const houseData &a, const houseData &b, bool isAscending) {
    return isAscending ? a.bedrooms < b.bedrooms : a.bedrooms > b.bedrooms;
}

// BEST CASE : data sudah terurut sesuai arah yang diminta.
// Shell Sort : elemen berhenti pada langkah pertama -> perbandingan paling sedikit.
// Quick Sort : pivot elemen tengah bekerja paling baik pada data terurut.
vector<houseData> makeBestCase(const vector<houseData> &base, bool isAscending) {
    vector<houseData> v = base;
    sort(v.begin(), v.end(), [isAscending](const houseData &a, const houseData &b) {
        return bedroomFirst(a, b, isAscending);
    });
    return v;
}

// AVERAGE CASE : data diacak (shuffle) dengan seed tetap agar hasil uji
// selalu reproducible untuk input N yang sama.
vector<houseData> makeAverageCase(const vector<houseData> &base, bool isAscending) {
    vector<houseData> v = base;
    unsigned seed = 123456789u + (unsigned)v.size() * 2654435761u + (isAscending ? 1u : 0u);
    mt19937 rng(seed);
    shuffle(v.begin(), v.end(), rng);
    return v;
}

// WORST CASE SHELL SORT : data terurut dengan urutan TERBALIK (reverse sorted).
// Pada shell sort data terbalik memaksa pemindahan elemen paling jauh sehingga
// jumlah perbandingan mendekati batas kasus terburuknya.
vector<houseData> makeReverseCase(const vector<houseData> &base, bool isAscending) {
    vector<houseData> v = makeBestCase(base, isAscending);
    reverse(v.begin(), v.end());
    return v;
}

// WORST CASE QUICK SORT (partisi Lomuto + pivot elemen tengah):
// seluruh nilai bedrooms dibuat SAMA (modus pada subset).
// Karena semua elemen selalu <= pivot, partisi selalu berakhir di ujung kanan
// sehingga ukuran masalah menyusut hanya 1 elemen -> kompleksitas O(n^2).
// Data "semua nilai sama" juga termasuk data yang sudah terurut, sehingga
// tetap sesuai skenario "worst case saat data sudah/hampir terurut".
vector<houseData> makeAllEqualCase(const vector<houseData> &base) {
    vector<houseData> v = base;
    if (v.empty()) return v;

    map<int, int> freq;
    for (const houseData &h : v) freq[h.bedrooms]++;

    int mode = v[0].bedrooms, modeCount = -1;
    for (const auto &p : freq) {
        if (p.second > modeCount) {
            modeCount = p.second;
            mode = p.first;
        }
    }

    for (houseData &h : v) h.bedrooms = mode;
    return v;
}

int main() {
    // Load seluruh dataset (21.613 baris) sekali di awal agar cepat dipotong sesuai input N
    vector<houseData> allDataset = loadCSV("house_prices.csv", -1);
    if (allDataset.empty()) return 1;

    int n;
    int orderChoice;

    cout << "======================================================\n";
    cout << "   BENCHMARK ALGORITMA SORTING (BASED ON BEDROOMS)    \n";
    cout << "======================================================\n";
    cout << "Masukkan jumlah input (n) [1 - " << allDataset.size() << "]: ";
    cin >> n;

    if (n < 1 || n > (int)allDataset.size()) {
        cout << "Jumlah input (n) tidak valid! Maksimal data adalah " << allDataset.size() << ".\n";
        return 1;
    }

    cout << "Pilihan sorting:\n";
    cout << "1. Ascending\n";
    cout << "2. Descending\n";
    cout << "Pilih (1/2): ";
    cin >> orderChoice;
    bool isAscending = (orderChoice != 2);

    SortStrategy *shellStrategy = new ShellSortStrategy();
    SortStrategy *quickStrategy = new QuickSortStrategy();

    // Siapkan 5 titik bertahap menuju N (20%, 40%, 60%, 80%, 100% dari N) agar kurva grafik terbentuk
    vector<int> checkpoints;
    for (int step = 1; step <= 5; step++) {
        int sizePoint = max(1, (n * step) / 5);
        if (checkpoints.empty() || checkpoints.back() != sizePoint) {
            checkpoints.push_back(sizePoint);
        }
    }

    // Helper: menjalankan salah satu algoritma pada salinan data (data asli tidak berubah)
    auto runShell = [&](const vector<houseData> &input, double &timeMs, long long &comp) {
        vector<houseData> temp = input;
        timeMs = runAndMeasure(shellStrategy, temp, comp, isAscending);
    };
    auto runQuick = [&](const vector<houseData> &input, double &timeMs, long long &comp) {
        vector<houseData> temp = input;
        timeMs = runAndMeasure(quickStrategy, temp, comp, isAscending);
    };

    // Tabel benchmark: tiap kasus (best/average/worst) punya kolom sendiri
    ofstream csvOut("hasil_benchmark.csv");
    csvOut << "N,"
           << "ShellSort_Best_ms,ShellSort_Avg_ms,ShellSort_Worst_ms,"
           << "QuickSort_Best_ms,QuickSort_Avg_ms,QuickSort_Worst_ms,"
           << "ShellSort_Best_Comp,ShellSort_Avg_Comp,ShellSort_Worst_Comp,"
           << "QuickSort_Best_Comp,QuickSort_Avg_Comp,QuickSort_Worst_Comp\n";

    // Penampung hasil pada N penuh (untuk ditampilkan di tabel benchmark)
    double tShellBest = 0, tShellAvg = 0, tShellWorst = 0;
    double tQuickBest = 0, tQuickAvg = 0, tQuickWorst = 0;
    long long cShellBest = 0, cShellAvg = 0, cShellWorst = 0;
    long long cQuickBest = 0, cQuickAvg = 0, cQuickWorst = 0;

    for (int currentN : checkpoints) {
        vector<houseData> subset(allDataset.begin(), allDataset.begin() + currentN);

        // ===== Susunan data untuk tiap kasus (berlaku untuk SEMUA input N) =====
        vector<houseData> bestCase = makeBestCase(subset, isAscending);       // data sudah terurut
        vector<houseData> avgCase = makeAverageCase(subset, isAscending);     // data diacak (seed tetap)
        vector<houseData> shellWorstCase = makeReverseCase(subset, isAscending); // terbalik -> worst Shell
        vector<houseData> quickWorstCase = makeAllEqualCase(subset);          // semua bedrooms sama -> worst Quick

        double tSB, tSA, tSW, tQB, tQA, tQW;
        long long cSB, cSA, cSW, cQB, cQA, cQW;

        runShell(bestCase, tSB, cSB);
        runShell(avgCase, tSA, cSA);
        runShell(shellWorstCase, tSW, cSW);

        runQuick(bestCase, tQB, cQB);
        runQuick(avgCase, tQA, cQA);
        runQuick(quickWorstCase, tQW, cQW);

        csvOut << currentN << ","
               << tSB << "," << tSA << "," << tSW << ","
               << tQB << "," << tQA << "," << tQW << ","
               << cSB << "," << cSA << "," << cSW << ","
               << cQB << "," << cQA << "," << cQW << "\n";

        if (currentN == n) {
            tShellBest = tSB;  tShellAvg = tSA;  tShellWorst = tSW;
            tQuickBest = tQB;  tQuickAvg = tQA;  tQuickWorst = tQW;
            cShellBest = cSB;  cShellAvg = cSA;  cShellWorst = cSW;
            cQuickBest = cQB;  cQuickAvg = cQA;  cQuickWorst = cQW;
        }
    }
    csvOut.close();

    // Tampilkan tabel benchmark sesuai N yang dimasukkan user (tanpa print dataset)
    cout << "\n======================================================\n";
    cout << " TABEL BENCHMARK (N = " << n << " | " << (isAscending ? "Ascending" : "Descending") << ")\n";
    cout << "======================================================\n";
    cout << fixed << setprecision(4);
    cout << left << setw(11) << " KASUS"
         << right << setw(15) << "Shell (ms)" << setw(14) << "Shell Comp"
         << setw(15) << "Quick (ms)" << setw(14) << "Quick Comp" << "\n";
    cout << " ---------------------------------------------------------------\n";

    auto printRow = [&](const string &label, double tShell, long long cShell, double tQuick, long long cQuick) {
        cout << left << setw(11) << (" " + label)
             << right << setw(15) << tShell << setw(14) << cShell
             << setw(15) << tQuick << setw(14) << cQuick << "\n";
    };
    printRow("Best", tShellBest, cShellBest, tQuickBest, cQuickBest);
    printRow("Average", tShellAvg, cShellAvg, tQuickAvg, cQuickAvg);
    printRow("Worst", tShellWorst, cShellWorst, tQuickWorst, cQuickWorst);

    // Persentase nilai bedrooms yang paling dominan pada dataset (untuk catatan analisis)
    map<int, int> freqAll;
    for (const houseData &h : allDataset) freqAll[h.bedrooms]++;
    int modeAll = allDataset[0].bedrooms, modeCountAll = 0;
    for (const auto &p : freqAll) {
        if (p.second > modeCountAll) {
            modeCountAll = p.second;
            modeAll = p.first;
        }
    }
    double modePct = 100.0 * modeCountAll / allDataset.size();

    cout << "\nKeterangan kasus uji (dihasilkan otomatis dari data asli):\n";
    cout << "  - Best    : data sudah terurut sesuai arah (dipakai Shell & Quick)\n";
    cout << "  - Average : data diacak dengan seed tetap (dipakai Shell & Quick)\n";
    cout << "  - Worst   : Shell = data terurut terbalik\n";
    cout << "              Quick = seluruh nilai bedrooms sama (partisi selalu tidak seimbang)\n";
    cout << "\nCatatan analisis:\n";
    cout << "  Sekitar " << fixed << setprecision(1) << modePct
         << "% baris pada dataset memiliki bedrooms = " << modeAll << " (nilai terbanyak), sehingga:\n";
    cout << setprecision(4);
    cout << "  - susunan terbalik tidak selalu menghasilkan perbandingan terbanyak pada Shell Sort\n";
    cout << "    (elemen berhenti saat bertemu nilai kembar), dan\n";
    cout << "  - data terurut bukan kasus tercepat untuk Quick Sort (pivot tengah jatuh pada nilai\n";
    cout << "    terbanyak sehingga partisi menjadi tidak seimbang).\n";

    delete shellStrategy;
    delete quickStrategy;

    // Panggil script Python secara otomatis agar grafik langsung muncul
    cout << "\nMembuka grafik perbandingan...\n";
    int status = system("uv run --with pandas --with matplotlib plot_grafik.py");
    if (status != 0) {
        // Fallback jika dijalankan di komputer teman yang memakai python standar
        system("python plot_grafik.py");
    }

    return 0;
}