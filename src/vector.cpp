#include "vector.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

Vector::Vector(std::size_t size, double value) : data_(size, value) {}

Vector::Vector(std::initializer_list<double> values) : data_(values) {}

std::size_t Vector::size() const {
  return data_.size();
}

bool Vector::empty() const {
  return data_.empty();
}

double& Vector::operator[](std::size_t index) {
  if (index >= data_.size()) {
    throw std::out_of_range("Index is out of range");
  }
  return data_[index];
}

const double& Vector::operator[](std::size_t index) const {
  if (index >= data_.size()) {
    throw std::out_of_range("Index is out of range");
  }
  return data_[index];
}

void Vector::check_size(const Vector& other) const {
  if (data_.size() != other.data_.size()) {
    throw std::invalid_argument(std::string("size mismatch"));
  }
}

Vector& Vector::operator+=(const Vector& other) {
  check_size(other);
  for (std::size_t i = 0; i < data_.size(); ++i) {
    data_[i] += other.data_[i];
  }
  return *this;
}

Vector& Vector::operator-=(const Vector& other) {
  check_size(other);
  for (std::size_t i = 0; i < data_.size(); ++i) {
    data_[i] -= other.data_[i];
  }
  return *this;
}

Vector& Vector::operator*=(double num) {
  for (double& value : data_) {
    value *= num;
  }
  return *this;
}

double Vector::scalar_product(const Vector& other) const {
  check_size(other);
  double sum = 0.0;
  for (std::size_t i = 0; i < data_.size(); ++i) {
    sum += data_[i] * other.data_[i];
  }
  return sum;
}

double Vector::norm() const {
  return std::sqrt(scalar_product(*this));
}

Vector operator+(Vector left, const Vector& right) {
  left += right;
  return left;
}

Vector operator-(Vector left, const Vector& right) {
  left -= right;
  return left;
}

Vector operator*(Vector vector, double scalar) {
  vector *= scalar;
  return vector;
}

Vector operator*(double scalar, Vector vector) {
  vector *= scalar;
  return vector;
}

Vector operator-(Vector vector) {
  vector *= -1.0;
  return vector;
}

std::ostream& operator<<(std::ostream& os, const Vector& vector) {
  os << '[';
  for (std::size_t i = 0; i < vector.size(); ++i) {
    if (i != 0) {
      os << ' ';
    }
    os << vector.data_[i];
  }
  os << ']';
  return os;
}
