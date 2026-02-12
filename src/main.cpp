#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstring>
#include <unistd.h>
#include <dirent.h>
#include <sys/resource.h>
#include <sys/sysinfo.h>
#include <vector>
#include <cassert>
#include <signal.h>
#include <cstdint>



#define BUG_ON(condition) do { if(condition) { printf("Assertion failed: `!(" #condition ")`.\n"); raise(SIGILL); } } while (0);

typedef unsigned char flag_t;


constexpr flag_t no_pid_1 = 0; 
constexpr int display_wait_time_ms = 100;
constexpr int final_wait_time_ms = 500;
constexpr int display_iterations = 5;
constexpr size_t used_signal = SIGSTOP;
constexpr flag_t actually_kill = 1;


pid_t random_pid(void);
extern "C" int main(void);


pid_t random_pid(void) {
    DIR *d = opendir("/proc");
    BUG_ON(d == NULL);

    struct dirent *e;
    std::vector<size_t> pids;

    while ((e = readdir(d))) {
        bool numeric = true;
        for (char *c = e->d_name; *c != 0; c++) {
            if (!std::isdigit((unsigned char)*c)) {
                numeric = false;
                break;
            }
        }
        if (!numeric)  continue;

        if (e->d_name[0] != '.')  // skip "." and ".." (and hidden files)
            pids.push_back(atoi(e->d_name));
    }

    BUG_ON(pids.empty());
    
    size_t selection = std::rand() % pids.size();

    BUG_ON(closedir(d) != 0);
    BUG_ON(selection >= pids.size());
    BUG_ON(selection < 0);

    return (pid_t)pids[selection];
}


int main() {
    while (true) {
        pid_t p;

        for (int i = 0; i < 10; i++) {
            p = random_pid();

            printf("Terminating: %d\r", p);

            fflush(stdout);

            usleep(display_wait_time_ms * 1000);
        }

        while (p == getpid()) {
            p = random_pid();

            printf("Terminating: %d\r", p);

            fflush(stdout);

            usleep(display_wait_time_ms * 1000);
        }

        printf("\n");

        fflush(stdout);

        usleep(final_wait_time_ms * 1000);

        if (actually_kill)
            kill(p, used_signal);
    }
}
