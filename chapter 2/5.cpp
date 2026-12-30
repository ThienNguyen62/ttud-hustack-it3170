// /*
// Capacitaed Vehicle Routing
// Khó
// A fleet of K identical trucks having capacity Q need to be scheduled to delivery pepsi packages from a 
// central depot 0 to clients 1,2,…,n. Each client i requests d[i] packages. The distance from location 
// i to location j is c[i,j], 0≤i,j≤n. A delivery solution is a set of routes: each truck is associated 
// with a route, starting from depot, visiting some clients and returning to the depot for deliverying 
// requested pepsi packages such that:
// Each client is visited exactly by one route
// Total number of packages requested by clients of each truck cannot exceed its capacity
// Goal
// Find a solution having minimal total travel distance
// Note that: 
// There might be the case that a truck does not visit any client (empty route)
// The orders of clients in a route is important, e.g., routes 0 -> 1 -> 2 -> 3 -> 0 
// and 0 -> 3-> 2 -> 1 -> 0 are different.
// Input
// Line 1: n,K,Q (2≤n≤12,1≤K≤5,1≤Q≤50)
// Line 2: d[1],...,d[n](1≤d[i]≤10)
// Line i+3 (i=0,…,n): the i
// th
//  row of the distance matrix c (1≤c[i,j]≤30)
// Output
// Minimal total travel distance
// Example
// Input
// 4 2 15
// 7 7 11 2
// 0 12 12 11 14
// 14 0 11 14 14
// 14 10 0 11 12
// 10 14 12 0 13
// 10 13 14 11 0

// Output
// 70
// */


/*
Đọc số khách n, số xe K, tải trọng Q, nhu cầu từng khách và ma trận khoảng cách.
Mỗi xe được dùng phải xuất phát từ kho 0 rồi quay về kho. Mỗi khách được phục vụ
đúng một lần, tổng nhu cầu trên mỗi xe không quá Q và có thể để xe trống.
In tổng quãng đường nhỏ nhất.

nhiệm vụ của bạn là quyết định xe nào giao cho khách nào, và xe đi theo thứ tự nào để tổng
quãng đường của tất cả xe là ngắn nhất
*/

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, trucks, capacity;
    std::cin >> n >> trucks >> capacity;
    std::vector<int> demand(n);
    for (int& value : demand) {
        std::cin >> value;
    }
    std::vector<std::vector<int>> distance(n + 1, std::vector<int>(n + 1));
    for (auto& row : distance) {
        for (int& value : row) {
            std::cin >> value;
        }
    }

    const int states = 1 << n;
    const int inf = 1000000000;
    std::vector<int> load(states);
    std::vector<int> routeCost(states, inf);
    std::vector<std::vector<int>> path(states, std::vector<int>(n, inf));

    // path[mask][last] là chi phí từ kho qua nhóm khách mask và kết thúc tại last.
    for (int mask = 1; mask < states; ++mask) {
        const int first = __builtin_ctz(static_cast<unsigned>(mask));
        load[mask] = load[mask & (mask - 1)] + demand[first];
        if (load[mask] > capacity) {
            continue;
        }
        for (int last = 0; last < n; ++last) {
            const int bit = 1 << last;
            if ((mask & bit) == 0) {
                continue;
            }
            const int previous = mask ^ bit;
            if (previous == 0) {
                path[mask][last] = distance[0][last + 1];
            } else {
                for (int from = 0; from < n; ++from) {
                    if (previous & (1 << from)) {
                        path[mask][last] = std::min(path[mask][last],
                                                   path[previous][from] + distance[from + 1][last + 1]);
                    }
                }
            }
            routeCost[mask] = std::min(routeCost[mask],
                                       path[mask][last] + distance[last + 1][0]);
        }
    }

    std::vector<int> best(states, inf);
    best[0] = 0;
    for (int used = 0; used < trucks; ++used) {
        std::vector<int> next = best;
        for (int mask = 1; mask < states; ++mask) {
            // Xét tuyến chứa khách có bit thấp nhất để tránh hoán vị các xe.
            const int anchor = mask & -mask;
            const int others = mask ^ anchor;
            for (int subset = others;; subset = (subset - 1) & others) {
                const int route = subset | anchor;
                if (routeCost[route] != inf) {
                    next[mask] = std::min(next[mask], best[mask ^ route] + routeCost[route]);
                }
                if (subset == 0) {
                    break;
                }
            }
        }
        best.swap(next);
    }

    std::cout << (best.back() == inf ? -1 : best.back()) << '\n';
}


/*giải thích input output
4 2 15
7 7 11 2
0 12 12 11 14
14 0 11 14 14
14 10 0 11 12
10 14 12 0 13
10 13 14 11 0

n = 4   → Có 4 khách hàng
K = 2   → Có 2 xe tải
Q = 15  → Mỗi xe chở tối đa 15 thùng
dòng 2
Khách 1: 7 thùng
Khách 2: 7 thùng
Khách 3: 11 thùng
Khách 4: 2 thùng
bảng khoảng cách

Đi từ ↓ / Đến →	Kho 0	Khách 1	Khách 2	Khách 3	Khách 4
Kho 0	                    0	12	12	11	14
Khách 1	                    14	0	11	14	14
Khách 2                  	14	10	0	11	12
Khách 3	                    10	14	12	0	13
Khách 4	                    10	13	14	11	0

những điều kiện cần tuần thủ
mỗi xe được giao đúng 1 lần
không xe nào vượt tải trọng
một khách không thể hai xe cùng giao
không được bỏ qua khách
xe xuất phát và quay về kho
không bắt buộc dùng tất cả xe


khi gặp vấn đề n rất nhỏ
khoảng 10-20 nhưng yêu cầu tìm phương án tối ưu nhất trong rất nhiều
caachs sắp xếp ,hãy nghĩ đến
*/
// dùng backtracking và quay lui
#include<bits/stdc++.h>
using namespace std;

int n,K,Q;
int d[13];
int c[13][13];

bool visited[13];
int ans =INT_MAX;

void Try (int truck, int last,int load, int cnt,int cost)
{
    // 1 cắt nhánh không thể tốt hơn đáp án
    if (cost >= ans)
    {
        return;
    }
    // 2 đã phục vụ hết khách hàng
    if (cnt == n)
    {
        ans =min (ans,cost +c[last][0]);
        return;
    }
    // 3 thử đi đến từng khách hàng
    for (int i =1;i<= n;i ++)
    {
        if (!visited[i] && load +d[i] <= Q)
        {
            visited[i] = true;
            Try (truck,i,load+d[i],cnt+1,cost+c[last][i]);
            visited[i]= false;
        }
    }
    // 4 quay về kho sử dụng xe tiếp theo
    if (last != 0 && truck <K)
    {
        Try(truck +1, 0 ,0,cnt, cost + c[last][0]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> K >> Q;

    for (int i = 1; i <= n; i++)
        cin >> d[i];

    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++)
            cin >> c[i][j];

    Try(1, 0, 0, 0, 0);

    cout << (ans == INT_MAX ? -1 : ans);

    return 0;
}

















