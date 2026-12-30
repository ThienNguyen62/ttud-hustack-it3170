/*
Bridges and Articulation Points
Khó
Given an undirected graph containing N vertices and M edges, find all the articulation points and the bridges in the graph.
Input
The first line consists of two space-separated integers denoting N and M, 
M lines follow, each containing two space-separated integers X and Y denoting there is an edge between X and Y.
Output
One line consists of two integers denoting the number of articulation points and the number of bridges.
Example
Input
10 12
1 10
10 2
10 3
2 4
4 5
5 2
3 6
6 7
7 3
7 8
8 9
9 7
Output
4  3
*/

/*
đồ thị vô hướng gồm các đỉnh và các cạnh kết nối những đỉnh đó
cạnh cầu là cạnh mà khi xóa nó, số thành phần liên thông đồ thì tăng lên
đỉnh khớp là đỉnh mà khi xóa nó cùng tất cả các cạnh nối với nó, số thành phần liên thông tăng lên



*/

                   