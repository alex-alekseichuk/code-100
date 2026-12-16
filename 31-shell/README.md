# shell

The command-line interpreter (shell) used on Linux and Unix-like operating systems.

## Features

- pipe `cmd1 | cmd2 | cmd3`
- `'single quotes'`
- `"double quotes"`
- `exit` or `^D` for quitting the shell
- `^C` to SIGINT running processes
- character escaping: `\"`, `\'`
- set ENV variables: `var1=value1 var2=value2 cmd`
- stdout to a file `cmd > /some/file`
- stdin from a file `cmd < /some/file`

## TODO

- history
- `>>` append to file
- result code $?
- substitute $VAR
- beyond pipes: `;`, `&&`, `||`, `()`
