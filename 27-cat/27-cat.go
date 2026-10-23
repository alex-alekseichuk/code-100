package main

import (
	"bufio"
	"flag"
	"fmt"
	"os"
)

var flagNumber = flag.Bool("n", false, "number all output lines")

var line_num = 0

func stdout(r *bufio.Reader) {
	for {
		line, err := r.ReadString('\n')
		if line != "" {
			if *flagNumber {
				fmt.Fprintf(os.Stdout, "%6d\t%s", line_num+1, line)
			} else {
				os.Stdout.WriteString(line)
			}

		}
		line_num++
		if err != nil {
			break
		}
	}
}

func main() {
	flag.Parse()
	files := flag.Args()

	if len(files) == 0 {
		stdout(bufio.NewReader(os.Stdin))
		return
	} else {
		for _, file := range files {
			f, err := os.Open(file)
			if err != nil {
				continue
			}
			stdout(bufio.NewReader(f))
			f.Close()
		}
	}
}
