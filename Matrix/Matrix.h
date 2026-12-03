#pragma once

#include <iostream>
#include <algorithm>
#include <string>
#include <sstream>

template <class T>
class Matrix {
private:
	int m_row;
	int m_col;
	T** m_data;

	void allocate(int row, int col);
	void deallocate();
public:
	Matrix();
	Matrix(int row, int col);
	Matrix(const Matrix& other);
	~Matrix();

	Matrix& operator = (Matrix other);

	T* operator [] (int index);
	const T* operator [] (int index) const;

	T findMax() const;

	template <class U>
	friend std::istream& operator >> (std::istream& is, Matrix<U>& other);

	template <class U>
	friend std::ostream& operator << (std::ostream& os, const Matrix<U>& other);
};

template <class T>
void Matrix<T>::allocate(int row, int col) {
	if (row > 0 && col > 0) {
		m_row = row;
		m_col = col;

		m_data = new T*[m_row];
		for (int i = 0; i < m_row; ++i) {
			m_data[i] = new T[m_col]();
		}
	}
	else {
		m_row = 0;
		m_col = 0;
		m_data = nullptr;
	}
}

template <class T>
void Matrix<T>::deallocate() {
	for (int i = 0; i < m_row; ++i) {
		delete[] m_data[i];
	}
	delete[] m_data;
}

template <class T>
Matrix<T>::Matrix() : m_row(0), m_col(0), m_data(nullptr) { }

template <class T>
Matrix<T>::Matrix(int row, int col) {
	allocate(row, col);
}

template <class T>
Matrix<T>::Matrix(const Matrix& other) {
	allocate(other.m_row, other.m_col);

	for (int i = 0; i < m_row; ++i) {
		std::copy(other.m_data[i], other.m_data[i] + m_col, m_data[i]);
	}
}

template <class T>
Matrix<T>::~Matrix() {
	deallocate();
}

template <class T>
Matrix<T>& Matrix<T>::operator = (Matrix other) {
	std::swap(m_row, other.m_row);
	std::swap(m_col, other.m_col);
	std::swap(m_data, other.m_data);
	return *this;
}

template <class T>
T Matrix<T>::findMax() const{
	if (m_row == 0 || m_col == 0) return T();
	T maxVal = m_data[0][0];

	for (int i = 0; i < m_row; ++i) {
		for (int j = 0; j < m_col; ++j) {
			if (m_data[i][j] > maxVal) {
				maxVal = m_data[i][j];
			}
		}
	}

	return maxVal;
}

template <class T>
T* Matrix<T>::operator [] (int index) {
	return m_data[index];
}

template <class T>
const T* Matrix<T>::operator [] (int index) const{
	return m_data[index];
}

template<class U>
std::istream& operator >> (std::istream& is, Matrix<U>& other) {
	std::string line;
	for (int i = 0; i < other.m_row; ++i) {
		for (int j = 0; j < other.m_col; ++j) {
			do{
				std::cout << "Enter the element [" << i << "][" << j << "]: ";
				getline(is, line);
			} while (!(std::stringstream(line) >> other.m_data[i][j]));
		}
	}
	return is;
}

template <class U>
std::ostream& operator << (std::ostream& os, const Matrix<U>& other) {
	for (int i = 0; i < other.m_row; ++i) {
		for (int j = 0; j < other.m_col; ++j) {
			os << other.m_data[i][j] << ' ';
		}
		os << "\n";
	}
	return os;
}



