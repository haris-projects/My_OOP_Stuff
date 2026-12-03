#include <iostream>
using namespace std;

class A {
public:
    A() { init(); }
    virtual void init() { cout << "A init\n"; }
    virtual void f(int x = 10) { cout << "A f " << x << "\n"; }
    virtual ~A() { cout << "~A\n"; }
};
class B : public A {
public:
    B() { init(); }
    void init() { cout << "B init\n"; }
    void f(int x = 20) { cout << "B f " << x << "\n"; }
    ~B() { cout << "~B\n"; }
};

int main() {
    A* p = new B();
    p->f();
    delete p;
}