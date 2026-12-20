/*
这题剪刀石头布升级版，主要就是自己手写了一个输赢加分表
MyCommit版里加分时通过下表交换实现AB零和区分

此题就是主要就是查表，解决的问题
*/


//对比MyCommit主要修改了两点
//一是用取模实现下标循环，比 if 更简洁
//二是判断输赢加分时，一次查表就够：每轮要么 A 赢、要么 B 赢、要么平局
#include <iostream>
#include <vector>
using namespace std;
int main() {
    int N, Na, Nb;
    cin >> N >> Na >> Nb;

    vector<int> a(Na), b(Nb);
    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    const int W[5][5] = {
        {0,0,1,1,0},
        {1,0,0,1,0},
        {0,1,0,0,1},
        {0,0,1,0,1},
        {1,1,0,0,0}
    };

    int s1 = 0, s2 = 0, ia = 0, ib = 0;
    for (int i = 0; i < N; ++i) {
        if (W[a[ia]][b[ib]])       ++s1;
        else if (a[ia] != b[ib])   ++s2;
        ia = (ia + 1) % Na;
        ib = (ib + 1) % Nb;
    }
    cout << s1 << ' ' << s2 << '\n';
    return 0;
}



//MyCommit
/*
#include<iostream>
using namespace std;
int main(){
    int N,Na,Nb;
    int a[201],b[201];
    int sum1=0,sum2=0;
    int W[5][5]={
         {0,0,1,1,0}
        ,{1,0,0,1,0}
        ,{0,1,0,0,1}
        ,{0,0,1,0,1}
        ,{1,1,0,0,0}
    };
    cin>>N>>Na>>Nb;
    for(int i=0;i<Na;++i){
        cin>>a[i];
    }
    for(int i=0;i<Nb;++i){
        cin>>b[i];
    }
    int n=0,m=0;
    for(int i=1;i<=N;++i){
        sum1+=W[a[n]][b[m]];
        sum2+=W[b[m]][a[n]];
        n++;    if(n==Na) n=0;
        m++;    if(m==Nb) m=0;
    }
    cout<<sum1<<" "<<sum2<<endl;


    return 0;
}
*/
