//string+“双指针“
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string add(const string& a, const string& b) {
    int i = (int)a.size() - 1;   //a.size()返回的是std::size_type类型（无符号整数）
    int j = (int)b.size() - 1;
    int carry = 0;
    string ans;
    ans.reserve(max(a.size(), b.size()) + 1);

    while (i >= 0 || j >= 0 || carry) {
        int cur = carry;
        if (i >= 0) cur += a[i--] - '0';
        if (j >= 0) cur += b[j--] - '0';
        ans.push_back(char(cur % 10 + '0'));
        carry = cur / 10;
    }

    reverse(ans.begin(), ans.end());
    return ans;
}

int main() {
    string a, b;
    cin >> a >> b;
    cout << add(a, b) << '\n';
    return 0;
}




//栈版(MyCommit优化（输入优化）)
/*
string addStack(const string& sa, const string& sb) {
    stack<char> a, b;
    for (char c : sa) a.push(c);
    //C++11写法，等价于：
    //for (auto it = sa.begin(); it != sa.end(); ++it) {
       char c = *it;
        a.push(c);
    }
    //
    for (char c : sb) b.push(c);

    string ans;
    int carry = 0;
    while (!a.empty() || !b.empty() || carry) {
        int cur = carry;
        if (!a.empty()) { cur += a.top() - '0'; a.pop(); }
        if (!b.empty()) { cur += b.top() - '0'; b.pop(); }
        ans.push_back(char(cur % 10 + '0'));
        carry = cur / 10;
    }
    reverse(ans.begin(), ans.end());
    return ans;
}
*/


//deque（免reverse写法）
/*
deque<char> ans;
...
ans.push_front(char(cur % 10 + '0'));
...
for (char c : ans) cout << c;
*/


//Boost偷鸡写法
/*
#include <boost/multiprecision/cpp_int.hpp>
#include <iostream>
using namespace std;
using boost::multiprecision::cpp_int;

int main() {
    cpp_int a, b;
    cin >> a >> b;
    cout << a + b;
}
*/




//MyCommit
/*
#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {
    stack<char> a, b;
    char c;

    // 第一个数：读到空格/换行结束
    cin.get(c);
    do {
        if (c == ' ' || c == '\n' || c == '\r') break;
        a.push(c);
    } while (cin.get(c));

    // 第二个数：读到空白结束
    while (cin.get(c)) {
        if (c == ' ' || c == '\n' || c == '\r') break;
        b.push(c);
    }

    stack<char> sum;
    int t = 0;                       // 进位

    while (!a.empty() || !b.empty() || t) {
        int x = 0, y = 0;
        if (!a.empty()) {
            x = a.top() - '0';
            a.pop();
        }
        if (!b.empty()) {
            y = b.top() - '0';
            b.pop();
        }

        int cur = x + y + t;
        t = cur / 10;
        sum.push(char(cur % 10 + '0'));
    }

    string s;
    while (!sum.empty()) {
        s += sum.top();
        sum.pop();
    }

    cout << s << endl;
    return 0;
}
*/



//mycode
/*
#include <iostream>
#include<stack>
using namespace std;
int main() {
    stack<char> a,b;
    char c;
    cin.get(c);                 // 原来 cin >> c 改成 cin.get(c)
    do {
        if (c == ' ') break;
        a.push(c);
    } while (cin.get(c));       // 这里也改成 cin.get(c)
    
    while (cin.get(c)) {
    if (c == ' ' || c == '\n' || c == '\r') break;
    b.push(c);
    }

    stack<char> sum;
    char n;
    int t=0;
    while(!a.empty()||!b.empty()){
        if(!a.empty())  n=a.top();
        if(!b.empty())  n=char(int(n)+int(b.top())+t);
        t=0;
        if(n>'9'){
            t=1;
            n-=10;
        }
        sum.push(n);
        a.pop();
        b.pop();    
    }
    string s;
    while(!sum.empty()){
        s+=sum.top();
        sum.pop();
    }
    cout<<s;
    return 0;
}
*/