using System;

public class App
{
    private static void Main()
    {
        const double LOWER = 0.0;
        const double UPPER = 300.0;
        const double STEP = 20.0;

        for (var fahr = LOWER; fahr <= UPPER; fahr += STEP)
        {
            var celsius = (5.0 / 9.0) * (fahr - 32);
            Console.WriteLine($"{fahr,3}{celsius,6:F1}");
        }
    }
}
