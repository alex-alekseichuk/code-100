#!/usr/bin/env dotnet

var transactions = new[]
{
    new Transaction("BTC", 0.5m, new Price(60000m), new DateTime(2026, 1, 10)),
    new Transaction("ETH", 2m, new Price(3000m), new DateTime(2026, 1, 12)),
    new Transaction("BTC", 0.2m, new Price(65000m), new DateTime(2026, 2, 5)),
    new Transaction("ETH", 1m, new Price(2800m), new DateTime(2026, 2, 15)),
    new Transaction("BTC", -0.1m, new Price(70000m), new DateTime(2026, 3, 1)),
};

var actual = new DateTime(2026, 12, 12);
    
var report = transactions
    .Where(t => t.Date <= actual)
    .GroupBy(t => t.Symbol)
    .Select(group => new
    {
        Symbol = group.Key,

        Quantity = group.Sum(t => t.Quantity),

        AveragePrice = group
            .Average(t => t.Price.Value),

        TotalValue = group
            .Sum(t => t.Quantity * t.Price.Value)
    })
    .OrderByDescending(x => x.TotalValue)
    .ToArray();

foreach (var currency in report)
{
    Console.WriteLine($"{currency.Symbol}: {currency.AveragePrice}");
}

var btcQuantity = transactions
    .Where(t => t.Symbol == "BTC")
    .Sum(t => t.Quantity);

Console.WriteLine($"BTC Quantity: {btcQuantity} btc");

internal readonly record struct Price(decimal Value);

internal readonly record struct Transaction(
    string Symbol,
    decimal Quantity,
    Price Price,
    DateTime Date
);
