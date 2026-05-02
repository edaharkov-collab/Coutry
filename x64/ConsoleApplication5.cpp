#include <iostream>
#include <string>
#include <windows.h>
#include <vector>
#include <algorithm>

using namespace std;

class Сountry {
protected:
    string period;
    int rulersCount;
    string ideology;
    vector<int> rulingYears;

public:
    Сountry(string p, int count, string ideol)
        : period(p), rulersCount(count), ideology(ideol) {
    }

    virtual void showInfo() {
        cout << "Период: " << period << " | Правителей: " << rulersCount
            << " | Идеология: " << ideology << endl;
        if (!rulingYears.empty()) {
            cout << "Годы правления: ";
            for (int year : rulingYears) {
                cout << year << " ";
            }
            cout << endl;
        }
    }

    void addRulingYears(vector<int> years) {
        rulingYears = years;
    }

    void sortRulingYears() {
        sort(rulingYears.begin(), rulingYears.end());
        cout << "Годы правления (по возрастанию): ";
        for (int year : rulingYears) {
            cout << year << " ";
        }
        cout << endl;
    }

    void compareRulingYears(Сountry* other) {
        cout << "\nСравнение годов правления:" << endl;

        vector<int> years1 = rulingYears;
        vector<int> years2 = other->rulingYears;

        sort(years1.begin(), years1.end());
        sort(years2.begin(), years2.end());

        cout << period << ": ";
        for (int y : years1) cout << y << " ";
        cout << endl;

        cout << other->period << ": ";
        for (int y : years2) cout << y << " ";
        cout << endl;

        if (!years1.empty() && !years2.empty()) {
            if (years1[0] < years2[0])
                cout << "Минимальный год в " << period << " (" << years1[0] << ") < " << other->period << " (" << years2[0] << ")" << endl;
            else if (years1[0] > years2[0])
                cout << "Минимальный год в " << period << " (" << years1[0] << ") > " << other->period << " (" << years2[0] << ")" << endl;
            else
                cout << "Минимальные годы равны (" << years1[0] << ")" << endl;

            int max1 = years1.back();
            int max2 = years2.back();

            if (max1 > max2)
                cout << "Максимальный год в " << period << " (" << max1 << ") > " << other->period << " (" << max2 << ")" << endl;
            else if (max1 < max2)
                cout << "Максимальный год в " << period << " (" << max1 << ") < " << other->period << " (" << max2 << ")" << endl;
            else
                cout << "Максимальные годы равны (" << max1 << ")" << endl;
        }
    }
};

class SSSR : public Сountry {
public:
    SSSR(string p, int count) : Сountry(p, count, "марксизм-ленинизм") {}
};

class Russia : public Сountry {
public:
    Russia(string p, int count) : Сountry(p, count, "Суверенная страна. Традиционное общество. Социальное государство") {}
};

class RussianEmpire : public Сountry {
public:
    RussianEmpire(string p, int count) : Сountry(p, count, "Православие, Самодержавие, Народность") {}
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    SSSR ussr("1922-1991", 8);
    Russia russia("1991-н.в.", 4);
    RussianEmpire empire("1721-1917", 14);

    ussr.addRulingYears({ 1922, 1924, 1953, 1964, 1982, 1984, 1985, 1991 });
    russia.addRulingYears({ 1991, 1999, 2008, 2012 });
    empire.addRulingYears({ 1721, 1725, 1727, 1730, 1740, 1741, 1761, 1762, 1796, 1801, 1825, 1855, 1881, 1894 });

    cout << "=== СССР ===" << endl;
    ussr.showInfo();
    ussr.sortRulingYears();

    cout << "\n=== Россия ===" << endl;
    russia.showInfo();
    russia.sortRulingYears();

    cout << "\n=== Российская Империя ===" << endl;
    empire.showInfo();
    empire.sortRulingYears();

    cout << "\n=== Сравнение годов правления ===" << endl;
    ussr.compareRulingYears(&russia);
    empire.compareRulingYears(&ussr);
    russia.compareRulingYears(&empire);

    return 0;
}