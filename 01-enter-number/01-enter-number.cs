#!/usr/bin/env dotnet

try
{
    Console.Write($"Enter number: ");
    var line = Console.ReadLine();
    if (string.IsNullOrEmpty(line)) Environment.Exit(1);
    var n = int.Parse(line);
    Console.WriteLine($"The number: {n}");
}
catch (FormatException)
{
    Environment.Exit(1);
}
