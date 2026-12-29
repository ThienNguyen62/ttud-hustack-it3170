/*
Chapter 8 - Geometry - Check convex hull
Trung bình
GEOMETRY
Given a sequence of n points on the plane (each point has an integer coordinate) P1(x1, y1), P2(x2,y2), . . ., Pn(xn,yn). Write a program to check if the given points form a convex hull.

Input
Line 1: contains a positive integer T which is the number of test case (1 <= T <= 20)
Subsequent lines are testcase, each testcase has the folowwing format:
Line 1: contains a positive integer n (3 <= n <= 500)
Line i+1 (i = 1, 2, ..., n): contains 2 integers xi, yi (-1000 <= xi,yi <= 1000) 

Output
Line t (t = 1, 2, ..., T): contains 1 if the answer of the tth testcase is YES and contains 0, otherwise.


Example
Input 
2
5
5 6
2 5
3 7
5 3
8 7
4
2 5
5 3
8 7
3 7

Output 
0
1
*/