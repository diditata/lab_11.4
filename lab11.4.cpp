#define NOMINMAX
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <Windows.h>

using namespace std;

// ==================== Функції ====================

string inputFileName(const string& prompt) {
    string fileName;
    cout << prompt;
    getline(cin, fileName);
    while (fileName.empty()) {
        cout << "Ім'я файлу не може бути порожнім. Спробуйте ще раз: ";
        getline(cin, fileName);
    }
    return fileName;
}

string findShortestWord(const string& line) {
    istringstream iss(line);
    string word, shortest;
    bool first = true;

    while (iss >> word) {
        if (first) {
            shortest = word;
            first = false;
        }
        else if (word.length() < shortest.length()) {
            shortest = word;
        }
    }
    return shortest;
}

bool processFiles(const string& inputFileName, const string& outputFileName) {
    ifstream inFile(inputFileName);
    if (!inFile.is_open()) {
        cerr << "Помилка відкриття файлу для читання!\n";
        return false;
    }

    ofstream outFile(outputFileName);
    if (!outFile.is_open()) {
        cerr << "Помилка відкриття файлу для запису!\n";
        return false;
    }

    string line;
    int totalWords = 0;

    while (getline(inFile, line)) {
        istringstream iss(line);
        int count = 0;
        string temp;
        while (iss >> temp) count++;
        totalWords += count;

        string shortest = findShortestWord(line);
        if (!shortest.empty()) {
            outFile << shortest << endl;
        }
    }

    outFile << totalWords << endl;

    inFile.close();
    outFile.close();
    return true;
}

void printFileContent(const string& fileName) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cerr << "Не вдалося відкрити файл " << fileName << " для читання!\n";
        return;
    }

    cout << "\n--- Вміст файлу: " << fileName << " ---\n";
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    cout << "--------------------------------------\n";

    file.close();
}

// ==================== Меню ====================
void menu(const string& inputFile) {
    string outputFile;
    while (true) {
        cout << "\n===== Меню =====\n";
        cout << "1. Обробити файл\n";
        cout << "2. Показати вміст вхідного файлу\n";
        cout << "3. Показати вміст вихідного файлу\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Невірне введення! Спробуйте ще раз.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) {
            cout << "Вихід з програми.\n";
            break;
        }
        else if (choice == 1) {
            outputFile = inputFileName("Введіть ім'я вихідного файлу: ");
            if (processFiles(inputFile, outputFile)) {
                cout << "Файл успішно оброблено!\n";
            }
        }
        else if (choice == 2) {
            printFileContent(inputFile);
        }
        else if (choice == 3) {
            if (!outputFile.empty()) {
                printFileContent(outputFile);
            }
            else {
                cout << "Ви ще не обробили файл, щоб показати вихідний.\n";
            }
        }
        else {
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    }
}

// ==================== main ====================
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string inputFile = inputFileName("Введіть ім'я вхідного файлу: ");
    menu(inputFile);

    return 0;
}
