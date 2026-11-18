package main

import (
	"bufio"
	"fmt"
	"os"
	"strings"
)

var reader = bufio.NewReader(os.Stdin)

func input(prompt string) string {
	fmt.Print(prompt)

	line, _ := reader.ReadString('\n')

	return strings.TrimSpace(line)
}

func main() {
	line := input("Enter string: ")
	for _, ch := range line {
		fmt.Printf("%c\n", ch)
	}
}
