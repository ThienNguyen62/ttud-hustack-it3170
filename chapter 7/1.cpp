/*
Chapter 7 - String Matching
Trung bình
Đã giải
Given a string T and a pattern P which is also a string. Find the number of occurrences of P in T.
Input
Line 1: contains string P (length is less than or equals to 10^5)
Line 2: contains the string T (length is less than or equals to 10^6)
Output
Write the number of occurrences of P in T
Exmple
Input
computer
There are so many kinds of computers today including high performance computers, laptop computers. Mobile phones are also computers
Output
4
*/

/*
đề cho 2 chuỗi P có độ dài 10^5 và T văn bản cần tìm chuỗi P dài 10^6
yêu cầu đếm số lần chuỗi P xuất hiện trong T
*/
// cách 1 vét cạn
#include<bits/stdc++.h>
using namespace std;
int main ()
{
    string P,T;
    getline(cin, P);
    getline(cin, T);

    int n =T.length();
    int m =P.length();
    int ans =0;
    for(int i=0;i<n-m;i++)
    {
        bool match =true;
        for(int j=0;j<m;j++)
        {
            if(T[i+j] != P[j])
            {
                match=false;
                break;
            }
        }
        if (match)
        ans++;
    }
    cout<<ans;
    return 0;
}

// cách 2 dùng hàm sẵn
#include<bits/stdc++.h>
using namespace std;
int main ()
{
    string P,T;
    getline(cin,P);
    getline(cin, T);
    int ans =0;
    size_t pos = 0;
    while(true)
    {
        pos=T.find(P, pos);
        if(pos== string::npos)
        {
            break;
        }
        ans++;
        pos++;
    }
    cout<<ans;
    return 0;
}
// cách 3 tối ưu nhất dùng kmp
#include<bits/stdc++.h>
using namespace std;

#include <bits/stdc++.h>
using namespace std;

// Xây dựng mảng LPS
vector<int> buildLPS(const string &P) {
    int m = P.size();
    vector<int> lps(m, 0);

    int j = 0;

    for (int i = 1; i < m; i++) {
        while (j > 0 && P[i] != P[j]) {
            j = lps[j - 1];
        }

        if (P[i] == P[j]) {
            j++;
        }

        lps[i] = j;
    }

    return lps;
}

// Đếm số lần P xuất hiện trong T
int KMP(const string &T, const string &P) {
    int n = T.size();
    int m = P.size();

    if (m == 0 || m > n)
        return 0;

    vector<int> lps = buildLPS(P);

    int j = 0;
    int ans = 0;

    for (int i = 0; i < n; i++) {
        while (j > 0 && T[i] != P[j]) {
            j = lps[j - 1];
        }

        if (T[i] == P[j]) {
            j++;
        }

        if (j == m) {
            ans++;
            j = lps[j - 1];
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string P, T;

    getline(cin, P);
    getline(cin, T);

    cout << KMP(T, P);

    return 0;
}