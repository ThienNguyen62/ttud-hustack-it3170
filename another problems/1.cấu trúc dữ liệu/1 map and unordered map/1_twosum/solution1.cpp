/*
You are given an array of integers nums and an integer target, return indices of the two numbers such 
that they add up to target.
You may assume that each input would have exactly one solution, and you may not use the same element twice.
You can return the answer in any order.
Example 1:
Input: nums = [2,7,11,15], target = 9
Output: [0,1]
Explanation:
The sum of nums[0] and nums[1] is 2 + 7 = 9, which equals the target. Therefore, 
the indices [0, 1] are returned.

Example 2:
Input: nums = [3,2,4], target = 6
Output: [1,2]
Explanation:
The sum of nums[1] and nums[2] is 2 + 4 = 6, which equals the target. Therefore, the indices [1, 2] 
are returned.

Example 3:
Input: nums = [3,3], target = 6
Output: [0,1]
Explanation:
The sum of nums[0] and nums[1] is 3 + 3 = 6, which equals the target. Therefore, the indices [0, 1] 
are returned.
Constraints:

2 <= nums.length <= 104
-109 <= nums[i] <= 109
-109 <= target <= 109
Only one valid answer exists.
 

Follow-up: Can you come up with an algorithm that is less than O(n2) time complexity?*/


/* cho một mảng số nguyên nums và một số nguyên target
tìm chỉ số của hai phần tử có tổng bằng target
ứng dụng: tìm hai đối tượng thỏa mãn một điều kiện tổng cho trước

ví dụ có ngân sách A và một danh sách sản phẩm. muốn tìm hai sản phẩm có tổng giá bằng đúng ngân sách
ngoài ra bài toán có thể ứng dụng trong đối chiếu giao dịch tài chính
tìm hai kiện hàng có tổng khối lượng nhất định hoạt ghép cặp dữ liệu theo điều kiện

+ phân tích constraints
tìm hai phần tử -> có thể dùng vòng lặp
tổng bằng target-> có thể tìm phần bù
mảng chưa sắp xếp -> không dùng binary search
trả về chỉ số -> cần bảo toàn vị trí ban đầu
n tối đa 10000 0> nên hướng tới o(n)

có thể phát triển lời giải theo ba hướng 
brute force -> sort + two pointers -> hash map

*/



// dùng brute force
// nums[i] +nums[j] = target

#include <iostream>
#include <vector>
using namespace std;
// có thể dùng pair<int,int> để trả về hai số nguyên
vector<int> solution1(vector<int>& nums, int target) {
    int n = nums.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] + nums[j] == target) {
                return {i, j};
            }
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

    vector<int> result = solution1(nums, target);

    if (!result.empty()) {
        cout << result[0] << " " << result[1];
    } else {
        cout << -1;
    }

    return 0;
}