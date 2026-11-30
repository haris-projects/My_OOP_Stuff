#include <iostream>
using namespace std;

class RingBuffer {
private:
    int* buffer;
    int capacity;
    int count;
    int readCursor;
    int writeIndex;   // helper: where the next push goes

public:
    // Constructor
    RingBuffer(int cap) : buffer(nullptr), capacity(cap), count(0),
                          readCursor(0), writeIndex(0) {
        if (cap <= 0)
            throw invalid_argument("Capacity must be positive");
        buffer = new int[capacity];
    }

    // Destructor
    ~RingBuffer() {
        delete[] buffer;
    }

    // Deep copy constructor (needed because postfix ++ returns by value)
    RingBuffer(const RingBuffer &other)
        : buffer(new int[other.capacity]), capacity(other.capacity),
          count(other.count), readCursor(other.readCursor),
          writeIndex(other.writeIndex) {
        for (int i = 0; i < capacity; i++)
            buffer[i] = other.buffer[i];
    }

    // Deep copy assignment
    RingBuffer& operator=(const RingBuffer &rhs) {
        if (this == &rhs)
            return *this;

        delete[] buffer;
        capacity = rhs.capacity;
        count = rhs.count;
        readCursor = rhs.readCursor;
        writeIndex = rhs.writeIndex;
        buffer = new int[capacity];
        for (int i = 0; i < capacity; i++)
            buffer[i] = rhs.buffer[i];
        return *this;
    }

    // push: insert circularly, overwrite the oldest when full
    void push(int reading) {
        buffer[writeIndex] = reading;
        writeIndex = (writeIndex + 1) % capacity;

        if (count < capacity) {
            count++;
        } else {
            readCursor = writeIndex;   // oldest entry is now at writeIndex
        }
    }

    // buf[i] -> element relative to readCursor
    int& operator[](int index) {
        if (index < 0 || index >= count)
            throw out_of_range("RingBuffer index out of range");
        return buffer[(readCursor + index) % count];
    }

    // prefix ++buf : advance cursor, return the object itself
    RingBuffer& operator++() {
        if (count > 0)
            readCursor = (readCursor + 1) % count;
        return *this;
    }

    // postfix buf++ : advance cursor, return the OLD state by value
    RingBuffer operator++(int) {
        RingBuffer old(*this);
        ++(*this);
        return old;
    }

    // !buf -> true if empty
    bool operator!() const {
        return count == 0;
    }

    // cout << buf : print all active elements starting from readCursor
    friend ostream& operator<<(ostream &os, const RingBuffer &rb) {
        if (rb.count == 0) {
            os << "[empty]";
            return os;
        }
        os << "[";
        for (int i = 0; i < rb.count; i++) {
            os << rb.buffer[(rb.readCursor + i) % rb.count];
            if (i < rb.count - 1) os << " ";
        }
        os << "]";
        return os;
    }
};

int main() {
    RingBuffer buf(4);

    cout << "--- Empty state check ---" << endl;
    cout << "Buffer: " << buf << endl;
    cout << "!buf : " << (!buf ? "true (empty)" : "false") << endl;

    cout << "\n--- Push 5 readings into a 4-element buffer ---" << endl;
    int readings[5] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        buf.push(readings[i]);
        cout << "push(" << readings[i] << ") -> " << buf << endl;
    }
    cout << "!buf : " << (!buf ? "true" : "false (not empty)") << endl;
    cout << "(10 was overwritten by 50)" << endl;

    cout << "\n--- Cursor rotation ---" << endl;
    cout << "Start:        " << buf << endl;

    ++buf;
    cout << "After ++buf:  " << buf << endl;

    RingBuffer old = buf++;
    cout << "buf++ returned old state: " << old << endl;
    cout << "buf after buf++:          " << buf << endl;

    cout << "\n--- Subscript [] ---" << endl;
    cout << "buf[0] = " << buf[0] << endl;
    cout << "buf[3] = " << buf[3] << endl;
    buf[1] = 99;
    cout << "After buf[1] = 99: " << buf << endl;

    cout << "\n--- Edge cases ---" << endl;
    try {
        cout << buf[4] << endl;
    } catch (const out_of_range &e) {
        cout << "Caught: " << e.what() << endl;
    }
    try {
        cout << buf[-1] << endl;
    } catch (const out_of_range &e) {
        cout << "Caught: " << e.what() << endl;
    }

    RingBuffer empty(3);
    ++empty;   // safe on an empty buffer (no divide by zero)
    cout << "++ on empty buffer is safe: " << empty << endl;

    return 0;
}