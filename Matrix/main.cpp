#include <iostream>
#include "Matrix.h"


int main() {

	using std::cin;
	using std::cout;

	Matrix<int> m1(4, 6);
	cin >> m1;

	Matrix<int> m2 = m1;
	int 		max = m2.findMax();

	m2[2][3] = max;
	cout << m2;
}