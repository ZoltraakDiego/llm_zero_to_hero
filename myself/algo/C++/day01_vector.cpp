#include <iostream>
#include <vector>

using namespace std;

void doubleAll(vector<int> &v)
{ // 注意 &
    for (int &x : v)
        x *= 2;
}

void doubleAllCopy(vector<int> v)
{ // 没有 &
    for (int &x : v)
        x *= 2;
}
/*
其中没有&只能修改器拷贝，所以原值不会改变
*/

int main(){
    vector<int> a;
    vector<int> b = {2,3,4};
    vector<int> c(5,7); // 5个7

    int b_size = b.size();
    int c_size = c.size();
    for(int i=0;i<b_size;i++){
        cout << b[i];
    }
    cout << endl;
    for (int j = 0; j < c_size; j++)
    {
        cout << c[j];
    }
    cout << endl;

    vector<int> v = {1,2,3};
    v.push_back(4); // 尾部加
    cout << "last one:" << v.back() << endl;
    cout << "first one:" << v.front() << endl;
    cout << "count of element:" << v.size() << endl;

    for(int &k:v){ // 如果没有&的话仅仅只是修改拷贝而不是原地修改
        k = k*2;
    }
    int v_size = v.size(); // v.size返回的是无符号 size_t 如果直接int和size_t比较会有警告，但是可以 （int)v.size转换之后比较，这个写法也是转换，或者(size_t j;j<v.size();j++)这个写法也可以
    for(int l;l<v_size;l++){cout << v[l];}
    cout << endl;

    
}