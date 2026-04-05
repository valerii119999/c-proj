#include "perfume.hpp"
#include <sstream>

ostream& operator<<(ostream& os, const Perfume& p) {
    os << p.name << "|" << p.brand << "|" << p.price << "|" << p.volume;
    return os;
}

istream& operator>>(istream& is, Perfume& p) {
    string line;
    if (getline(is, line)) {
        stringstream ss(line);
        getline(ss, p.name, '|');
        getline(ss, p.brand, '|');
        ss >> p.price; ss.ignore();
        ss >> p.volume;
    }
    return is;
}

PerfumeDB::PerfumeDB(string fname) : filename(fname) { load(); }
PerfumeDB::~PerfumeDB() { save(); }

void PerfumeDB::save() {
    ofstream f(filename);
    for (auto& p : data) f << p << "\n";
}

void PerfumeDB::load() {
    data.clear();
    ifstream f(filename);
    if (!f.is_open()) return;
    Perfume p;
    while (f >> p) data.push_back(p);
}

void PerfumeDB::show() {
    int i = 0;
    for (auto& p : data)
        cout << i++ << ". " << p.getName() << " | " << p.getBrand() << " | " << p.getPrice() << " | " << p.getVolume() << "ml\n";
}

void PerfumeDB::add(Perfume p) {
    data.push_back(p);
    save();
}

void PerfumeDB::del(int idx) {
    auto it = data.begin();
    for (int i = 0; i < idx; i++) it++;
    data.erase(it);
    save();
}

void PerfumeDB::edit(int idx) {
    auto it = data.begin();
    for (int i = 0; i < idx; i++) it++;
    Perfume& p = *it;
    string s;
    double d;
    int v;
    cout << "New name (" << p.getName() << "): "; cin >> s; if (!s.empty()) p.setName(s);
    cout << "New brand (" << p.getBrand() << "): "; cin >> s; if (!s.empty()) p.setBrand(s);
    cout << "New price (" << p.getPrice() << "): "; cin >> d; if (d>0) p.setPrice(d);
    cout << "New volume (" << p.getVolume() << "): "; cin >> v; if (v>0) p.setVolume(v);
    save();
}

void PerfumeDB::search(string brand, double maxPrice) {
    for (auto& p : data)
        if (p.getBrand() == brand && p.getPrice() <= maxPrice)
            cout << p.getName() << " | " << p.getPrice() << " | " << p.getVolume() << "ml\n";
}

Perfume& PerfumeDB::operator[](int idx) {
    auto it = data.begin();
    for (int i = 0; i < idx; i++) it++;
    return *it;
}

int PerfumeDB::size() { 
    return data.size(); 
}