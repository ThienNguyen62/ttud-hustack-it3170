/*
Range Minimum Query
Khó
Given a sequence of n integers a[0], ..., a[n - 1].
Let rmq(i, j) be the minimum of a[i], a[i + 1], ..., a[j].
Given m pairs (i[1], j[1]), ..., (i[m], j[m]), compute the sum
Q = rmq(i[1], j[1]) + ... + rmq(i[m], j[m]).

Input
Line 1: contains n (1 <= n <= 10^6).
Line 2: contains a[0], ..., a[n - 1] (1 <= a[i] <= 10^6).
Line 3: contains m (1 <= m <= 10^6).
Line k + 3 (k = 1, ..., m): contains i[k] and j[k] (0 <= i[k] < j[k] < n).

Output
Write the value Q
Example
Input
16
2 4 6 1 6 8 7 3 3 5 8 9 1 2 6 4
4
1 5
0 9
1 15
6 10

Output
6
*/

/* RMQ TRUY VẤN GIÁ TRỊ NHỎ NHẤT TRONG MỘT ĐOẠN CỦA MẢNG
Đọc dãy n số và m truy vấn đoạn [i, j], đánh số từ 0.
Với mỗi truy vấn, lấy giá trị nhỏ nhất trong đoạn. In một số duy nhất
là tổng các giá trị nhỏ nhất của tất cả truy vấn.
*/

#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> tree(2 * n);
    for (int i = 0; i < n; ++i) {
        cin >> tree[n + i];
    }
    // tính các nút cha
    for (int node = n - 1; node > 0; --node) {
        tree[node] = min(tree[2 * node], tree[2 * node + 1]);
    }

    int queries;
    cin >> queries;
    long long total = 0;
    for (int query = 0; query < queries; ++query) {
        int left, right;
        cin >> left >> right;
        left += n;
        right += n + 1;
        int minimum = numeric_limits<int>::max();
        // nút chẵn con trái, nút lẻ con phải
        while (left < right) {
            // kiểm tra biên trái 
            if (left % 2 == 1) {
                minimum = min(minimum, tree[left++]);
            }
            if (right % 2 == 1) {
                minimum = min(minimum, tree[--right]);
            }
            left /= 2;
            right /= 2;
        }
        total += minimum;
    }
    std::cout << total << '\n';
}

/*
cách 1: duyệt trực tiếp từng đoạn
vd
a = [5, 2, 8, 1, 7, 3]
i = 1
j = 4
tìm min
int minimum = INT_MAX;

for (int k = i; k <= j; k++) {
    minimum = min(minimum, a[k]);
}
Mảng không thay đổi. Tại sao mỗi truy vấn lại phải tìm giá trị nhỏ nhất từ đầu? 
Có thể tính trước giá trị nhỏ nhất của những đoạn nhỏ rồi ghép chúng lại không?   

Giá trị nhỏ nhất của một đoạn lớn bằng min của hai đoạn nhỏ tạo thành nó.
vd
a = [5, 2, 8, 1, 7, 3]
Đoạn trái: [5, 2, 8] → min = 2
Đoạn phải: [1, 7, 3] → min = 1
đây là ý tưởng của segment tree
là cấu trúc chua mảng thành nhiều đoạn nhỏ, lưu thông tin tổng hợp của từng đoạn

trong chương trình có điểm đặc biệt, thay vì tạo cây bằng đệ quy, lưu cây bằng vector

nhớ con trái = 2i
con phải = 2i +1
cha = [i/2]





*/
// dung brute force
#include<bits/stdc++.h>
using namespace std;
int main ()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    vector <int> a(n);
    for (int i =0;i<n;i++)
    {
        cin>>a[i];
    }
    int m;
    cin>>m;
    long long total =0;
    while (m--) // sau mỗi lần kiểm tra điều kiện thì giảm m đi một
    {
        int left,right;
        cin>>left>>right;
        int minimum = INT_MAX;
        for (int k =left; k<= right;k++)
        {
            minimum = min(minimum, a[k]);
        }
        total += minimum;
    }
    cout<< total;
    return 0;
}