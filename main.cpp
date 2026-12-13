#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <cstdlib> // Untuk system() memanggil Python otomatis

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

    ofstream csvOut("hasil_benchmark.csv");
    csvOut << "N,ShellSort_ms,QuickSort_ms,Shell_Comp,Quick_Comp\n";

    double finalTimeShell = 0, finalTimeQuick = 0;
    long long finalCompShell = 0, finalCompQuick = 0;

    for (int currentN : checkpoints) {
        vector<houseData> subset(allDataset.begin(), allDataset.begin() + currentN);

        vector<houseData> dataShell = subset;
        long long compShell = 0;
        double timeShell = runAndMeasure(shellStrategy, dataShell, compShell, isAscending);

        vector<houseData> dataQuick = subset;
        long long compQuick = 0;
        double timeQuick = runAndMeasure(quickStrategy, dataQuick, compQuick, isAscending);

        csvOut << currentN << "," << timeShell << "," << timeQuick << "," << compShell << "," << compQuick << "\n";

        if (currentN == n) {
            finalTimeShell = timeShell;
            finalTimeQuick = timeQuick;
            finalCompShell = compShell;
            finalCompQuick = compQuick;
        }
    }
    csvOut.close();

    // Tampilkan hasil benchmark sesuai N yang dimasukkan user (tanpa print dataset)
    cout << "\n======================================================\n";
    cout << " HASIL BENCHMARK (N = " << n << " | " << (isAscending ? "Ascending" : "Descending") << ")\n";
    cout << "======================================================\n";
    cout << fixed << setprecision(4);
    cout << "1. " << shellStrategy->getName() << "\n"
         << "   - Waktu Eksekusi : " << finalTimeShell << " ms\n"
         << "   - Perbandingan   : " << finalCompShell << " kali\n";
    cout << "2. " << quickStrategy->getName() << "\n"
         << "   - Waktu Eksekusi : " << finalTimeQuick << " ms\n"
         << "   - Perbandingan   : " << finalCompQuick << " kali\n";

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