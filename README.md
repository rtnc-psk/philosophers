*This project has been created as part of the 42 curriculum by rprasopk.*

# Philosophers

## Description

**Philosophers** is my take on Edsger Dijkstra's *Dining Philosophers Problem*,
written in C with POSIX threads and mutexes. The goal of the project is to learn
the basics of concurrent programming: threads, shared memory, mutexes, and how
to avoid **data races**, **deadlocks** and **starvation**.

N philosophers sit at a round table with one fork between each pair of
neighbours (N forks in total). Each philosopher loops through three activities:

```
take 2 forks → eat → put the forks down → sleep → think → repeat
```

A philosopher needs **both** forks next to them to eat. If a philosopher does
not *start* a meal within `time_to_die` milliseconds of the start of their last
meal (or of the simulation), they die and the simulation stops. The simulation
also stops when every philosopher has eaten at least
`number_of_times_each_philosopher_must_eat` times, if that argument is given.

### Mandatory part (`philo/`)

- One **thread** per philosopher, one **mutex** per fork.
- No global variables and no data races.
- Every state change is logged as `timestamp_in_ms X <action>`, where
  `<action>` is one of `has taken a fork`, `is eating`, `is sleeping`,
  `is thinking`, `died`.
- Lines never overlap, `died` is printed within 10 ms of the death, and
  nothing is printed after it.

### How it works

| Topic | Approach |
|---|---|
| **Threads** | The main thread creates N philosopher threads and then acts as the **monitor** itself, so no extra monitor thread is needed. |
| **Deadlock** | Each philosopher always locks the **lower-numbered fork first** (`first_fork` / `second_fork`). This makes a cycle of waiting threads impossible. |
| **Starvation** | Even-numbered philosophers wait `time_to_eat / 2` ms at the start, so odd ones eat first. When N is odd, thinking lasts `2 × time_to_eat − time_to_sleep` ms (never negative), so each philosopher comes back to the table just in time for their turn. |
| **Fair start** | Main holds `print_lock` while it creates every thread (the "start gate"). It then sets `start_time = now + 100 ms`, so all philosophers start on the same clock, even with 200 threads. |
| **Shared data** | `stop` is protected by `stop_lock`; each philosopher's `last_meal` and `meals_eaten` by their own `meal_lock`; output by `print_lock`. Locks are always taken in the order `fork → print_lock → stop_lock`. |
| **Timing** | `precise_sleep` checks the clock (`gettimeofday`) in short `usleep` naps (5 ms, then 0.5 ms near the end) rather than adding up sleeps. It also returns early when the simulation stops. No busy waiting. |
| **Death** | The monitor checks every philosopher about every 0.5 ms. A philosopher dies when `now − last_meal > time_to_die`. `died` is printed and `stop` is set under `print_lock`, so `died` is always the last line. |
| **One philosopher** | They take the only fork, cannot take a second one, and wait until the monitor declares the death at `time_to_die + 1`. |
| **Shutdown** | Every thread is joined, every mutex destroyed, every allocation freed, including when set-up fails partway. |

### Project layout

```
philo/
├── Makefile
├── includes/philo.h    structs (t_table, t_philo), macros, prototypes
└── srcs/
    ├── main.c          parse → init → start → monitor → join → cleanup
    ├── parse.c         argument validation
    ├── init.c          mutexes, forks and philosophers
    ├── routine.c       thread creation, start gate, life of a philosopher
    ├── actions.c       eat / sleep / think
    ├── monitor.c       death and meal-limit detection
    ├── utils.c         time, sleeping, stop flag, printing
    └── cleanup.c       join, destroy, free, error output
```

## Instructions

### Requirements

- A Unix-like system (Linux or macOS)
- `cc` and `make`

### Compilation

```sh
cd philo
make        # builds ./philo
make clean  # removes the object files (builds/)
make fclean # removes the object files and the binary
make re     # fclean + all
```

The program is compiled with `cc -Wall -Wextra -Werror -pthread`.

### Usage

```sh
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Meaning |
|---|---|
| `number_of_philosophers` | number of philosophers, which is also the number of forks |
| `time_to_die` (ms) | maximum time between the start of two meals |
| `time_to_eat` (ms) | how long a meal takes (the philosopher holds two forks) |
| `time_to_sleep` (ms) | how long a philosopher sleeps |
| `number_of_times_each_philosopher_must_eat` | optional; the simulation stops once every philosopher has eaten at least this many times |

Every argument must be a positive integer between 1 and 2147483647 (an
optional leading `+` is accepted). Anything else prints a usage message on
stderr and exits with status 1.

### Examples

```sh
./philo 1 800 200 200      # the only philosopher dies at 801
./philo 5 800 200 200      # nobody dies
./philo 5 800 200 200 7    # stops once everyone has eaten 7 times
./philo 4 410 200 200      # nobody dies
./philo 4 310 200 100      # one philosopher dies
```

Example output (`./philo 4 310 200 100`):

```
0 3 has taken a fork
0 3 has taken a fork
0 3 is eating
0 4 is thinking
0 2 is thinking
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
200 3 is sleeping
200 1 is sleeping
200 2 has taken a fork
200 2 has taken a fork
200 2 is eating
200 4 has taken a fork
200 4 has taken a fork
200 4 is eating
300 3 is thinking
300 1 is thinking
311 1 died
```

Philosopher 1 last started eating at 0. At 300 they want fork 0 again, but
philosopher 4 holds it until 400, so they die at 311 (`311 − 0 > 310`).

### Checking for data races and leaks

```sh
valgrind --tool=helgrind ./philo 5 800 200 200 7
valgrind --tool=drd ./philo 5 800 200 200 7
valgrind --leak-check=full ./philo 5 800 200 200 7
```

## Resources

### References

- E. W. Dijkstra, *Hierarchical Ordering of Sequential Processes* (1971), where the dining philosophers problem first appeared
- [Dining philosophers problem, Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming, Lawrence Livermore National Laboratory](https://hpc-tutorials.llnl.gov/posix/)
- Linux man pages: `pthread_create(3)`, `pthread_join(3)`, `pthread_mutex_lock(3)`,
  `pthread_mutex_init(3)`, `gettimeofday(2)`, `usleep(3)`
- [Valgrind manual: Helgrind](https://valgrind.org/docs/manual/hg-manual.html) and
  [DRD](https://valgrind.org/docs/manual/drd-manual.html)
- [ThreadSanitizer documentation](https://github.com/google/sanitizers/wiki/ThreadSanitizerCppManual)

### Use of AI

I used an AI assistant (Claude) during this project for:

- **Learning:** explaining the concepts behind the project (threads vs
  processes, mutexes, data races, deadlock and lock ordering, starvation,
  `usleep` precision) with small runnable demos, and writing study notes for
  me in English and Thai.
- **Implementation support:** suggesting a design and helping write and review
  the code of the mandatory part, including Norm compliance.
- **Testing:** running helgrind, drd, ThreadSanitizer, valgrind memcheck and
  the evaluation test cases, and listing the design decisions I needed to
  confirm myself.