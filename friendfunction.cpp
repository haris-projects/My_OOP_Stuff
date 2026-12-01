#include<iostream>
using namespace std ;

class A{
    public:
    int x , y ;
    A(int  a , int b):x(a),y(b){ }
   
    friend void fun(const A&obj) ;
};

void fun( A&obj){
    cout<<"X Value : "<<obj.x++<<" Y Value : "<<obj.y<<endl;
    int z=obj.y++;
    cout<<"Z value : " <<z<<endl;
    
}
int main(){

    A a(1 , 2);
    fun(a);

    return 0 ;
}