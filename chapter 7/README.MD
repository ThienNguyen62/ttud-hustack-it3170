# KMP – Knuth–Morris–Pratt

## 1. Tổng quan

KMP là thuật toán tìm kiếm một chuỗi mẫu P (Pattern) bên trong chuỗi văn bản T (Text) một cách hiệu quả.

KMP có thể giúp xác định:

- P có xuất hiện trong T không?
- P xuất hiện bao nhiêu lần?
- P xuất hiện tại những vị trí nào?

## 2. Bản chất thuật toán

Brute Force thường phải so sánh lại những ký tự đã từng so sánh.

KMP tận dụng thông tin của những ký tự đã khớp để bỏ qua các phép so sánh không cần thiết.

KMP không lùi con trỏ trong T, chỉ điều chỉnh con trỏ trong P.

## 3. Kiến thức nền tảng

### 3.1. Prefix và Suffix

- Prefix (tiền tố): Phần bắt đầu của chuỗi.
- Suffix (hậu tố): Phần kết thúc của chuỗi.

KMP quan tâm đến trường hợp hai phần này giống nhau.

Ví dụ: chuỗi `abab`

| Độ dài | Prefix | Suffix |
|--------|--------|--------|
| 1      | a      | b      |
| 2      | ab     | ab     |
| 3      | aba    | bab    |

Prefix và Suffix giống nhau dài nhất là `ab`, có độ dài 2.

### 3.2. Mảng LPS

LPS (Longest Proper Prefix which is also Suffix) lưu độ dài tiền tố dài nhất đồng thời là hậu tố, không tính toàn bộ đoạn chuỗi đang xét.

LPS chỉ được xây dựng từ chuỗi mẫu P.

Ví dụ: P = "ababc"

| i | P[0..i] | Prefix = Suffix | LPS[i] |
|---|---------|-----------------|--------|
| 0 | a       | Không có        | 0      |
| 1 | ab      | Không có        | 0      |
| 2 | aba     | a               | 1      |
| 3 | abab    | ab              | 2      |
| 4 | ababc   | Không có        | 0      |

Kết quả:

```text
P   = a b a b c
LPS = 0 0 1 2 0
```

LPS giúp trả lời câu hỏi:

> Khi so sánh thất bại, có thể giữ lại bao nhiêu ký tự đã khớp?

## 4. Nguyên lý hoạt động

Sử dụng hai biến:

- i: Vị trí ký tự đang xét trong T.
- j: Số ký tự của P đã khớp.

Có ba trường hợp cần xử lý:

### Không khớp

Sử dụng LPS để thử một tiền tố ngắn hơn.

```cpp
while (j > 0 && T[i] != P[j])
    j = lps[j - 1];
```

### Khớp

Tăng số ký tự đã khớp.

```cpp
if (T[i] == P[j])
    j++;
```

### Tìm thấy toàn bộ mẫu

Ghi nhận kết quả và tiếp tục tìm kiếm.

```cpp
if (j == m) {
    ans++;
    j = lps[j - 1];
}
```

Không đặt j = 0 ngay sau khi tìm thấy mẫu vì các lần xuất hiện có thể chồng lên nhau.

Ví dụ:

```text
T = ababa
P = aba

Vị trí xuất hiện: 0, 2
Số lần xuất hiện: 2
```

## 5. Cấu trúc code mẫu

KMP gồm hai giai đoạn:

1. Xây dựng mảng LPS từ chuỗi P.
2. Sử dụng LPS để tìm kiếm P trong T.

### 5.1. Hàm xây dựng LPS

```cpp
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
```

Ý nghĩa:

- Không khớp: Thử tiền tố ngắn hơn.
- Khớp: Tăng độ dài tiền tố.
- Lưu kết quả: lps[i] = j.

### 5.2. Hàm tìm kiếm KMP

```cpp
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
```

### 5.3. Hàm main mẫu

```cpp
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string P, T;

    getline(cin, P);
    getline(cin, T);

    cout << KMP(T, P);

    return 0;
}
```

Thêm thư viện ở đầu chương trình:

```cpp
#include <bits/stdc++.h>
using namespace std;
```

Sử dụng getline() thay vì cin khi chuỗi chứa dấu cách.

## 6. Các dạng bài thường gặp

Giữ nguyên thuật toán KMP, thay đổi phần xử lý khi j == m.

| Yêu cầu | Cách xử lý |
|---------|------------|
| Kiểm tra P có tồn tại | return true; |
| Tìm vị trí xuất hiện đầu tiên | return i - m + 1; |
| Đếm số lần xuất hiện | ans++; |
| Lưu tất cả vị trí xuất hiện | result.push_back(i - m + 1); |

Cần thay đổi kiểu trả về và kết quả mặc định tương ứng với từng dạng bài.

### Kiểm tra P có tồn tại

- Kiểu trả về: bool.
- Tìm thấy: return true;
- Không tìm thấy: return false;

### Tìm vị trí xuất hiện đầu tiên

- Kiểu trả về: int.
- Tìm thấy: return i - m + 1;
- Không tìm thấy: return -1;

### Đếm số lần xuất hiện

```cpp
if (j == m) {
    ans++;
    j = lps[j - 1];
}
```

### Lưu tất cả vị trí xuất hiện

```cpp
vector<int> result;

// Bên trong vòng lặp KMP
if (j == m) {
    result.push_back(i - m + 1);
    j = lps[j - 1];
}
```

Vị trí xuất hiện được tính theo chỉ số bắt đầu từ 0.

Ngoài ra, mảng LPS còn được sử dụng trong các bài toán:

- Tìm tiền tố trùng hậu tố dài nhất.
- Tìm chu kỳ của chuỗi.
- Kiểm tra chuỗi có được tạo thành từ một mẫu lặp lại không.

## 7. Độ phức tạp

Gọi:

- n: Độ dài văn bản T.
- m: Độ dài chuỗi mẫu P.

| Công việc | Độ phức tạp |
|-----------|-------------|
| Xây dựng LPS | O(m) |
| Tìm kiếm | O(n) |
| Tổng thời gian | O(n + m) |
| Bộ nhớ phụ | O(m) |
| Brute Force | O(n * m) |

## 8. Ứng dụng thực tế

| Ứng dụng | T (Text) | P (Pattern) |
|----------|----------|-------------|
| Tìm kiếm văn bản | Nội dung tài liệu | Từ khóa |
| Tìm kiếm mã nguồn | Nội dung file code | Đoạn code |
| Phân tích log | Nhật ký hệ thống | Thông báo lỗi |
| Phân tích ADN | Chuỗi ADN | Mẫu ADN |
| An toàn thông tin | Chuỗi dữ liệu | Mẫu cần phát hiện |

## 9. Dấu hiệu nhận diện thuật toán

### Dựa vào từ khóa

| Keyword | Ý nghĩa |
|---------|---------|
| String Matching | So khớp chuỗi |
| Pattern | Chuỗi mẫu |
| Text | Văn bản |
| Occurrences | Số lần xuất hiện |
| Substring | Chuỗi con liên tiếp |
| Find all positions | Tìm tất cả vị trí xuất hiện |
| Prefix and Suffix | Tiền tố và hậu tố |
| Repeated Pattern | Mẫu lặp lại |

### Dựa vào constraints

| Giới hạn n, m | Phương pháp tham khảo |
|---------------|----------------------|
| <= 100 | Brute Force |
| <= 1.000 | Brute Force thường đủ |
| <= 10.000 | Cân nhắc KMP |
| <= 100.000 | KMP |
| <= 1.000.000 | KMP |

Cần xét tích n * m và giới hạn thời gian thực tế trước khi lựa chọn thuật toán.

### Lưu ý

- Substring: Chuỗi con liên tiếp.
- Subsequence: Dãy con không nhất thiết liên tiếp.

KMP dùng để tìm substring, không phải subsequence.

## 10. Kinh nghiệm khi đi thi

Nếu chưa nhớ KMP, có thể sử dụng:

- Brute Force: Thử so sánh tại từng vị trí.
- string::find(): Sử dụng hàm tìm kiếm có sẵn của C++.
- KMP: Khi cần đảm bảo hiệu quả với dữ liệu lớn.

Code sử dụng find():

```cpp
int ans = 0;
size_t pos = 0;

if (!P.empty()) {
    while ((pos = T.find(P, pos)) != string::npos) {
        ans++;
        pos++;
    }
}
```

find() không đảm bảo thời gian tuyến tính trong trường hợp xấu nhất.

## 11. Tổng kết – Kiến thức bắt buộc phải nhớ

- Bản chất: Tận dụng những ký tự đã khớp.
- Cấu trúc dữ liệu: Mảng LPS.
- Kỹ thuật: Hai con trỏ và tiền xử lý.
- Hai hàm chính: buildLPS() và KMP().
- Thời gian: O(n + m).
- Không lùi i, chỉ điều chỉnh j.

Ba thao tác quan trọng nhất:

```cpp
// Không khớp
while (j > 0 && T[i] != P[j])
    j = lps[j - 1];

// Khớp
if (T[i] == P[j])
    j++;

// Tìm thấy toàn bộ mẫu
if (j == m) {
    ans++;
    j = lps[j - 1];
}
```

Cách nhớ:

> Không khớp thì lùi j.
> Khớp thì tăng j.
> Khớp hết thì ghi nhận kết quả.
