// 指针和引用相关
#include <iostream>
using namespace std;

void swap_ptr(int *a, int *b);
void swap_ref(int &a, int &b);

// void swap_ptr(int *a, int *b){
//     int *c = a;
//     *a = *b;
//     b=c;
// }

void swap_ptr(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swap_ref(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

int main()
{
    int num1 = 3;
    int num2 = 7;
    int *a = &num1;
    int *b = &num2;
    int &c = num1;
    int &d = num2;
    cout << &num1 << endl;
    swap_ptr(a, b);
    cout << *a << "\n"
         << *b << endl;
    swap_ref(c, d);
    cout << c << "\n"
         << d << endl;
    cout << &num1 << endl;
    return 0;

}