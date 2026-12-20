#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    int n = (int)s.size(), m = (int)t.size();
    vector<int> a(n), b(m), c(n + m, 0);

    //n=3
    //s: 4 5 8 
    //a: 8 5 4
    //i: 0 1 2

    // 倒序存放，下标 i 对应 10^i
    for (int i = 0; i < n; ++i) a[n - 1 - i] = s[i] - '0';
    for (int i = 0; i < m; ++i) b[m - 1 - i] = t[i] - '0';

    // 逐位相乘，累加到 i+j 位置
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            c[i + j] += a[i] * b[j];
        }
    }

    // 统一处理进位
    for (int i = 0; i + 1 < n + m; ++i) {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }

    // 去掉最高位多余的 0
    int len = n + m;
    while (len > 1 && c[len - 1] == 0) --len;

    // 高位到低位输出
    for (int i = len - 1; i >= 0; --i) {
        cout << c[i];
    }
    cout << '\n';

    return 0;
}