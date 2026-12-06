# shell

It's minimalistic shell application.

## Features

- pipe `cmd1 | cmd2`
- stdout to a file `cmd > /some/file`
- stdin from a file `cmd < /some/file`
- ENV: `var1=value1 var2=value2 cmd`
- `'single quotas'`
- `"double quotas"`
- `exit` or `^D` for quiting the shell
- `^C` to SIGINT running processes

## Research

```c++
pid_t pid = fork();

if (pid == 0) {
// Child process
setpgid(0, 0);

    // Restore default signal handling
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
    signal(SIGTSTP, SIG_DFL);

    execvp(argv[0], argv);
    perror("execvp");
    _exit(127);
}

// Parent (shell)
setpgid(pid, pid);

// Give terminal control to child process group
tcsetpgrp(STDIN_FILENO, pid);

// Wait for foreground command
int status;
waitpid(pid, &status, WUNTRACED);

// Return terminal control to shell
tcsetpgrp(STDIN_FILENO, getpgrp());
```


### Signal handling strategy
Signal	|Interactive shell
--------|----------------
SIGINT	|Ignore or handle
SIGQUIT	|Ignore
SIGTSTP	|Ignore or handle
SIGTTIN	|Ignore
SIGTTOU	|Ignore or handle

