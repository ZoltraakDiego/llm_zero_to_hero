#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

bool has(const unordered_map<int, int> &m, int x);

// bool has(vector<int> &v, int x){
//     unordered_map<int,int> m;
//     for(int i:v){m[i]++;}
//     return m.count(x);
// }
/*上面这个has功能上是对的，但是有效率问题*/

bool has(const unordered_map<int, int> &m, int x)
{
    return m.count(x);
}

int main()
{
    unordered_map<int,int> m;
    unordered_map<string,int> cnt;
    vector<int> a = {1, 2, 2, 3, 3, 3, 4};

    //插入
    /*
    m[key] = value; 没有就插入有就覆盖
    m.insert({key,value}) 同上，但是Key存在的时候不覆盖，只保留旧值
    m.emplace(key,value) 原地构造，不用拷贝
    */

    // 查找
    /*
    m.count(k) 是否存在k这个key
    m.find(k) != m.end; 也是判断这个Key存不存在，不过是迭代器，知道之后还需要取值
    注意，如果使用的是m[k] > 0这种判断方式，如果k不存在的话会在hash里面加默认值，
    用法：
    1. if(m.count(k)){int v = m[k];};
    上面这种写法有两次取值
    auto it = m.find(k)
    2. if(it != m.end){int v = it->second;}
    上面这种写法只会产生一次取值
    */

    //取值
    /*
    m.erase(k) 删除键k
    m.size()元素个数
    m.empty() 是否为空
    m.clear() 清空

    // 遍历
    for(auto& [key,val] : m)
    */

    for(int i:a){
        m[i] += 1;
    }
    for(auto& [key,val] : m){
        cout << key << ":" << val << endl;
    }

    // cout << has(a,3);
    // cout << endl;
    // m.erase(3);

    cout << "before erase:" << has(m,3) << endl;
    m.erase(3);
    cout << "after erase:" << has(m, 3) << endl;
}