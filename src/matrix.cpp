#include "matrix.h"

#include <iostream>
#include <stdexcept>

Matrix::Matrix(std::size_t rows, std::size_t cols, double value) : data_(rows, std::vector<double>(cols, value)) {}
Matrix::Matrix(std::initializer_list<std::initializer_list<double>> values) {
  data_.reserve(values.size());
  std::size_t column_count = 0; 
  bool first_row = true;
  for (const auto& row : values) {
    if (first_row) {
      column_count = row.size();
      first_row = false;
    }
    else if (row.size() != column_count) {
      throw std::invalid_argument("Matrix rows must have the same number of columns");
    }
    data_.emplace_back(row);
  }
}

Matrix Matrix::Identity(std::size_t size) {
  Matrix result(size, size, 0.0);
  for (std::size_t i = 0; i < size; ++i) {
    result(i, i) = 1.0;
  }
  return result;
}

std::size_t Matrix::rows() const {
  return data_.size();
}

std::size_t Matrix::cols() const {
  return data_.empty() ? 0 : data_.front().size();
}

bool Matrix::empty() const {
  return data_.empty() || data_.front().empty();
}

void Matrix::check_index(std::size_t row, std::size_t col) const {
  if (row >= rows() || col >= cols()) {
    throw std::out_of_range("Matrix index is out of range");
  }
}

double& Matrix::operator()(std::size_t row, std::size_t col) {
  check_index(row, col);
  return data_[row][col];
}

const double& Matrix::operator()(std::size_t row, std::size_t col) const {
  check_index(row, col);
  return data_[row][col];
}

Vector Matrix::operator*(const Vector& vector) const {
  if (cols() != vector.size()) {
    throw std::invalid_argument("Matrix-vector size mismatch");
  }
  Vector result(rows(), 0.0);
  for (std::size_t i = 0; i < rows(); ++i) {
    double sum = 0.0;
    for (std::size_t j = 0; j < cols(); ++j) {
      sum += data_[i][j] * vector[j];
    }
    result[i] = sum;
  }
  return result;
}

Matrix& Matrix::operator*=(double scalar) {
  for (auto& row : data_) {
    for (double& value : row) {
      value *= scalar;
    }
  }
  return *this;
}

Matrix Matrix::operator*(const Matrix& other) const {
  if (cols() != other.rows()) {
    throw std::invalid_argument("Matrix size mismatch");
  }
  Matrix result(rows(), other.cols(), 0.0);
  for (std::size_t i = 0; i < rows(); ++i) {
    for (std::size_t j = 0; j < other.cols(); ++j) {
      double sum = 0.0;
      for (std::size_t k = 0; k < cols(); ++k) {
        sum += data_[i][k] * other.data_[k][j];
      }
      result.data_[i][j] = sum;
    }
  }
  return result;
}   

Matrix operator*(Matrix matrix, double scalar) {
  matrix *= scalar;
  return matrix;
}

Matrix operator*(double scalar, Matrix matrix) {
  matrix *= scalar;
  return matrix;
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
  for (std::size_t i = 0; i < matrix.rows(); ++i) {
    os << '[';
    for (std::size_t j = 0; j < matrix.cols(); ++j) {
      if (j != 0) {
        os << ' ';
      }
      os << matrix.data_[i][j];
    }
    os << ']';
    if (i + 1 != matrix.rows()) {
      os << '\n';
    }
  }
  return os;
}
