#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// Перевірка: чи введено число (а не символ)
void checkValidInput() {
    if (cin.fail()) {
        cin.clear();               // ЗМІНА ЛР4: після помилки введення програма не завершується
        cin.ignore(1000, '\n');
        throw "Incorrect input: a number is expected";
    }
}

// Перевірка: n має бути цілим
void checkIntegerInput() {
    if (cin.peek() == '.' || cin.peek() == ',') {
        cin.ignore(1000, '\n');    // ЗМІНА ЛР4: очищення буфера введення
        throw "Incorrect input: n must be an integer";
    }
}

// Перевірка параметрів a, b, h, n
void checkValidParams(double a, double b, double h, int n) {
    if (h <= 0) {
        throw "Input correct data: h must be greater than 0";
    }
    if (a > b) {
        throw "Input correct data: a must not be greater than b";
    }
    if (n < 2) {
        throw "Input correct data: n must be at least 2";
    }
}

// Обчислення y для заданих x і n
double calculate(double x, int n) {
    double y = 0;
    if (x < 0) {
        y = 1;
        for (int i = 1; i <= n - 1; i++) {
            double s = 0;
            for (int j = 1; j <= n; j++) {
                s = s + i / (j * j - x);
            }
            y = y * s;
        }
    }
    else {
        double s = 0;
        for (int i = 1; i <= n - 1; i++) {
            s = s + i * i * i;
        }
        y = x - s;
    }
    return y;
}

// ЗМІНА ЛР4: формування рядка з результатом
string makeLine(double x, double y) {
    ostringstream out;
    out << "x= " << x << "; y= " << y;
    return out.str();
}

// ЗМІНА ЛР4: запис результатів у файл з іменем, яке вводить користувач
bool saveToFile(string fileName, string text) {
    ofstream fout(fileName.c_str());
    if (!fout) {
        return false;
    }
    fout << text;
    fout.close();
    return true;
}

// ЗМІНА ЛР4: читання файлу та виведення його вмісту на екран
void showFile(string fileName) {
    ifstream fin(fileName.c_str());
    if (!fin) {
        cout << "Error: file not found" << endl;
        return;
    }
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    fin.close();
}

// ЗМІНА ЛР4: розрахунок на проміжку винесено в окрему функцію
void runCalculation() {
    double a, b, h;
    int n;
    cout << "Input a: ";
    cin >> a;
    checkValidInput();
    cout << "Input b: ";
    cin >> b;
    checkValidInput();
    cout << "Input h: ";
    cin >> h;
    checkValidInput();
    cout << "Input n (n>=2): ";
    cin >> n;
    checkValidInput();
    checkIntegerInput();
    checkValidParams(a, b, h, n);

    string report = "";
    double x = a;
    while (x <= b) {
        string line = makeLine(x, calculate(x, n));   // ЗМІНА ЛР4: результат у вигляді рядка
        cout << line << endl;
        report = report + line + "\n";
        x = x + h;
    }

    // ЗМІНА ЛР4: збереження результатів у файл за вибором користувача
    int save;
    cout << "Save results to file? (1 - yes, 0 - no): ";
    cin >> save;
    checkValidInput();
    if (save == 1) {
        string fileName;
        cout << "Input file name: ";
        cin >> fileName;
        if (saveToFile(fileName, report)) {
            cout << "Results saved to " << fileName << endl;
        }
        else {
            cout << "Error: cannot write to file" << endl;
        }
    }
}

int main() {
    int choice = -1;

    // ЗМІНА ЛР4: головне меню, щоб можна було повторювати розрахунок без перезапуску
    while (choice != 0) {
        cout << endl;
        cout << "1 - Calculate y on the interval" << endl;
        cout << "2 - Show saved file" << endl;
        cout << "0 - Exit" << endl;
        cout << "Your choice: ";
        cin >> choice;

        try {
            checkValidInput();
            if (choice == 1) {
                runCalculation();
            }
            else if (choice == 2) {
                string fileName;
                cout << "Input file name: ";
                cin >> fileName;
                showFile(fileName);
            }
            else if (choice != 0) {
                cout << "Error: choose 1, 2 or 0" << endl;
            }
        }
        catch (const char* ex) {
            cout << ex << endl;
            choice = -1;           // ЗМІНА ЛР4: повернення до меню після помилки
        }
        catch (...) {
            cout << "Unknown error" << endl;
            return -2;
        }
    }
    cout << "Program finished successfully!" << endl;
    return 0;
}