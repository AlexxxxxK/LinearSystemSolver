#pragma once

#include <cstddef>
#include "matrix.h"
#include "vector.h"

class SimpleIteration {
 private:
  Matrix A_;
  Vector b_;
  double tau_;
  double epsilon_;
  std::size_t max_steps_;
  std::size_t step_count_;
  bool converged_;

  void check() const;
 public:
  SimpleIteration(const Matrix& A, const Vector& b, double tau, double epsilon, std::size_t max_steps);

  Vector solve();
  Vector solve(Vector x_0);

  std::size_t step_count() const;
  bool converged() const;
};

