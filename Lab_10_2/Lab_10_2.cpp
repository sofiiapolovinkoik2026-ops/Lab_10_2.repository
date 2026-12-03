// Програма для обробки списку студентів: введення, виведення таблиці,
// фізичне та індексне сортування і бінарний пошук
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Spec { KN, INF, ME, FI, TN };
string specStr[] = { "KN", "INF", "ME", "FI", "TN" };

struct Student {
    string prizv;
    int kurs;
    Spec spec;
    int fiz, mat, inf;
};

void Create(Student* p, int N);
void Print(Student* p, int N, int* I = nullptr);
bool Less(Student a, Student b);
void Sort(Student* p, int N);
int* IndexSort(Student* p, int N);
int BinSearch(Student* p, int N, string prizv, Spec spec, int inf);

int main() {
    int N, menu;
    cout << "N: "; cin >> N;
    Student* p = new Student[N];

    do {
        cout << "\n1-Input 2-Print 3-Sort 4-IndexSort 5-Search 0-Exit: ";
        cin >> menu;
        if (menu == 1) Create(p, N);
        else if (menu == 2) Print(p, N);
        else if (menu == 3) Sort(p, N);
        else if (menu == 4) { int* I = IndexSort(p, N); Print(p, N, I); delete[] I; }
        else if (menu == 5) {
            int s, inf; string prizv;
            cout << "Spec(0-4) Inf Surname: "; cin >> s >> inf >> prizv;
            cout << "Index: " << BinSearch(p, N, prizv, (Spec)s, inf) << endl;
        }
    } while (menu != 0);

    delete[] p;
    return 0;
}

void Create(Student* p, int N) {
    int s;
    for (int i = 0; i < N; i++) {
        cout << "Surname Kurs Spec(0-4) Fiz Mat Inf: ";
        cin >> p[i].prizv >> p[i].kurs >> s >> p[i].fiz >> p[i].mat >> p[i].inf;
        p[i].spec = (Spec)s;
    }
}

void Print(Student* p, int N, int* I) {
    cout << "------------------------------------------------\n";
    cout << "| N |   Surname   | Kurs | Spec | Fiz | Mat | Inf |\n";
    cout << "------------------------------------------------\n";
    for (int i = 0; i < N; i++) {
        int k = I ? I[i] : i;
        cout << "| " << i + 1 << " | " << setw(11) << left << p[k].prizv
            << " | " << setw(4) << p[k].kurs << " | " << setw(4) << specStr[p[k].spec]
            << " | " << setw(3) << p[k].fiz << " | " << setw(3) << p[k].mat
            << " | " << setw(3) << p[k].inf << " |\n";
    }
    cout << "------------------------------------------------\n";
}

bool Less(Student a, Student b) {
    if (a.inf != b.inf) return a.inf < b.inf;
    if (specStr[a.spec] != specStr[b.spec]) return specStr[a.spec] < specStr[b.spec];
    return a.prizv < b.prizv;
}

void Sort(Student* p, int N) {
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (Less(p[j + 1], p[j])) swap(p[j], p[j + 1]);
}

int* IndexSort(Student* p, int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (Less(p[I[j + 1]], p[I[j]])) swap(I[j], I[j + 1]);
    return I;
}

int BinSearch(Student* p, int N, string prizv, Spec spec, int inf) {
    Student target = { prizv, 0, spec, 0, 0, inf };
    int L = 0, R = N - 1;
    while (L <= R) {
        int m = (L + R) / 2;
        if (p[m].inf == inf && p[m].spec == spec && p[m].prizv == prizv) return m;
        if (Less(p[m], target)) L = m + 1;
        else R = m - 1;
    }
    return -1;
}