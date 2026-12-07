using Seftl.ISRPO.ComplexNumbers;

var left = new ComplexNumber(3, 2);
var right = new ComplexNumber(1, -4);

Check("add", left.Add(right), new(4, -2));
Check("subtract", left.Subtract(right), new(2, 6));
Check("multiply", left.Multiply(right), new(11, -10));
Check("divide", left.Divide(right), new(-5.0 / 17, 14.0 / 17));

try
{
    left.Divide(default);
    throw new InvalidOperationException("Expected division by zero to fail.");
}
catch (DivideByZeroException)
{
    Console.WriteLine("division by zero: rejected");
}

static void Check(string name, ComplexNumber actual, ComplexNumber expected)
{
    Console.WriteLine(FormattableString.Invariant(
        $"{name}: ({actual.Real:0.######}, {actual.Imaginary:0.######})"));
    if (Math.Abs(actual.Real - expected.Real) >= 1e-10 ||
        Math.Abs(actual.Imaginary - expected.Imaginary) >= 1e-10)
    {
        throw new InvalidOperationException($"Unexpected result for {name}.");
    }
}
