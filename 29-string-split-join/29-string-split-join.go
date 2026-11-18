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
	line := input("Enter several words: ")
	words := strings.Split(line, " ")
	for _, w := range words {
		fmt.Println(w)
	}
	str := strings.Join(words, " ")
	fmt.Println(str)
}
