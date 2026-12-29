/*
Chapter 8 - Geometry Find Convex Hull
Khó
GEOMETRY
Given a set of points P1, P2, ..., Pn on the plane: point Pi has coordinate (xi,yi).
Compute the convex hull of the given points: The convex hull is a subset of the given points that forms a convex polygon that contains all the given points.

Input
Line 1: contains a positive integer n (3 <= n <= 100000)
Line i+1 (i = 1, 2, ..., n): contains 2 integers xi, yi (-1000 <= xi, yi <= 1000)

Output 
Line 1: writes the number of points of the convex hull found 
Subsequent lines, each line contains 2 integers which are the x-coordinate and y-coordinate of a point of the convex hull found 

Example 
Input 
6
4 5
5 3
5 6
2 5
8 7
3 7

Output
4
5 3
8 7
3 7
2 5 
*/