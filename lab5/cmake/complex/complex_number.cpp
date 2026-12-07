#include "complex_number.hpp"

#include <complex>
#include <stdexcept>

namespace lab5 {
ComplexNumber add(ComplexNumber left, ComplexNumber right) {
    return {left.real + right.real, left.imaginary + right.imaginary};
}

ComplexNumber subtract(ComplexNumber left, ComplexNumber right) {
    return {left.real - right.real, left.imaginary - right.imaginary};
}

ComplexNumber multiply(ComplexNumber left, ComplexNumber right) {
    return {
        left.real * right.real - left.imaginary * right.imaginary,
        left.real * right.imaginary + left.imaginary * right.real
    };
}

ComplexNumber divide(ComplexNumber left, ComplexNumber right) {
    if (right.real == 0 && right.imaginary == 0) {
        throw std::domain_error("Division by zero");
    }
    const std::complex<double> numerator(left.real, left.imaginary);
    const std::complex<double> denominator(right.real, right.imaginary);
    const auto result = numerator / denominator;
    return {result.real(), result.imag()};
}
}
