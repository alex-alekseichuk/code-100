#!/usr/bin/env dotnet

using Price = decimal;

var (found, price) = Utils.GetActualPriceLinq( [
    new PriceRecord(1, new DateTime(2000, 1, 1)),
    new PriceRecord(2, new DateTime(2001, 1, 1)),
    new PriceRecord(3, new DateTime(2002, 1, 1)),
    new PriceRecord(4, new DateTime(2001, 1, 2))
], new DateTime(2001, 2, 2));


Console.WriteLine(found ? price : "unknown"); // 2

internal readonly record struct PriceRecord(
    Price Price,
    DateTime From
);

internal static class Utils
{
    internal static (bool has_price, Price price) GetActualPriceLinq(PriceRecord[] records, DateTime actual)
    {
        var actualRecord = records
            .Where(r => r.From <= actual)
            .OrderByDescending(static r => r.From)
            .Select(static r => (PriceRecord?)r)
            .FirstOrDefault();
        
        return (actualRecord.HasValue, actualRecord?.Price ?? Price.Zero);
    }

    internal static (bool has_price, Price price) GetActualPrice(PriceRecord[] records, DateTime actual)
    {
        PriceRecord? actualRecord = null;
        foreach (var record in records)
        {
            if (record.From <= actual && (!actualRecord.HasValue || actualRecord.Value.From < record.From))
            {
                actualRecord = record;
            }
        }
        
        return (actualRecord.HasValue, actualRecord?.Price ?? Price.Zero);
    }
}
