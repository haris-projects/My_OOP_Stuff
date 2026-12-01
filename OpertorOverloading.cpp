#include <iostream>
using namespace std;

class Money {
    int rupees, paisa;
public:
    Money(int r = 0, int p = 0) : rupees(r), paisa(p) {
        rupees += paisa / 100;   // carry
        paisa %= 100;
    }

    Money operator+(const Money& o) const {
        return Money(rupees + o.rupees, paisa + o.paisa);  // constructor handles carry
    }

    friend ostream& operator<<(ostream& out, const Money& m) {
        out << "Rs " << m.rupees << "." << (m.paisa < 10 ? "0" : "") << m.paisa;
        return out;
    }
};

int main() {
    Money m1(5, 70), m2(6, 35);
    Money a = m1 + m2;
    cout << a << endl;   // Rs 12.05
}