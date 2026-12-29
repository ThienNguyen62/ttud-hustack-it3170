/*
Chapter 8 - Geometry check points inside convex hull
Khó
Given a sequence of points P1, P2, ...,  Pn. Given K point T1, T2, ..., Tk. Write a program to check if P1, P2, . . ., Pn form a convex hull C and the points Ti (i = 1,...,K) is inside the convex hull C.

Input
Line 1: contains a positive integer n (3 <= n <= 10000)
Line i+1 (i = 1, 2, ..., n): contains 2 integer xi, yi which are x,y-coordinate of point Pi (-1000 <= xi,yi <= 1000)
Line n+2: contains apositive integer K (1 <= K <= 100000)
Line k+n+2 (k= 1, 2, ..., K): contains 2 integer xk, yk which are x,y-coordiate of Tk (-1000 <= xk, yk <= 1000)

Output
Line k writes 1 if P1, ..., Pn forms a convex hull and point Tk is  inside that convex hull, and writes 0, otherwise. 

Example
Input 
4
5 6
3 7
2 5
5 3
4
8 7
4 5
3 7
0 0 

Output 
0
1
1
0
*/