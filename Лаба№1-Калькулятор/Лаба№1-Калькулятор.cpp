#include <iostream> //oсновеая библиотека
#include <conio.h> //библиотека для _getch()
#include <cmath> //математическая библиотека для pow()

using namespace std;

long long factorial(int numberAA){ //функция факториала, пишем long long, потому что результат факториала очень быстро растет
    if (numberAA < 0) return 0;
    long long resultate = 1;
    for (int i = 2; i <= numberAA; ++i) resultate *= i;
    return resultate;
}

int main(){
    
    setlocale(0, ""); //перевод кодировки на русский язык

    int numberA = 0;
    int numberB = 0;
    int position = 1;
    int getkey = _getch();
    bool escape = true;
    
    while (escape) { //цикл 'пока' правда, берем булево значение escape, чтобы в дальнейшем можно было осуществить нажате кнопки ESC
        system("cls"); //очистка экрана
        cout << "===== КАЛЬКУЛЯТОР =====" << endl;
        cout << "Текущее А = " << numberA << " и В = " << numberB << endl;
        cout << "-------------------------" << endl;
        string menu[9] = { //массив(строка), берем для удобства, чтобы можно было сделать перебор for
            "1. Ввод А",                    //cout << "1. Ввод А" << if (position == 1){ << "  <--"} << endl;
            "2. Ввод В",                    //cout << "2. Ввод В" << if (position == 2){ << "  <--"} << endl;
            "3. Сумма А и В",               //cout << "3. Сумма А и В" << if (position == 3){ << "  <--"} << endl;
            "4. Разность А и В",            //cout << "4. Разность А и В" << if (position == 4){ << "  <--"} << endl;
            "5. Умножение А на В",          //cout << "5. Умножение А и В" << if (position == 5){ << "  <--"} << endl;
            "6. Деление А на В",            //cout << "6. Деление А и В" << if (position == 6){ << "  <--"} << endl;
            "7. Периметр сторон А и В",     //cout << "7. Периметр сторон А и В" << if (position == 7){ << "  <--"} << endl;
            "8. Cтепень А в В",             //cout << "8. Степень А в В" << if (position == 8){ << "  <--"} << endl;
            "9. Факториал А"                //cout << "9. Факториал А" << if (position == 9){ << "  <--"} << endl;
        };
        for (int i = 0; i < 9; ++i) { //перебор значений в масиве
            cout << menu[i];
            if (position == i + 1) {
                cout << "  <---";
            }
            cout << endl; //отступ, чтобы на консоле выводилось все в столбик
        }
        int getkey = _getch(); //проверка стрелок
        if (getkey == 0 || getkey == 224) {
            getkey = _getch();
            if (getkey == 72) {
                position--;
                if (position < 1) position = 9;
            }
            else if (getkey == 80) {
                position++;
                if (position > 9) position = 1;
            }
        }
        else if (getkey >= '1' && getkey <= '9') { //проверка цифр на клавиатуре
            position = getkey - 48; //клавиши имеют код от 48 до 57 и вычитая 48 получаем клавишу на клавиатуре
        }
        else if (getkey == 27) { //проверка ESC
            escape = false;
        }
        else if (getkey == 13) { //проверка Enter
            cout << endl; //отступ 
            switch (position) { //тоже самое, что и if, else, else if, только гораздо удобнее 
            case 1:
                cout << "Введите значение A:";
                while (!(cin >> numberA) || (numberA > 2147483647 || numberA < -2147483648)) {
                    cout << "Ошибка. Введите число от -2147483648 и 2147483647: ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                break;
            case 2:
                cout << "Введите значение B:";
                while (!(cin >> numberB) || (numberB > 2147483647 || numberB < -2147483648)) {
                    cout << "Ошибка. Введите число от -2147483648 и 2147483647: ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                break;
            case 3:
                if (numberB > 0 && numberA > INT_MAX - numberB) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else if (numberB < 0 && numberA < INT_MIN - numberB) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else {
                    cout << "Результат (А+В): " << (numberA + numberB) << endl;
                }
                _getch();
                break;
            case 4:
                if ((numberB > 0 && numberA > INT_MAX - numberB) || (numberB > 0 && numberA > INT_MIN - numberB)) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else if ((numberB < 0 && numberA < INT_MIN - numberB) || (numberB < 0 && numberA < INT_MAX - numberB)) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else {
                    cout << "Результат (А-В): " << (numberA - numberB) << endl;
                }
                _getch();
                break;
            case 5:
                if (numberA == INT_MIN && numberB == -1 || numberA == -1 && numberB == INT_MIN) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else if (numberA == INT_MAX && numberB == -1 || numberA == -1 && numberB == INT_MAX) {
                    cout << "Результат (A/B): -2147483647" << endl;
                }
                else if ((numberB > 0 && numberA > INT_MAX / numberB) || (numberB > 0 && numberA < INT_MIN / numberB)) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else if ((numberB < 0 && numberA > INT_MIN / numberB) || (numberB < 0 && numberA < INT_MAX / numberB)) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else {
                    cout << "Результат (А*В): " << (numberA * numberB) << endl;
                }
                _getch();
                break;
            case 6:
                if (numberA == INT_MAX && numberB == -1 || numberA == -1 && numberB == INT_MAX) {
                    cout << "Результат (A/B): -2147483647" << endl;
                }
                else if (numberA == INT_MIN && numberB == -1 || numberA == -1 && numberB == INT_MIN) {
                    cout << "Ошибка: результат будет вне диапазона!" << endl;
                }
                else if (numberB != 0) {
                    cout << "Результат (А/В):" << (numberA / numberB) << endl;
                }
                else {
                    cout << "Ошибка.Делить на ноль нельзя!" << endl;
                }
                _getch();
                break;
            case 7:
                if (numberA <= 0 || numberB <= 0) {
                    cout << "Отрицаительное, введите только положительное!" << endl;
                }
                else if (numberA > 2147483647 - numberB || numberA < -2147483648 - numberB) { 
                    cout << "Ошибка: результат вышел за предел!" << endl;
                }
                else {
                    int perimeter = 2 * (numberA + numberB); 
                    cout << "Результат периметра: " << perimeter << endl;
                }
                _getch();
                break;
            case 8:
                if (pow(numberA, numberB) > INT_MAX && numberB >= 1000000) {
                    cout << "Ошибка перполнения." << endl;
                }
                else if (numberB >= 0) {
                    cout << "Степень А в В: " << pow(numberA, numberB) << endl;
                }
                else {
                    cout << "Ошибка: показатель степени должны быть неотрицательными." << endl;
                }
                _getch();
                break;
            case 9:
                if (numberA < 0) {
                    cout << "Ошибка: факториал определён только для неотрицательных чисел." << endl;
                }
                else if (numberA > 20) {
                    cout << "Ошибка: значение слишком велико для безопасного вычисления факториала (максимум = 20)." << endl;
                }
                else {
                    cout << "Факториал: " << factorial(numberA) << endl;
                }
                _getch();
                break;
            }
        }
    }
    return 0;
}