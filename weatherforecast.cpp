#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ========== КЛАС DayForecast ==========
class DayForecast {
private:
int day;
double minT, maxT;
string desc;
public:
DayForecast(int d, double min, double max, string des) : day(d), minT(min), maxT(max), desc(des) {}
int getDay() const { return day; }
double getMin() const { return minT; }
double getMax() const { return maxT; }
string getDesc() const { return desc; }
};

// ========== КЛАС MonthlyForecast ==========
class MonthlyForecast {
private:
vector<DayForecast> days;
string city;
public:
MonthlyForecast(string c) : city(c) {}

void addDay(const DayForecast& d) { days.push_back(d); }
// Вивести таблицю
void printTable() const {
    cout << "\n=== ПРОГНОЗ ПОГОДИ НА ЧЕРВЕНЬ 2026, м. " << city << " ===\n";
    cout << "+------+--------+--------+---------------------+\n";
    cout << "| День | Min °C | Max °C | Опис                |\n";
    cout << "+------+--------+--------+---------------------+\n";
    for (const auto& d : days) {
        cout << "| " << setw(4) << d.getDay() << " | "
             << setw(6) << fixed << setprecision(1) << d.getMin() << " | "
             << setw(6) << d.getMax() << " | "
             << left << setw(19) << d.getDesc() << " |\n";
    }
    cout << "+------+--------+--------+---------------------+\n";
}
// Намалювати ASCII-графік
void drawGraph() const {
    if (days.empty()) return;
    double globalMin = 100, globalMax = -100;
    for (auto& d : days) {
        globalMin = min(globalMin, d.getMin());
        globalMax = max(globalMax, d.getMax());
    }
    const int HEIGHT = 12;
    cout << "\n=== ГРАФІК ТЕМПЕРАТУР (червень 2026, " << city << ") ===\n";
    cout << "█ = максимальна температура, ░ = мінімальна\n\n";
    
    for (int y = HEIGHT-1; y >= 0; --y) {
        double temp = globalMin + (globalMax - globalMin) * y / (HEIGHT-1);
        cout << setw(4) << (int)temp << "°C|";
        for (int i = 0; i < days.size(); ++i) {
            int ymax = (int)((days[i].getMax() - globalMin) / (globalMax - globalMin) * (HEIGHT-1));
            int ymin = (int)((days[i].getMin() - globalMin) / (globalMax - globalMin) * (HEIGHT-1));
            if (y == ymax) cout << "█";
            else if (y == ymin) cout << "░";
            else if (y > ymin && y < ymax) cout << "▒";
            else cout << " ";
        }
        cout << "\n";
    }
    cout << "      ";
    for (int i = 0; i < days.size(); ++i) if ((i+1)%5==0) cout << (i+1); else cout << " ";
    cout << "\n\n";
}
// Збереження у файл
bool saveToFile(const string& fname) const {
    ofstream f(fname);
    if (!f) return false;
    f << city << "\n" << days.size() << "\n";
    for (auto& d : days) {
        f << d.getDay() << " " << d.getMin() << " " << d.getMax() << " " << d.getDesc() << "\n";
    }
    f.close();
    return true;
}
// Завантаження з файлу
bool loadFromFile(const string& fname) {
    ifstream f(fname);
    if (!f) return false;
    string c; int n;
    f >> c >> n;
    city = c;
    days.clear();
    for (int i=0; i<n; ++i) {
        int d; double minT, maxT; string desc;
        f >> d >> minT >> maxT;
        f.ignore(); getline(f, desc);
        days.emplace_back(d, minT, maxT, desc);
    }
    f.close();
    return true;
}

};

// ========== ДОПОМІЖНА ФУНКЦІЯ ДЛЯ ОЧИЩЕННЯ ВВОДУ ==========
void clearInput() {
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ========== ГОЛОВНА ФУНКЦІЯ З МЕНЮ ==========
int main() {
// Реальний прогноз (Дніпро, червень 2026)
double maxTemp[30] = {18,24,22,21,25,26,25,24,25,26,27,28,26,26,26,27,27,27,27,27,26,24,26,23,23,24,27,28,28,27};
double minTemp[30] = {11,14,15,15,16,16,16,16,17,17,18,17,18,18,19,19,19,18,19,19,19,18,17,16,16,18,19,19,19,18};
string weather[30];

for (int i=0; i<30; ++i) {
    if (maxTemp[i] >= 26) weather[i] = "Сонячно";
    else if (maxTemp[i] >= 23) weather[i] = "Мінлива хмарність";
    else if (maxTemp[i] >= 20) weather[i] = "Хмарно";
    else weather[i] = "Невеликий дощ";
}
MonthlyForecast forecast("Дніпро");
for (int i=0; i<30; ++i) {
    forecast.addDay(DayForecast(i+1, minTemp[i], maxTemp[i], weather[i]));
}
int choice;
do {
    cout << "\n═══════════════════════════════════════════════════\n";
    cout << "       🌤️  ПРОГНОЗ ПОГОДИ НА ЧЕРВЕНЬ 2026 (Дніпро)  🌤️\n";
    cout << "═══════════════════════════════════════════════════\n";
    cout << "1. 📊 Показати таблицю прогнозу\n";
    cout << "2. 📈 Показати графік температур\n";
    cout << "3. 💾 Зберегти прогноз у файл (weather.txt)\n";
    cout << "4. 📂 Завантажити прогноз з файлу (weather.txt) та показати\n";
    cout << "0. 🚪 Вихід\n";
    cout << "───────────────────────────────────────────────────────\n";
    cout << "Ваш вибір: ";
    
    if (!(cin >> choice)) {
        clearInput();
        cout << "Помилка! Введіть число від 0 до 4.\n";
        continue;
    }
    
    switch (choice) {
        case 1:
            forecast.printTable();
            break;
        case 2:
            forecast.drawGraph();
            break;
        case 3:
            if (forecast.saveToFile("weather.txt"))
                cout << "[✔] Прогноз збережено у файл 'weather.txt'\n";
            else
                cout << "[✘] Помилка збереження\n";
            break;
        case 4: {
            MonthlyForecast loaded("Завантажено");
            if (loaded.loadFromFile("weather.txt")) {
                cout << "[✔] Прогноз завантажено з файлу. Ось таблиця:\n";
                loaded.printTable();
            } else {
                cout << "[✘] Не вдалося завантажити файл. Спочатку збережіть (пункт 3).\n";
            }
            break;
        }
        case 0:
            cout << "Дякуємо за використання програми! До побачення.\n";
            break;
        default:
            cout << "Некоректний вибір. Введіть 0,1,2,3 або 4.\n";
    }
} while (choice != 0);
return 0;

}
