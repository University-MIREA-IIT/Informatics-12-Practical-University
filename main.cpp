#include <algorithm>
#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>

using namespace std;

void signalHandler(int sig_num) {
    cout<<endl;
}

// Функция проверяет, является ли строка английской.
bool IsEnglishString(const string& str) {
    // Используется стандартный алгоритм C++ all_of, который проверяет условие для каждого элемента диапазона.
    return all_of(str.begin(), str.end(), [](char c) {
        // Лямбда-функция проверяет, что символ является буквой и принадлежит английскому алфавиту.
        return isalpha(c) && isalpha(c, locale(""));
    });
}

// Функция получает целое число от пользователя в заданном диапазоне.
int GetNumber(int min_n, int max_n) {
    int number = 0;

    // Бесконечный цикл для ожидания корректного ввода от пользователя.
    while (true) {
        // Запрос ввода целого числа от пользователя.
        cin>>number;

        if (cin.fail()) { // Проверка на ошибку ввода.
            cout<<"Ошибка ввода. Пожалуйста, введите целое число: ";
            cin.clear();
            cin.ignore(32768, '\n');
            signal(SIGINT, signalHandler);
        } else if (cin.eof()) {
            // Проверка на комбинацию клавиш для завершения программы.
            cout<<"Введена комбинация клавиш для завершения программы."<<endl;
            cin.clear();
            cin.ignore(32768, '\n');
        } else if (!(number >= min_n && number <= max_n)) {
            // Проверка, что введенное число находится в заданном диапазоне.
            cout<<"Введено недопустимое число. Пожалуйста, введите число от "<<min_n<<" до "<<max_n<<": ";
            cin.clear();
            cin.ignore(32768, '\n');
        } else {
            // Если ввод корректен, возвращаем введенное число.
            return number;
        }
    }
}

// Функция получает строку от пользователя с заданной длиной, состоящей только из английских букв.
string GetString(int need_len) {
    string line;

    while (true) {
        // Запрос ввода строки от пользователя.
        cin>>line;

        if (cin.fail()) {
            // Проверка на ошибку ввода.
            cout<<"Ошибка ввода. Пожалуйста, введите строку: ";
            cin.clear();
            cin.ignore(32768, '\n');
            signal(SIGINT, signalHandler);
        } else if (cin.eof()) {
            // Проверка на комбинацию клавиш для завершения программы.
            cout<<"Введена комбинация клавиш для завершения программы."<<endl;
            exit(0);
        } else if (line.length() != need_len || !IsEnglishString(line)) {
            // Проверка, что длина строки соответствует заданной и состоит только из английских букв.
            cout<<"Введено недопустимые символы или длина строки. Пожалуйста, введите строку в символов: ";
            cin.clear();
            cin.ignore(32768, '\n');
        } else { // Если ввод корректен, возвращаем введенную строку.
            return line;
        }
    }
}

// Функция подсчитывает количество гласных и согласных букв в строке.
pair<int, int> CountVowelsConsonants(const string& word) {
    // Инициализация счетчиков гласных и согласных.
    int vowels = 0, consonants = 0;

    // Итерация по каждому символу в строке.
    for (char ch : word) {
        // Проверка, является ли текущий символ гласной буквой.
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' || ch == 'y')
            vowels++;
            // Если символ не является гласной, считаем его согласной.
        else
            consonants++;
    }

    // Возвращаем пару, содержащую количество гласных и согласных.
    return make_pair(vowels, consonants);
}

// Функция генерирует случайное слово из 5 символов, состоящее из маленьких латинских букв.
string GenerationRandomWord() {
    // Инициализация пустой строки для хранения случайного слова.
    string word = "";

    // Генерация каждого символа в слове.
    for (int i = 0; i < 5; i++) {
        // Генерация случайной буквы от 'a' до 'z'.
        char randomChar = 'a' + rand() % 26;

        // Добавление сгенерированной буквы к слову.
        word += randomChar;
    }

    // Возвращение сгенерированного слова.
    return word;
}

int main() {
    SetConsoleOutputCP(CP_UTF8); // Установка кодовой страницы консоли на UTF-8 для корректного вывода.
    signal(SIGINT, signalHandler);
    srand(time(NULL)); // Инициализация генератора случайных чисел на основе времени.

    int M, n;

    // Запрос пользователя на ввод размера матрицы M.
    cout<<"Введите размер матрицы M (целое число от 2 до 5): ";
    M = GetNumber(2, 5);

    // Инициализация первичной и новой матрицы.
    vector<vector<string>> matrix(M, vector<string>(M));
    vector<vector<int>> new_matrix(M, vector<int>(M));

    // Запрос пользователя на выбор режима ввода (ручной или автоматический).
    cout<<"Выберите режим ввода (1 - ручной, 2 - авто): ";
    n = GetNumber(1, 2);

    // Ввод матрицы в зависимости от выбранного режима.
    if (n == 1) {
        for (int y = 0; y < matrix.size(); y++) {
            for (int x = 0; x < matrix.size(); x++) {
                cout<<"Введите строку из 5-и англ. символов ["<<y<<":"<<x<<"]: ";
                matrix[y][x] = GetString(5);
            }
        }
    } else {
        for (int y = 0; y < matrix.size(); y++) {
            for (int x = 0; x < matrix.size(); x++) {
                matrix[y][x] = GenerationRandomWord();
            }
        }
    }

    // Вывод введенной матрицы.
    for (int y = 0; y < matrix.size(); y++) {
        for (int x = 0; x < matrix.size(); x++) {
            cout<<matrix[y][x]<<" ";
        }
        cout<<endl;
    }

    // Обработка каждой строки матрицы и создание новой матрицы с числами, основанными на количестве гласных и согласных букв.
    for (int y = 0; y < matrix.size(); y++) {
        vector<int> numbers;

        for (int x = 0; x < matrix.size(); x++) {
            // Подсчёт кол-ва гласных и согласных в слове
            pair<int, int> counts = CountVowelsConsonants(matrix[y][x]);
            numbers.emplace_back(counts.first * 10 + counts.second);
        }

        // Сортировка чисел вектора и присвоение их соответствующей строке новой матрицы.
        sort(numbers.begin(), numbers.end());
        new_matrix[y] = numbers;
    }

    // Вывод результата новой матрицы.
    cout<<"Результат:"<<endl;
    for (int y = 0; y < new_matrix.size(); y++) {
        for (int x = 0; x < new_matrix.size(); x++) {
            printf("%3d", new_matrix[y][x]);
        }
        cout<<endl;
    }

    return 0;
}