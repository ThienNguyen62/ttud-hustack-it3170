// đề bài ở solution 1
// cách 2 dùng sorting và two pointers

/*
vấn đề: ví mảng không có thứ tự, chúng ta không biết phần tử tiếp theo sẽ làm
tổng tăng hay giảm,do đó khó giảm các trường hợp không cần thiết

câu hỏi đặt ra: nếu sắp xếp mảng tăng dần, liệu chúng ta có thể tận dụng thứ tự để giảm số lần kiểm tra không

vấn đề: sau khi sắp xếp sẽ làm mất các chỉ số ban đầu
giải pháp: dùng pair <int,int>
*/


#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

vector<int> solution2(vector<int>& nums, int target) {
    int n = nums.size();

    // Luu gia tri va chi so ban dau
    vector<pair<int, int>> a;

    for (int i = 0; i < n; i++) {
        a.push_back({nums[i], i});
    }

    // Sap xep tang dan
    sort(a.begin(), a.end());

    // Khoi tao hai con tro
    int left = 0;
    int right = n - 1;

    while (left < right) {
        int sum = a[left].first + a[right].first;

        if (sum == target) {
            return {a[left].second, a[right].second};
        }
        else if (sum < target) {
            left++;
        }
        else {
            right--;
        }
    }

    return {};
}

int main() {
    int n, target;
    cin >> n >> target;

    vector<int> nums(n);

    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    vector<int> result = solution2(nums, target);

    if (!result.empty()) {
        cout << result[0] << " " << result[1];
    } else {
        cout << -1;
    }

    return 0;
}