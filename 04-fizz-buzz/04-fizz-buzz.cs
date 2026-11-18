#!/usr/bin/env dotnet

var argv = Environment.GetCommandLineArgs();

if (argv.Length < 2)
{
    Console.WriteLine("No argument provided");
    Environment.Exit(1);
}

try
{
    var n = int.Parse(argv[1]);
    fizz_buzz(n);
}
catch (FormatException)
{
    Environment.Exit(1);
}

Environment.Exit(0);
return;

static void fizz_buzz(int n)
{
    for (var i = 1; i <= n; i++)
    {
        if (i % 3 == 0 && i % 5 == 0)
        {
            Console.WriteLine("FizzBuzz");
        } 
        else if (i % 3 == 0)
        {
            Console.WriteLine("Fizz");
        }
        else if (i % 5 == 0)
        {
            Console.WriteLine("Buzz");
        }
        else
        {
            Console.WriteLine($"{i}");
        }
    }
}
