#include "perfume.hpp"

int main() {
    PerfumeDB db("perfumes.txt");
    int choice;
    do {
        cout << "\n1.Show 2.Add 3.Del 4.Edit 5.Search 0.Exit\n";
        cin >> choice;
        if (choice == 1) db.show();
        else if (choice == 2) {
            string n,b; double p; int v;
            cout << "Name Brand Price Volume: ";
            cin >> n >> b >> p >> v;
            db.add(Perfume(n,b,p,v));
        }
        else if (choice == 3) {
            db.show();
            int i; cout << "Index: "; cin >> i; db.del(i);
        }
        else if (choice == 4) {
            db.show();
            int i; cout << "Index: "; cin >> i; db.edit(i);
        }
        else if (choice == 5) {
            string b; double m;
            cout << "Brand MaxPrice: "; cin >> b >> m;
            db.search(b,m);
        }
    } while (choice != 0);
    return 0;
}