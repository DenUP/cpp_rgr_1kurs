#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

struct Question
{
    string text;
    string answer[4];
    int correctAnswer;
};

int main()
{
    Question quest = {
        "Какой тип данных хранит целые числа?",
        {"double", "int", "string", "bool"},
        2};

    string textAnswer;
    int personalAnswer = 0;

    cout << quest.text << endl;

    for (int i = 0; i < 4; i++)
    {
        cout << i + 1 << ". " << quest.answer[i] << endl;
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
            // Преобразую string в int
            personalAnswer = stoi(textAnswer);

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

    if (personalAnswer == quest.correctAnswer)
    {
        cout << "Правильно" << endl;
    }
    else
    {
        cout << "Неправильно" << endl;
    }

    return 0;
}