#include "complex_number.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

using lab5::ComplexNumber;

bool demonstrate(const char* operation, ComplexNumber result, ComplexNumber expected) {
    std::cout << operation << ": " << result.real
              << (result.imaginary >= 0 ? " + " : " - ")
              << std::abs(result.imaginary) << "i\n";
    return std::abs(result.real - expected.real) < 1e-10
        && std::abs(result.imaginary - expected.imaginary) < 1e-10;
}

int main() {
    const ComplexNumber left{3, 2};
    const ComplexNumber right{1, -4};
    const bool sum = demonstrate("add", lab5::add(left, right), {4, -2});
    const bool difference = demonstrate("subtract", lab5::subtract(left, right), {2, 6});
    const bool product = demonstrate("multiply", lab5::multiply(left, right), {11, -10});
    const bool quotient = demonstrate("divide", lab5::divide(left, right), {-5.0 / 17, 14.0 / 17});

    try {
        lab5::divide(left, {0, 0});
        std::cerr << "Expected division by zero to fail\n";
        return 1;
    } catch (const std::domain_error&) {
        std::cout << "division by zero: rejected\n";
    }
    return sum && difference && product && quotient ? 0 : 1;
}
