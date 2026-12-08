#pragma once

#include "vector.h"

#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <vector>


class Matrix {

private:
  std::vector<std::vector<double>> data_;

  void check_index(std::size_t row, std::size_t col) const;

public:
  Matrix() = default;
  Matrix(std::size_t rows, std::size_t cols, double value = 0.0);
  Matrix(std::initializer_list<std::initializer_list<double>> values);
  static Matrix Identity(std::size_t size);
  std::size_t rows() const;
  std::size_t cols() const;
  bool empty() const;

  double& operator()(std::size_t row, std::size_t col);
  const double& operator()(std::size_t row, std::size_t col) const;

  Vector operator*(const Vector& vector) const;
  Matrix& operator*=(double scalar);
  Matrix operator*(const Matrix& other) const;
  friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
};

Matrix operator*(Matrix matrix, double scalar);
Matrix operator*(double scalar, Matrix matrix);
