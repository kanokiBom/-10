// Вариант 6. Расписание маршрутов электропоездов
//Определить структурный тип, описывающий расписание маршрутов электропоездов
//(название маршрута, пункт отправления, пункт прибытия, время отправления, время
//    прибытия, количество вагонов, тип электропоезда : товарный, пассажирский,
//    ремонтный и др.).Заполнить структурный массив 20 - ю записями.Переписать из
//    исходного массива в другой массив, информацию только о тех грузовых маршрутах,
//    что идут в приморские города.Затем новый массив отсортировать по количеству
//    вагонов.Вывести все данные по конкретному электропоезду.Вывести 3 самых
//    длинных пассажирских поезда.Реализовать функцию изменения данных о
//    маршруте.Реализовать вывод отфильтрованных данных в виде оберточной
//    функции

#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
using namespace std;

ofstream file("output.txt");

enum TrainType {
    PASSENGER,  // пассажирский
    FREIGHT,    // товарный/грузовой
    REPAIR,     // ремонтный
    EXPRESS,    // экспресс
    SUBURBAN    // пригородный
};

struct Time {
    int hours;
    int minutes;
};

struct Route {
    string name;
    string departure;
    string destination;
    Time   departTime;
    Time   arriveTime;
    int    carriageCount;
    TrainType trainType;
};

const int TOTAL = 20;

Route routes[TOTAL] = {
    {"Экспресс-1",   "Москва",          "Сочи",          {8,30},  {18,45}, 12, PASSENGER},
    {"Грузовой-5",   "Екатеринбург",    "Владивосток",   {6,0},   {23,15}, 45, FREIGHT  },
    {"Пригород-3",   "Санкт-Петербург", "Сестрорецк",    {7,15},  {8,30},   6, SUBURBAN },
    {"Ремонт-7",     "Новосибирск",     "Омск",          {9,0},   {14,20},  8, REPAIR   },
    {"Товарный-12",  "Красноярск",      "Владивосток",   {10,30}, {22,45}, 52, FREIGHT  },
    {"Ласточка",     "Казань",          "Сочи",          {11,0},  {23,30}, 10, PASSENGER},
    {"Сапсан",       "Москва",          "Севастополь",   {7,0},   {15,45},  8, EXPRESS  },
    {"Грузовой-8",   "Челябинск",       "Новороссийск",  {5,45},  {19,30}, 38, FREIGHT  },
    {"Экспресс-3",   "Ростов-на-Дону",  "Ялта",          {9,30},  {13,15},  7, PASSENGER},
    {"Ремонтный-2",  "Самара",          "Уфа",           {13,0},  {18,20},  5, REPAIR   },
    {"Товарный-15",  "Пермь",           "Калининград",   {8,15},  {21,40}, 60, FREIGHT  },
    {"Пригород-7",   "Владивосток",     "Артём",         {6,30},  {7,45},   4, SUBURBAN },
    {"Грузовой-3",   "Волгоград",       "Севастополь",   {7,0},   {16,30}, 42, FREIGHT  },
    {"Экспресс-5",   "Нижний Новгород", "Сочи",          {10,0},  {22,15}, 11, PASSENGER},
    {"Товарный-22",  "Омск",            "Владивосток",   {4,30},  {20,0},  55, FREIGHT  },
    {"Ремонтный-9",  "Краснодар",       "Ставрополь",    {11,45}, {16,0},   6, REPAIR   },
    {"Пассажир-1",   "Екатеринбург",    "Ялта",          {8,0},   {19,30}, 14, PASSENGER},
    {"Грузовой-18",  "Новосибирск",     "Калининград",   {6,30},  {23,45}, 48, FREIGHT  },
    {"Пригород-12",  "Сочи",            "Туапсе",        {7,30},  {9,0},    5, SUBURBAN },
    {"Товарный-25",  "Хабаровск",       "Владивосток",   {9,0},   {17,30}, 35, FREIGHT  }
};

const string COASTAL_CITIES[] = {
    "Владивосток", "Сочи", "Севастополь",
    "Калининград", "Новороссийск", "Ялта"
};
const int COASTAL_COUNT = 6;

string trainTypeName(TrainType t) {
    switch (t) {
    case PASSENGER: return "Пассажирский";
    case FREIGHT:   return "Товарный/Грузовой";
    case REPAIR:    return "Ремонтный";
    case EXPRESS:   return "Экспресс";
    case SUBURBAN:  return "Пригородный";
    default:        return "Неизвестный";
    }
}

void printTime(const Time& t) {
    if (t.hours < 10)   file << "0";
    file << t.hours << ":";
    if (t.minutes < 10) file << "0";
    file << t.minutes;
}

void printRoute(const Route& r) {
    file << "  Маршрут    : " << r.name << "\n";
    file << "  Откуда     : " << r.departure << "\n";
    file << "  Куда       : " << r.destination << "\n";
    file << "  Отправление: "; printTime(r.departTime); file << "\n";
    file << "  Прибытие   : "; printTime(r.arriveTime); file << "\n";
    file << "  Вагонов    : " << r.carriageCount << "\n";
    file << "  Тип        : " << trainTypeName(r.trainType) << "\n";
    file << "  " << string(40, '-') << "\n";
}

void printRoutes(const Route arr[], int size, const string& header = "") {
    if (!header.empty())
        file << "\n=== " << header << " ===\n\n";
    if (size == 0) {
        file << "  (нет записей)\n";
        return;
    }
    for (int i = 0; i < size; i++)
        printRoute(arr[i]);
}

bool isCoastal(const string& city) {
    for (int i = 0; i < COASTAL_COUNT; i++)
        if (COASTAL_CITIES[i] == city) return true;
    return false;
}

int filterFreightCoastal(const Route src[], int srcSize,
    Route dst[], int dstMax) {
    int count = 0;
    for (int i = 0; i < srcSize && count < dstMax; i++) {
        if (src[i].trainType == FREIGHT && isCoastal(src[i].destination)) {
            dst[count++] = src[i];
        }
    }
    return count;
}

void bubbleSortByCarriages(Route arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j].carriageCount > arr[j + 1].carriageCount) {
                Route tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

void findRouteByName(const Route arr[], int size, const string& name) {
    file << "\n=== Поиск маршрута: \"" << name << "\" ===\n\n";
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (arr[i].name == name) {
            printRoute(arr[i]);
            found = true;
        }
    }
    if (!found)
        file << "  Маршрут не найден.\n";
}

void topThreeLongestPassenger(const Route arr[], int size) {
    file << "\n=== Три самых длинных пассажирских поезда ===\n\n";

    int idx[TOTAL], cnt = 0;
    for (int i = 0; i < size; i++)
        if (arr[i].trainType == PASSENGER)
            idx[cnt++] = i;

    if (cnt < 3) {
        file << "  Недостаточно пассажирских маршрутов (найдено: " << cnt << ").\n";
        return;
    }

    for (int i = 0; i < cnt - 1; i++) {
        for (int j = 0; j < cnt - 1 - i; j++) {
            if (arr[idx[j]].carriageCount < arr[idx[j + 1]].carriageCount) {
                int tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    }

    for (int i = 0; i < 3; i++)
        printRoute(arr[idx[i]]);
}

bool updateRoute(Route arr[], int size,
    const string& name,
    const string& newDeparture,
    const string& newDestination,
    int newCarriageCount) {
    for (int i = 0; i < size; i++) {
        if (arr[i].name == name) {
            arr[i].departure = newDeparture;
            arr[i].destination = newDestination;
            arr[i].carriageCount = newCarriageCount;
            file << "\n  Маршрут \"" << name << "\" успешно обновлён.\n";
            printRoute(arr[i]);
            return true;
        }
    }
    file << "\n  Маршрут \"" << name << "\" не найден.\n";
    return false;
}

// ======= БИНАРНЫЙ ФАЙЛ =======

void writeString(ofstream& out, const string& s) {
    int len = s.size();
    out.write((char*)&len, sizeof(int));
    out.write(s.c_str(), len);
}

void writeBinary(const Route arr[], int size, const string& filename) {
    ofstream out(filename, ios::binary | ios::out);
    for (int i = 0; i < size; i++) {
        writeString(out, arr[i].name);
        writeString(out, arr[i].departure);
        writeString(out, arr[i].destination);
        out.write((char*)&arr[i].departTime, sizeof(Time));
        out.write((char*)&arr[i].arriveTime, sizeof(Time));
        out.write((char*)&arr[i].carriageCount, sizeof(int));
        out.write((char*)&arr[i].trainType, sizeof(TrainType));
    }
    out.close();
    file << "\n  Записано " << size << " маршрутов в \"" << filename << "\".\n";
}

string readString(ifstream& in) {
    int len = 0;
    in.read((char*)&len, sizeof(int));
    string s(len, '\0');
    in.read(&s[0], len);
    return s;
}

int readBinary(Route arr[], int maxSize, const string& filename) {
    ifstream in(filename, ios::binary | ios::in);
    if (!in.is_open()) {
        file << "\n  Не удалось открыть файл \"" << filename << "\".\n";
        return 0;
    }
    int count = 0;
    while (count < maxSize) {
        int len = 0;
        in.read((char*)&len, sizeof(int));
        if (in.eof() || in.fail()) break;

        string name(len, '\0');
        in.read(&name[0], len);
        arr[count].name = name;

        arr[count].departure = readString(in);
        arr[count].destination = readString(in);
        in.read((char*)&arr[count].departTime, sizeof(Time));
        in.read((char*)&arr[count].arriveTime, sizeof(Time));
        in.read((char*)&arr[count].carriageCount, sizeof(int));
        in.read((char*)&arr[count].trainType, sizeof(TrainType));
        count++;
    }
    in.close();
    file << "\n  Прочитано " << count << " маршрутов из \"" << filename << "\".\n";
    return count;
}

// ======= ТЕКСТОВЫЙ ФАЙЛ =======
// Формат файла carriages.txt — каждая строка: ИмяМаршрута КоличествоВагонов
// Пример:
//   Сапсан 99
//   Ласточка 77
// Имена БЕЗ пробелов. Файл должен быть сохранён в кодировке UTF-8.

void writeCarriagesToText(const Route arr[], int size, const string& filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        file << "\n  Не удалось создать файл \"" << filename << "\".\n";
        return;
    }
    // Записываем только маршруты без пробелов в названии (все в нашем массиве такие)
    for (int i = 0; i < size; i++) {
        fout << arr[i].name << " " << arr[i].carriageCount << "\n";
    }
    fout.close();
    file << "\n  Записаны вагоны маршрутов в \"" << filename << "\".\n";
}

void loadCarriagesFromText(Route arr[], int size, const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        file << "\n  Не удалось открыть файл \"" << filename << "\".\n";
        return;
    }
    string name;
    int carriages;
    int updated = 0;
    while (fin >> name >> carriages) {
        for (int i = 0; i < size; i++) {
            if (arr[i].name == name) {
                arr[i].carriageCount = carriages;
                file << "  Обновлены вагоны маршрута \"" << name << "\": " << carriages << "\n";
                updated++;
            }
        }
    }
    fin.close();
    file << "  Всего обновлено маршрутов из текстового файла: " << updated << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    // --- Фильтрация и сортировка ---
    Route filtered[TOTAL];
    int filteredCount = filterFreightCoastal(routes, TOTAL, filtered, TOTAL);

    printRoutes(filtered, filteredCount,
        "Грузовые маршруты в приморские города (до сортировки)");

    bubbleSortByCarriages(filtered, filteredCount);

    printRoutes(filtered, filteredCount,
        "Грузовые маршруты в приморские города (после сортировки по вагонам)");

    // --- Поиск по имени ---
    findRouteByName(routes, TOTAL, "Сапсан");

    // --- Топ-3 пассажирских ---
    topThreeLongestPassenger(routes, TOTAL);

    // --- Изменение маршрута ---
    file << "\n=== Изменение данных маршрута ===\n";
    updateRoute(routes, TOTAL, "Ласточка", "Москва", "Краснодар", 15);
    findRouteByName(routes, TOTAL, "Ласточка");

    // --- Запись в бинарный файл ---
    writeBinary(routes, TOTAL, "routes.bin");

    // --- Чтение из бинарного файла ---
    Route loaded[TOTAL];
    int loadedCount = readBinary(loaded, TOTAL, "routes.bin");
    printRoutes(loaded, loadedCount, "Маршруты, прочитанные из бинарного файла");

    // --- Запись текстового файла с вагонами (создаём сами, чтобы не зависеть от внешнего файла) ---
    file << "\n=== Запись вагонов в текстовый файл ===\n";
    writeCarriagesToText(routes, TOTAL, "carriages.txt");

    // --- Меняем вагоны в массиве, чтобы показать что чтение работает ---
    for (int i = 0; i < TOTAL; i++) routes[i].carriageCount = 0;

    // --- Чтение вагонов из текстового файла ---
    file << "\n=== Чтение вагонов из текстового файла ===\n";
    loadCarriagesFromText(routes, TOTAL, "carriages.txt");

    file.close();
    system("start output.txt");
    system("start carriages.txt");
    return 0;
}