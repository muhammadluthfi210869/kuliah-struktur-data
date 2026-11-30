// ****************************************************************
// MathUtils.java
//
// Provides static mathematical utility functions.
//
// ****************************************************************
public class MathUtils{
    //-------------------------------------------------------------
    // Returns the factorial of the argument given
    // Throws IllegalArgumentException if n is negative or > 16
    //-------------------------------------------------------------
    public static int factorial(int n) throws IllegalArgumentException {
        if (n < 0) {
            throw new IllegalArgumentException("Factorial is not defined for negative numbers");
        }
        if (n > 16) {
            throw new IllegalArgumentException("Factorial of values greater than 16 causes integer overflow");
        }
        
        int fac = 1;
        for (int i=n; i>0; i--)
            fac *= i;
        return fac;
    }
}