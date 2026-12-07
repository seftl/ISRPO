#pragma once

namespace lab5 {
struct ComplexNumber {
    double real;
    double imaginary;
};

ComplexNumber add(ComplexNumber left, ComplexNumber right);
ComplexNumber subtract(ComplexNumber left, ComplexNumber right);
ComplexNumber multiply(ComplexNumber left, ComplexNumber right);
ComplexNumber divide(ComplexNumber left, ComplexNumber right);
}
