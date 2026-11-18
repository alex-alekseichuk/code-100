#!/usr/bin/env python3
import sys


def fizz_buzz(n):
    for i in range(1, n + 1):
        if i % 3 == 0 and i % 5 == 0:
            print("FizzBuzz")
        elif i % 3 == 0:
            print("Fizz")
        elif i % 5 == 0:
            print("Buzz")
        else:
            print(i)


def main():
    if len(sys.argv) < 2:
        print("No argument provided")
        sys.exit(1)
    try:
        n = int(sys.argv[1])
        fizz_buzz(n)
    except:
        sys.exit(1)


if __name__ == "__main__":
    main()
