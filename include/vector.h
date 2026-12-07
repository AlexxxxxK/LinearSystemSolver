#pragma once

#include <cstddef>
#include <utility>
#include <initializer_list>
#include <iostream>
#include <vector>

class Vector {

private:
  std::vector<double> data_;

  void check_size(const Vector& other) const;

public:
  std::size_t size() const;
  bool empty() const;
  Vector() = default;
  explicit Vector(std::size_t size, double value = 0.0);
  Vector(std::initializer_list<double> values);

  double& operator[](std::size_t index);
  const double& operator[](std::size_t index) const;

  Vector& operator+=(const Vector& other);
  Vector& operator-=(const Vector& other);
  Vector& operator*=(double scalar);
   
  double scalar_product(const Vector& other) const;
  double norm() const;
  friend std::ostream& operator<<(std::ostream& os, const Vector& vector);
};

Vector operator+(Vector lhs, const Vector& rhs);
Vector operator-(Vector lhs, const Vector& rhs);
Vector operator*(Vector vector, double scalar);
Vector operator*(double scalar, Vector vector);
Vector operator-(Vector vector);
