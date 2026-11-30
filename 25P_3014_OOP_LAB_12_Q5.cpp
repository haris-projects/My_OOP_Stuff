#include <iostream>
#include <iomanip>
using namespace std;

class Timestamp {
private:
    int hours;     // 0-23
    int minutes;   // 0-59
    int seconds;   // 0-59

    // helper: whole time as total seconds since 00:00:00
    long toSeconds() const {
        return hours * 3600L + minutes * 60L + seconds;
    }

    // helper: validate + normalize overflow, then store
    void setTime(int h, int m, int s) {
        if (h < 0 || m < 0 || s < 0)
            throw invalid_argument("Negative values are not allowed");

        m += s / 60;  s %= 60;     // 75 sec -> +1 min, 15 sec
        h += m / 60;  m %= 60;     // 75 min -> +1 hour, 15 min

        if (h > 23)
            throw out_of_range("Hours out of range (0-23)");

        hours = h;
        minutes = m;
        seconds = s;
    }

public:
    // Constructor
    Timestamp(int h = 0, int m = 0, int s = 0) : hours(0), minutes(0), seconds(0) {
        setTime(h, m, s);
    }

    // t1 < t2
    bool operator<(const Timestamp &rhs) const {
        return toSeconds() < rhs.toSeconds();
    }

    // t1 > t2
    bool operator>(const Timestamp &rhs) const {
        return toSeconds() > rhs.toSeconds();
    }

    // t1 == t2
    bool operator==(const Timestamp &rhs) const {
        return toSeconds() == rhs.toSeconds();
    }

    // t2 - t1 -> elapsed seconds (negative if t2 is earlier than t1)
    long operator-(const Timestamp &rhs) const {
        return toSeconds() - rhs.toSeconds();
    }

    // cin >> t   (reads: HH MM SS)
    friend istream& operator>>(istream &is, Timestamp &t) {
        int h, m, s;
        if (is >> h >> m >> s) {
            try {
                t.setTime(h, m, s);
            } catch (const exception &e) {
                cout << "Invalid time: " << e.what() << endl;
                is.setstate(ios::failbit);
            }
        }
        return is;
    }

    // cout << t   ->  09:05:03
    friend ostream& operator<<(ostream &os, const Timestamp &t) {
        char oldFill = os.fill('0');
        os << setw(2) << t.hours << ":"
           << setw(2) << t.minutes << ":"
           << setw(2) << t.seconds;
        os.fill(oldFill);
        return os;
    }
};

int main() {
    Timestamp t1, t2;

    cout << "Enter time 1 (HH MM SS): ";
    if (!(cin >> t1)) return 1;
    cout << "Enter time 2 (HH MM SS): ";
    if (!(cin >> t2)) return 1;

    cout << "\nt1 = " << t1 << endl;
    cout << "t2 = " << t2 << endl;

    // comparison
    if (t1 < t2)
        cout << "t1 occurred earlier than t2" << endl;
    else if (t1 > t2)
        cout << "t2 occurred earlier than t1" << endl;
    else
        cout << "Both timestamps are equal" << endl;

    cout << "t1 == t2 : " << (t1 == t2 ? "true" : "false") << endl;

    // elapsed seconds
    cout << "Elapsed (t2 - t1) = " << (t2 - t1) << " seconds" << endl;

    // ---------- extra tests: normalization and edge cases ----------
    cout << "\n--- Normalization tests ---" << endl;
    Timestamp a(0, 0, 75);        // 75 sec
    Timestamp b(10, 70, 75);      // overflow in both
    cout << "Timestamp(0,0,75)   = " << a << endl;
    cout << "Timestamp(10,70,75) = " << b << endl;
    cout << "Default Timestamp() = " << Timestamp() << endl;

    cout << "\n--- Relational tests ---" << endl;
    Timestamp c(23, 59, 59), d(0, 0, 0);
    cout << c << " > " << d << " : " << (c > d ? "true" : "false") << endl;
    cout << d << " < " << c << " : " << (d < c ? "true" : "false") << endl;
    cout << "00:01:15 == " << a << " : " << (Timestamp(0, 1, 15) == a ? "true" : "false") << endl;
    cout << d << " - " << c << " = " << (d - c) << " (negative: d is earlier)" << endl;

    cout << "\n--- Invalid input ---" << endl;
    try {
        Timestamp bad(24, 0, 0);
    } catch (const out_of_range &e) {
        cout << "Caught: " << e.what() << endl;
    }
    try {
        Timestamp bad(-1, 0, 0);
    } catch (const invalid_argument &e) {
        cout << "Caught: " << e.what() << endl;
    }

    return 0;
}