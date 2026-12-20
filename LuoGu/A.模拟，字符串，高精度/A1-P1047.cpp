//方案一：差分数组（推荐，O(L+n)）
/*
整条路是一段数轴，从左往右
将给出的两个端点看作为一种状态变换，
在左端点+1，右端点-1.
这样，就算遇到重叠的了，可以直接处理这个重叠
甚至可以方便地知道重叠了几次

此题是一段数，通过标记区分两种状态，状态单向转换
运用前缀和
*/
#include <iostream>
#include <vector>
using namespace std;
int main() {
    int l, n;
    cin >> l >> n;
    vector<int> diff(l + 2, 0);          // b+1 可能等于 l+1，多开一位
    for (int i = 0; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        diff[a]++;
        diff[b + 1]--;
    }
    int sum = 0, cover = 0;
    for (int i = 0; i <= l; ++i) {       // 只统计 0..l 这 l+1 棵树
        cover += diff[i];
        if (cover == 0) sum++;
    }
    cout << sum << endl;
    return 0;
}
/*
几个改进点：

不用先全置 1 再置 0，初始化就是 O(L)，标记循环从 O(nL) 降为 O(n)。
l + 2 预留 b+1 位置，避免越界，也不用特判 b == l。
前缀和只累加到 l，因为 diff[l+1] 只是“还债”，不参与计数。
顺便说，这其实是“区间加、单点查询/统计”的通用模型，后面做树状数组、线段树都会反复用这个差分思想。
*/



//方案二：区间合并（O(n log n)，与 L 无关）
//把这 n 个区间按左端点排序，合并重叠区间，统计被覆盖的树的总数，再用 l+1 减掉：
//注意 a > curR + 1 的合并条件取决于是否按“树是离散点”理解：
//相邻区间 [1,2] 和 [3,4] 都去掉时，合并成 [1,4] 对总数没影响（curR+1 会多算吗？不会，因为 2 到 3 之间没有别的树，合并结果长度 4-1+1=4，与分开算 2+2=4 一致）。
//严格说用 a > curR 也能得到正确总数，+1 只是把相邻段也顺手合并，省一次判断。

/*
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    int l, n;
    cin >> l >> n;
    vector<pair<int,int>> seg(n);
    for (auto &[a, b] : seg) cin >> a >> b;
    sort(seg.begin(), seg.end());

    int covered = 0, curL = -1, curR = -1;
    for (auto [a, b] : seg) {
        if (a > curR + 1) {              // 与上一段不相接
            if (curR != -1) covered += curR - curL + 1;
            curL = a; curR = b;
        } else {
            curR = max(curR, b);
        }
    }
    if (curR != -1) covered += curR - curL + 1;
    cout << l + 1 - covered << endl;
}
*/




//MyCommit
/*
#include<iostream>
#include<vector>
using namespace std;
int main(){
    int l,n;
    int sum=0;
    vector<int> v;
    cin>>l>>n;
    v.resize( l+1 );
    for(int i=0; i<l+1 ; ++i ){   v[i]=1; }

    int a,b;
    for(int i=1 ; i<=n ; ++i ){
        cin>>a>>b;
        for(int j=a ; j<=b ; ++j ) v[j]=0;
    }

    for(int i=0; i<l+1 ; ++i ){    if(v[i]==1) sum++; }
    cout<<sum<<endl;

    return 0;
}
*/
