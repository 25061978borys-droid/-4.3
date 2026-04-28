#include <iostream>
#include <string>
#include <typeinfo>
#include <algorithm>

using namespace std;


class Array {
protected:
    static const int MAX_SIZE = 256;
    unsigned char data[MAX_SIZE];
    int size;

public:
    // Конструктор: задає розмір та початкове значення
    Array(int n = 0, unsigned char value = 0) {
        size = (n < MAX_SIZE) ? n : MAX_SIZE;
        for (int i = 0; i < size; i++) data[i] = value;
    }

    // Перевірка індексу
    bool rangeCheck(int index) const {
        return (index >= 0 && index < size);
    }

    // Оператор індексування
    unsigned char& operator[](int index) {
        if (!rangeCheck(index)) {
            cout << "Index out of range!" << endl;
            return data[0];
        }
        return data[index];
    }

    int getSize() const { return size; }

    // Віртуальна функція додавання
    virtual Array add(const Array& other) {
        int minSize = min(size, other.size);
        Array result(minSize);
        for (int i = 0; i < minSize; i++) {
            result.data[i] = this->data[i] + other.data[i];
        }
        return result;
    }

    virtual void display() const {
        for (int i = 0; i < size; i++) cout << (int)data[i] << " ";
        cout << endl;
    }

    virtual ~Array() {}
};


class Fraction : public Array {
private:
    int precision; // кількість цифр після коми
    char sign;     // '+' або '-'

public:
    Fraction(int p = 0, char s = '+', int n = 0) : Array(n), precision(p), sign(s) {}

    // Перевизначення додавання (спрощена логіка "у стовпчик")
    Array add(const Array& other) override {
        cout << "[Fraction logic used]" << endl;
        // Для спрощення: додаємо як масиви з урахуванням переносу розряду
        int maxSize = max(size, ((Array&)other).getSize());
        Fraction result(precision, sign, maxSize);

        int carry = 0;
        for (int i = maxSize - 1; i >= 0; i--) {
            int sum = data[i] + ((Array&)other)[i] + carry;
            result[i] = sum % 10;
            carry = sum / 10;
        }
        return result;
    }

    void display() const override {
        cout << "Fraction (Sign: " << sign << ", Prec: " << precision << "): ";
        Array::display();
    }
};


class String : public Array {
public:
    // Конструктор: довжина в нульовому байті
    String(string s = "") : Array(256) {
        int len = min((int)s.length(), 255);
        data[0] = (unsigned char)len;
        for (int i = 0; i < len; i++) data[i + 1] = s[i];
    }

    Array add(const Array& other) override {
        cout << "[String Concatenation logic used]" << endl;
        // Логіка зчеплення рядків (Concatenation)
        string s1 = "", s2 = "";
        for (int i = 1; i <= (int)data[0]; i++) s1 += (char)data[i];
        for (int i = 1; i <= (int)((Array&)other)[0]; i++) s2 += (char)((Array&)other)[i];

        return String(s1 + s2);
    }

    void display() const override {
        int len = (int)data[0];
        cout << "String (Len " << len << "): ";
        for (int i = 1; i <= len; i++) cout << data[i];
        cout << endl;
    }
};


int main() {
    
    Array* arrs[2];
    arrs[0] = new Fraction(2, '+', 5); // Дріб
    arrs[1] = new String("Hello");    // Рядок

    for (int i = 0; i < 2; i++) {
        // Вивід справжнього типу
        cout << "\nActual type: " << typeid(*arrs[i]).name() << endl;
        arrs[i]->display();

        
        if (i == 0) {
            Fraction f2(2, '+', 5);
            f2[4] = 5; arrs[i]->operator[](4) = 7; //  0.0007 + 0.0005
            Array res = arrs[i]->add(f2);
            cout << "Result of adding: "; res.display();
        }
        else {
            String s2(" World");
            Array res = arrs[i]->add(s2);
            cout << "Result of concat: "; res.display();
        }
    }

    for (int i = 0; i < 2; i++) delete arrs[i];
    return 0;
}