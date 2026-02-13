# process-roulette
Stops a random process with SIGSTOP (so systemd doesn't restart it).

> [!CAUTION]
>
> This software can cause program data corruption, system data corruption, filesystem corruption, livelocks, deadlocks, crashes and kernel panics. Do not run this outside of a VM or PID namespace!

> [!CAUTION]
>
> This software can be considered malware, and should be treated as such. The author is not responsible or otherwise liable for any damages caused by the software. Use at your own risk!

You can alter the code to make it use other signals like SIGILL, SIGKILL, SIGTERM, SIGSEGV, etc.

## Building

Build with `g++ ./src/main.cpp -o main`, then run it with `./main`. (This should also work for other compilers like clang)

This is built for, and only works on Linux.
