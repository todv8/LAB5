#include <iostream>
#include <iomanip>
#include <fstream>
#include <limits>
#include <string>
#include <cmath>

using namespace std;
using ld = long double;

void checkValidInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw "Неправильні дані (не число).";
    }
}

void checkValidParams(int n) {
    if (n < 1) {
        throw "Неправильні дані, n повинно бути >= 1.";
    }
}

void checkValidStep(ld h, ld a, ld b) {
    if (h == 0.0L) {
        throw "Неправильні дані, крок h не може бути нулем.";
    }
    if ((h > 0.0L && a > b) || (h < 0.0L && a < b)) {
        throw "Неправильні дані, напрямок кроку не відповідає межам a, b.";
    }
}

ld computeY(ld x, int n)
{
    if (x <= 0.0L)
    {
        if (n < 3) {
            return 0.0L;
        }
        ld sum = 0.0L;
        for (int i = 2; i <= n - 1; ++i)
        {
            sum += x / (ld)i;
        }
        return sum;
    }
    else
    {
        if (n < 1) {
            return 0.0L;
        }
        ld outerSum = 0.0L;
        for (int i = 0; i <= n - 1; ++i)
        {
            if (i == 0) {
                continue;
            }
            ld innerSum = 0.0L;
            for (int j = 0; j <= i; ++j)
            {
                innerSum += 1.0L / (((ld)j) + x);
            }
            outerSum += ((ld)i * innerSum);
        }
        return outerSum;
    }
}

int main()
{
    setlocale(LC_ALL, "UKRAINIAN");

    int n;
    ld a, b, h;


    try {
        cout << "Введіть n: ";
        cin >> n;
        checkValidInput();
        checkValidParams(n);

        cout << "Введіть початок проміжку a: ";
        cin >> a;
        checkValidInput();

        cout << "Введіть кінець проміжку b: ";
        cin >> b;
        checkValidInput();

        cout << "Введіть крок h: ";
        cin >> h;
        checkValidInput();
        checkValidStep(h, a, b);


        cout << "Записувати результати у файл? (так/ні або y/n): ";
        string saveChoiceStr;
        cin >> saveChoiceStr;

        bool saveToFile = (
            saveChoiceStr == "так" ||
            saveChoiceStr == "y" ||
            saveChoiceStr == "yes" ||
            saveChoiceStr == "т"
            );

        ofstream fout;
        if (saveToFile)
        {
            string filename;
            cout << "Введіть ім'я файлу (Enter — results.txt): ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, filename);
            if (filename.empty()) filename = "results.txt";

            fout.open(filename);
            if (!fout.is_open())
            {
                throw "Помилка: не вдалося відкрити файл.";
            }
            fout << "x\ty(x)\n";
            cout << "Результати записуються у файл: " << filename << "\n";
        }

        cout << setw(15) << "x" << setw(25) << "y(x)" << "\n";
        cout << "------------------------------------------------\n";

        const ld EPS = fabsl(h) * 1e-12L + 1e-15L;
        long long k = 0;

        while (true)
        {
            ld x = a + (ld)k * h;

            bool outOfBounds = (h > 0.0L) ? (x > b + EPS) : (x < b - EPS);
            if (outOfBounds) break;

            ld y = computeY(x, n);

            cout << fixed << setprecision(10) << setw(15) << (double)x << setw(25) << (double)y << "\n";

            if (saveToFile)
            {
                fout << (double)x << "\t" << (double)y << "\n";
            }

            if (++k > 10000000)
                throw "Перервано: забагато ітерацій (захист)\n";
        }

        cout << "------------------------------------------------\n";
        cout << "Готово.\n";

        if (saveToFile) fout.close();

    }

    catch (const char* msg) {
        cerr << "\n Виключення: " << msg << endl;
        return -1;
    }
    catch (...) {
        cerr << "\n Невідома помилка." << endl;
        return -2;
    }

    return 0;
}