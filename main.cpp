#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct houseData{
    string id, condition;
    double price;
    double floors;
    int bedrooms;
    double bathrooms;
    int yr_built;
};

class SortStrategy{
    public:
        virtual void sort(vector<houseData> &data, long long &comparison) = 0;
        virtual ~SortStrategy() = default;
};

class ShellSortStrategy : public SortStrategy{
    public:
        void sort(vector<houseData> &data, long long& comparison) override{
    size_t n = data.size();

    // gap Knuth: 1, 4, 13, 40, ...
    size_t gap = 1;
    while(gap < n / 3){
        gap = 3 * gap + 1;
    }

    for(; gap >= 1; gap /= 3){
        for(size_t i = gap; i < n; i++){
            houseData temp = data[i];
            size_t j = i;
            while(j >= gap){
                comparison++;
                if(data[j - gap].bedrooms <= temp.bedrooms) break;
                data[j] = data[j - gap];
                j -= gap;
            }
            data[j] = temp;
        }
    }
}
};

class QuickSortStrategy : public SortStrategy{
    private:
        // partisi Lomuto, pivot = elemen terakhir
        int partition(vector<houseData> &data, int low, int high, long long &comparison){
            int pivot = data[high].bedrooms;
            int i = low - 1;
            for(int j = low; j < high; j++){
                comparison++;
                if(data[j].bedrooms <= pivot){
                    i++;
                    swap(data[i], data[j]);
                }
            }
            swap(data[i + 1], data[high]);
            return i + 1;
        }

        // fungsi rekursif quick sort
        void quickSort(vector<houseData> &data, int low, int high, long long &comparison){
            if(low < high){
                int p = partition(data, low, high, comparison);
                quickSort(data, low, p - 1, comparison);
                quickSort(data, p + 1, high, comparison);
            }
        }

    public:
        void sort(vector<houseData> &data, long long& comparison) override{
            if(data.size() < 2) return;
            quickSort(data, 0, (int)data.size() - 1, comparison);
        }
};

// bersihin spasi berlebih atau '\r'
string cleanField(string s){
    while(!s.empty() && (s.back() == '\r' || s.back() == ' ')){
        s.pop_back();
    }
    size_t start = 0;
    while(start < s.size() && s[start] == ' '){
        start++;
    }
    return s.substr(start);
}

// pecah baris csv berdasarkan koma
vector<string> splitCsvLine(const string& line){
    vector<string> cols;
    stringstream ss(line);
    string item;
    while(getline(ss, item, ',')){
        cols.push_back(cleanField(item));
    }
    return cols;
}

vector<houseData> loadCSV(const string& filename){
    vector<houseData> houses;
    ifstream file(filename);

    if(!file.is_open()){
        cerr << "Gagal membuka file : " << filename << endl;
        cerr << "Pastikan file dataset berada di folder yang sama" << endl;
        return houses;
    }

    string line;
    getline(file, line);

    int lineNumber = 1;
    while(getline(file, line)){

        lineNumber++;
        if(line.empty()) continue;

        if(lineNumber == 30){
            break;
        }

        vector<string> cols = splitCsvLine(line);
        if(cols.size() < 21){
            cerr << "Baris ke-" << lineNumber << " dilewati (kolom tidak lengkap )" << endl;
            continue;
        }

        try{
            houseData h;
            h.id = cols[0];
            h.price = stod(cols[2]);
            h.bedrooms = stoi(cols[3]);
            h.bathrooms = stod(cols[4]);
            h.condition = cols[10];
            h.yr_built = stoi(cols[14]);

            houses.push_back(h);
        }catch(const exception& e){
            cerr << "Error parsing pada baris ke-" << lineNumber << " , pesan error : " << e.what() << endl;
        }
    }

    file.close();
    return houses;
}

void printAllHouses(const vector<houseData>& houses){
    cout << left
         << setw(14) << "ID"
         << setw(13) << "Price"
         << setw(10) << "Bedrooms"
         << setw(11) << "Bathrooms"
         << setw(8)  << "Floors"
         << setw(13) << "Condition"
         << setw(10) << "Yr Built" << endl;
    cout << string(79, '-') << endl;

    cout << fixed << setprecision(2);
    for(const auto& h : houses){
        cout << left
         << setw(14) << h.id
         << setw(13) << h.price
         << setw(10) << h.bedrooms
         << setw(11) << h.bathrooms
         << setw(8)  << h.floors
         << setw(13) << h.condition
         << setw(10) << h.condition << endl;
    }

    cout << "\nTotal data berhasil dibaca : " << houses.size() << " baris" << endl;
}

int main()
{
    vector<houseData> dataset = loadCSV("house_prices.csv");

    SortStrategy* strategy = nullptr;

    // contoh implementasi menunya, nnti disesuaiin lagi sama tampilan menunya, tpi overall pemanggilannya kaya gini
    // if (pilihan == 1) {
    //     strategy = new ShellSortStrategy(); // Pakai iteratif
    // } else {
    //     strategy = new QuickSortStrategy(); // Pakai rekursif
    // }

    // // Kode pemanggil & timer <chrono> tidak perlu ditulis dua kali
    // strategy->sort(dataset, comparisons);

    if(!dataset.empty()){
        printAllHouses(dataset);
    }

    return 0;
}