#ifndef PERFUME_HPP
#define PERFUME_HPP

#include <iostream>
#include <string>
#include <list>
#include <fstream>

using namespace std;

class Perfume {
private:
    string name, brand;
    double price;
    int volume;
public:
    Perfume() {}
    Perfume(string n, string b, double p, int v) : name(n), brand(b), price(p), volume(v) {}

    string getName() const { 
        return name; 
    }
    string getBrand() const { 
        return brand; 
    }
    double getPrice() const { 
        return price; 
    }
    int getVolume() const { 
        return volume; 
    }

    void setName(string n) { 
        name = n; 
    }
    void setBrand(string b) { 
        brand = b; 
    }
    void setPrice(double p) { 
        price = p; 
    }
    void setVolume(int v) { 
        volume = v; 
    }

    friend ostream& operator<<(ostream& os, const Perfume& p);
    friend istream& operator>>(istream& is, Perfume& p);
};

class PerfumeDB {
private:
    list<Perfume> data;
    string filename;
    void save();
public:
    PerfumeDB(string fname);
    ~PerfumeDB();
    void load();
    void show();
    void add(Perfume p);
    void del(int idx);
    void edit(int idx);
    void search(string brand, double maxPrice);
    Perfume& operator[](int idx);
    int size();
};

#endif