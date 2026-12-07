#include <iostream>

#include "matrix.h"
#include "solver.h"
#include "vector.h"
int main() {
  Matrix A = {{4.0, 1.0, 0.0},
              {1.0, 4.0, 1.0},
              {0.0, 1.0, 4.0}};
  //x_exact = {1.0, 2.0, 3.0};
  Vector b = Vector(A.rows());
  const double tau = 0.2;
  const double epsilon = 1e-8;
  const std::size_t max_iterations = 1000;
  SimpleIteration solver(A, b, tau, epsilon, max_iterations);
  Vector x = solver.solve();
  Vector residual = A * x - b;
  std::cout << "A =\n" << A << "\n\n";
  std::cout << "b = " << b << "\n";
  //std::cout << "exact x = " << x_exact << "\n";
  std::cout << "computed x = " << x << "\n";
  //std::cout << "residual = " << residual << "\n";
  std::cout << "||residual|| = " << residual.norm() << "\n";
  //std::cout << "||x - exact|| = " << (x - x_exact).norm() << "\n";
  std::cout << "iterations = " << solver.step_count() << "\n";
  std::cout << "converged = " << (solver.converged() ? "yes" : "no") << "\n";
  return 0;
  }