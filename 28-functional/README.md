From live coding interview

There is a list of pairs:
- price
- and the DateTime when the price become actual.

The list is not sorted.

The goal is to get actual price for specific DateTime.

If there is no price for the datetime, output `unknown`.

## Solution

The best solution is to O(n) single loop over the array or records
to find the most close one.

And there is another solution of filtering and then sorting.
