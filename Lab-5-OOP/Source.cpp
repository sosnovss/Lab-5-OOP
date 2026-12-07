#include <iostream>
#include <clocale>
using namespace std;

const double PI = 3.14159265358979323846;

// Абстрактний базовий клас з чисто віртуальною функцією - площа
class Shape {
public:
    virtual double area() const = 0;
    virtual const char* name() const = 0;

    virtual ~Shape() {}
};

// Прямокутник: S = a * b
class Rectangle : public Shape {
    double a, b;
public:
    Rectangle(double a, double b) : a(a), b(b) {}

    double area() const override {
        return a * b;
    }

    const char* name() const override {
        return "Прямокутник";
    }
};

// Коло (круг): S = pi * r^2
class Circle : public Shape {
    double r;
public:
    Circle(double r) : r(r) {}

    double area() const override {
        return PI * r * r;
    }

    const char* name() const override {
        return "Коло";
    }
};

// Прямокутний трикутник: S = a * b / 2
class RightTriangle : public Shape {
    double a, b;
public:
    RightTriangle(double a, double b) : a(a), b(b) {}

    double area() const override {
        return a * b / 2;
    }

    const char* name() const override {
        return "Прямокутний трикутник";
    }
};

// Трапецiя: S = (a + b) / 2 * h
class Trapezoid : public Shape {
    double a, b, h;
public:
    Trapezoid(double a, double b, double h) : a(a), b(b), h(h) {}

    double area() const override {
        return (a + b) / 2 * h;
    }

    const char* name() const override {
        return "Трапецiя";
    }
};

// Зчитування додатного числа
double readPositive(const char* text) {
    double x;
    do {
        cout << text;
        cin >> x;
        if (x <= 0)
            cout << "Значення має бути додатним!\n";
    } while (x <= 0);
    return x;
}

int main() {
    setlocale(LC_ALL, "ukr");

    int choice;
    char again;

    do {
        cout << "Оберiть фiгуру:\n";
        cout << "1 - Прямокутник\n";
        cout << "2 - Коло\n";
        cout << "3 - Прямокутний трикутник\n";
        cout << "4 - Трапецiя\n";
        cout << "Ваш вибiр: ";
        cin >> choice;

        Shape* shape = nullptr; // вказівник на базовий клас

        switch (choice) {
        case 1: {
            double a = readPositive("Введiть сторону a: ");
            double b = readPositive("Введiть сторону b: ");
            shape = new Rectangle(a, b);
            break;
        }
        case 2: {
            double r = readPositive("Введiть радiус r: ");
            shape = new Circle(r);
            break;
        }
        case 3: {
            double a = readPositive("Введiть катет a: ");
            double b = readPositive("Введiть катет b: ");
            shape = new RightTriangle(a, b);
            break;
        }
        case 4: {
            double a = readPositive("Введiть основу a: ");
            double b = readPositive("Введiть основу b: ");
            double h = readPositive("Введiть висоту h: ");
            shape = new Trapezoid(a, b, h);
            break;
        }
        default:
            cout << "Неправильний вибiр фiгури!\n";
        }

        if (shape != nullptr) {
            // пізнє зв'язування: викликається area() похідного класу
            cout << shape->name() << ", площа = " << shape->area() << "\n";
            delete shape;
        }

        cout << "\nПродовжити? (y/n): ";
        cin >> again;
        cout << "\n";
    } while (again == 'y' || again == 'Y');

    return 0;
}