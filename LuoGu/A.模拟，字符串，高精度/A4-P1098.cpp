//
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool sameType(char x, char y) {
    bool dx = (x >= '0' && x <= '9'), dy = (y >= '0' && y <= '9');
    bool lx = (x >= 'a' && x <= 'z'), ly = (y >= 'a' && y <= 'z');
    bool ux = (x >= 'A' && x <= 'Z'), uy = (y >= 'A' && y <= 'Z');
    return (dx && dy) || (lx && ly) || (ux && uy);
}

int main() {
    int p1, p2, p3;
    string s;
    cin >> p1 >> p2 >> p3;
    cin >> s;

    string ans;
    int n = (int)s.size();      //C风格强制类型转换
    for (int i = 0; i < n; ++i) {
        if (s[i] != '-') { ans += s[i]; continue; }

        if (i == 0 || i == n - 1) { ans += '-'; continue; }    //首尾出现'-'不用管
        char l = s[i - 1], r = s[i + 1];
        if (!sameType(l, r) || l >= r) { ans += '-'; continue; } //不符合要求的'-'不用展开

        int gap = r - l - 1;
        if (gap == 0) continue;            // 如 a-b，'-' 消失

        if (p1 == 3) {
            ans.append(gap * p2, '*');     // 全部填 '*'
            //在 C++ 里，append 是 std::string 的成员函数，
            //作用是：在字符串末尾追加内容，并返回当前字符串的引用（std::string&）。
            continue;
        }

        string mid;
        for (char c = l + 1; c < r; ++c) {
            char ch = c;
            if (p1 == 1 && ch >= 'A' && ch <= 'Z') ch += 32;  // 变小写
            if (p1 == 2 && ch >= 'a' && ch <= 'z') ch -= 32;  // 变大写
            for (int k = 0; k < p2; ++k) mid += ch;
        }
        if (p3 == 2) reverse(mid.begin(), mid.end());
        ans += mid;
    }
    cout << ans << '\n';
    return 0;
}



//nycode
//压根没实现功能，
//思路是原字符串上改，但是添加元素会导致下标混乱，越改越乱
/*
#include<iostream>
#include<string>
#include<algorithm>
using namespace std;



int main(){
    
    int p1,p2,p3;
    string s,x;
    cin>>p1>>p2>>p3;
    cin>>s;

    int index;
    while(s.find('-')){
        if((s[s.find('-')+1]-'0')-(s[s.find('-')-1]-'0')==1){
            s.erase(s.find('-'),1);
        }
        else{
            index=s.find('-');
            char start=s[index-1];
            char end=s[index+1];
            for(char i=start+'1';i<end;++i){
                x+=i;
            }
            if(p3==2)   reverse(x.begin(), x.end());
            if(p1==1){
                for(auto i=x.begin();i<=x.end();++i){
                    if(x[int(i)]>='A'&&x[i]<='Z')    x[i]-='32';
                }
            }
            else(p1==2){
                for(auto i=x.begin();i<=x.end();++i){
                    if(x[i]>='a'&&x[i]<='z')    x[i]+='32';
                }
            }
            else(p1==3){
                for(auto i=x.begin();i<=x.end();++i){
                    x[i]='*';
                }
            }


            s.erase(s.find('-'),1);
        }

        
    }

    




    return 0;
}
*/
