using System.Numerics;

namespace Seftl.ISRPO.ComplexNumbers;

public readonly record struct ComplexNumber(double Real, double Imaginary)
{
    public ComplexNumber Add(ComplexNumber other) =>
        FromSystemComplex(ToSystemComplex() + other.ToSystemComplex());

    public ComplexNumber Subtract(ComplexNumber other) =>
        FromSystemComplex(ToSystemComplex() - other.ToSystemComplex());

    public ComplexNumber Multiply(ComplexNumber other) =>
        FromSystemComplex(ToSystemComplex() * other.ToSystemComplex());

    public ComplexNumber Divide(ComplexNumber other)
    {
        if (other.Real == 0 && other.Imaginary == 0)
            throw new DivideByZeroException("Cannot divide by zero.");

        return FromSystemComplex(ToSystemComplex() / other.ToSystemComplex());
    }

    internal Complex ToSystemComplex() => new(Real, Imaginary);

    private static ComplexNumber FromSystemComplex(Complex value) =>
        new(value.Real, value.Imaginary);
}
