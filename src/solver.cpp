#include <stdexcept>

#include "solver.h"

SimpleIteration::SimpleIteration(const Matrix& A, const Vector& b, double tau, double epsilon, std::size_t max_steps)
    : A_(A), b_(b), tau_(tau), epsilon_(epsilon), max_steps_(max_steps), step_count_(0), converged_(false) {
  check();
}

void SimpleIteration::check() const {
  if (A_.rows() != A_.cols()) {
    throw std::invalid_argument("SimpleIteration requires a square matrix");
  }
  if (A_.rows() != b_.size()) {
    throw std::invalid_argument("SimpleIteration: matrix and vector sizes do not match");
  }
  if (A_.empty()) {
    throw std::invalid_argument("SimpleIteration: empty system");
  }
  if (tau_ == 0.0) {
    throw std::invalid_argument("SimpleIteration: tau must be nonzero");
  }
  if (epsilon_ <= 0.0) {
    throw std::invalid_argument("SimpleIteration: epsilon must be positive");
  }
  if (max_steps_ == 0) {
    throw std::invalid_argument(
        "SimpleIteration: max_iterations must be positive");
  }
}

Vector SimpleIteration::solve() {
  return solve(Vector(b_.size(), 0.0));
}

Vector SimpleIteration::solve(Vector x) {
  if (x.size() != b_.size()) {
    throw std::invalid_argument("SimpleIteration: initial guess has the wrong size");
  }
  converged_ = false;
  step_count_ = 0;
  for (std::size_t k = 0; k < max_steps_; ++k) {
    Vector res = A_ * x - b_;
    Vector x_next = x - tau_ * res;
    Vector delta = x_next - x;
    x = x_next;
    step_count_ = k + 1;
    if (delta.norm() < epsilon_) {
      converged_ = true;
      break;
    }
  }
  return x;
}

std::size_t SimpleIteration::step_count() const {
  return step_count_;
}

bool SimpleIteration::converged() const {
  return converged_;
}
