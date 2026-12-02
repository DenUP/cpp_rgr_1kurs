#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>

using namespace std;

struct Question
{
    string text;
    string answer[4];
    int correctAnswer;
};

// isCorrect - правильный или неправильный ответ (true - правильный, false - неправильный)
int updateScore(int score, bool isCorrect)
{
    if (isCorrect)
    {
        score += 5;
    }
    else
    {
        score -= 5;
    }

    // Ограничиваю максимальное количество баллов
    if (score > 100)
    {
        score = 100;
    }

    // Ограничиваю минимальное количество баллов
    if (score < 0)
    {
        score = 0;
    }

    return score;
}

void saveProgress(int score)
{
    // Открываю файл для записи и заменяю старое значение новым
    ofstream outputFile("progress.txt");

    if (outputFile.is_open())
    {
        // Записываю текущее количество баллов
        outputFile << score << endl;

        // Закрываю файл
        outputFile.close();

        // Проверяю, успешно ли выполнена запись
        if (!outputFile)
        {
            cout << "Ошибка сохранения прогресса" << endl;
        }
    }
    else
    {
        cout << "Не удалось открыть файл для записи" << endl;
    }
}

int loadProgress()
{
    // Система прогресса
    int score = 50;

    // Открываю файл для чтения сохранённых баллов
    ifstream inputFile("progress.txt");

    if (inputFile.is_open())
    {
        int savedScore = 0;
        char extra;

        // Проверяю число, его диапазон и отсутствие лишних символов
        if ((inputFile >> savedScore) &&
            savedScore >= 0 &&
            savedScore <= 100 &&
            !(inputFile >> extra) &&
            inputFile.eof() &&
            !inputFile.bad())
        {
            score = savedScore;
        }
        else
        {
            cout << "Ошибка чтения прогресса. Начальное значение: 50" << endl;
        }

        inputFile.close();
    }

    return score;
}

int main()
{
    Question questions[10] = {
        {"Какой тип данных хранит целые числа?",
         {"double", "int", "string", "bool"}, 2},

        {"С какого индекса начинается массив в C++?",
         {"1", "0", "-1", "2"}, 2},

        {"Какой оператор используется для сравнения на равенство?",
         {"=", "!=", "==", "+="}, 3},

        {"Какой оператор используется для получения адреса переменной?",
         {"&", "*", "%", "#"}, 1},

        {"Какой цикл выполняется хотя бы один раз?",
         {"for", "while", "Все циклы", "do while"}, 4},

        {"Какое ключевое слово используется для создания структуры?",
         {"class", "struct", "void", "namespace"}, 2},

        {"Какой оператор выделяет динамическую память?",
         {"delete", "return", "new", "sizeof"}, 3},

        {"Какой оператор освобождает память одного объекта, созданного через new?",
         {"delete", "clear", "remove", "return"}, 1},

        {"Какое ключевое слово завершает выполнение цикла?",
         {"continue", "switch", "case", "break"}, 4},

        {"Какая функция преобразует string в int?",
         {"getline", "stoi", "length", "to_string"}, 2}
    };

    string textAnswer;
    int personalAnswer = 0;

    // Загружаю сохранённый прогресс
    int score = loadProgress();

    cout << "Начальный прогресс: " << score << "/100" << endl;

    // Перебираю все вопросы
    for (int i = 0; i < 10; i++)
    {
        cout << endl;
        cout << "Вопрос " << i + 1 << " из 10" << endl;
        cout << questions[i].text << endl;

        // Перебираю варианты ответа текущего вопроса
        for (int j = 0; j < 4; j++)
        {
            cout << j + 1 << ". "
                 << questions[i].answer[j] << endl;
        }

        while (true)
        {
            cout << "Введите номер ответа: ";

            // Получаю полную строку (а не одно слово)
            if (!getline(cin, textAnswer))
            {
                return 0;
            }

            try
            {
                // Позиция первого необработанного символа
                size_t pos = 0;

                // Преобразую string в int
                // Передаю адрес pos, чтобы stoi записала в него
                // количество обработанных символов
                personalAnswer = stoi(textAnswer, &pos);

                // Если обработана не вся строка,
                // значит в ней остались лишние символы
                if (pos != textAnswer.length())
                {
                    cout << "Ошибка: введены лишние символы" << endl;
                    continue;
                }

                if (personalAnswer < 1 || personalAnswer > 4)
                {
                    cout << "Ошибка: введите число от 1 до 4" << endl;
                    continue;
                }

                break;
            }
            catch (const invalid_argument &e)
            {
                cout << "Ошибка: введено не число" << endl;
            }
            catch (const out_of_range &e)
            {
                cout << "Ошибка: число слишком большое" << endl;
            }
        }

        // Проверяю ответ на текущий вопрос
        // isCorrect - true, если ответ правильный, и false, если неправильный
        bool isCorrect = (personalAnswer == questions[i].correctAnswer);

        if (isCorrect)
        {
            cout << "Правильно" << endl;
        }
        else
        {
            cout << "Неправильно" << endl;
        }

        // Сохраняю новое количество баллов, возвращённое функцией
        score = updateScore(score, isCorrect);

        // Вывожу текущий прогресс
        cout << "Текущий прогресс: " << score << "/100" << endl;

        // Сохраняю текущий прогресс в файл
        saveProgress(score);
    }

    cout << endl;
    cout << "Тест завершён!" << endl;

    return 0;
}
