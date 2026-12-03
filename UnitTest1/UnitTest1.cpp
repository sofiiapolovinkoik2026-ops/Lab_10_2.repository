#include "pch.h"
#include "CppUnitTest.h"
#include <string>
using namespace std;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Типи та функції з основної програми для перевірки
enum Spec { KN, INF, ME, FI, TN };
string specStr[] = { "KN", "INF", "ME", "FI", "TN" };

struct Student {
    string prizv;
    int kurs;
    Spec spec;
    int fiz, mat, inf;
};

bool Less(Student a, Student b) {
    if (a.inf != b.inf) return a.inf < b.inf;
    if (specStr[a.spec] != specStr[b.spec]) return specStr[a.spec] < specStr[b.spec];
    return a.prizv < b.prizv;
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

namespace UnitTest102
{
    TEST_CLASS(UnitTest102)
    {
    public:
        TEST_METHOD(TestBinSearch)
        {
            // Відсортований масив з 3 студентів за Варіантом 13
            Student p[3] = {
                { "Ivanenko",  1, INF, 4, 4, 3 }, // індекс 0 (inf = 3)
                { "Petrenko",  2, KN,  5, 5, 4 }, // індекс 1 (inf = 4, spec = KN)
                { "Avramenko", 3, TN,  5, 4, 4 }  // індекс 2 (inf = 4, spec = TN)
            };

            // Перевіряємо, що існуючий студент знайдеться на індексі 1
            Assert::AreEqual(1, BinSearch(p, 3, "Petrenko", KN, 4));

            // Перевіряємо, що неіснуючий студент поверне -1
            Assert::AreEqual(-1, BinSearch(p, 3, "Sydorenko", ME, 5));
        }
    };
}