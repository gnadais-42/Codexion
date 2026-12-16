*This project has been created as part of the 42 curriculum by gnadais-.*

# Codexion

## Description

Codexion is a variation of the classic dining philosophers problem, written in C with POSIX threads. A number of coders sit around a circular table, with one USB dongle between each pair of neighbours. To **compile**, a coder must hold both the dongle on their left and the dongle on their right. After compiling they **debug** and then **refactor**, and then try to compile again. A coder who does not start compiling within `time_to_burnout` milliseconds of the start of their last compile (or of the simulation) **burns out**, and the simulation stops.

The goal is to share the dongles so that no coder burns out, while meeting these rules:

- each dongle has a **cooldown** after release, and nobody can take it before the cooldown ends;
- when several coders want the same dongle, it is handed out by a **scheduler**: `fifo` (first request first) or `edf` (earliest deadline first, where deadline = last compile start + `time_to_burnout`);
- a separate **monitor** thread detects burnout and reports it within 10 ms;
- log lines never interleave.

The simulation ends when a coder burns out, or when every coder has compiled at least `number_of_compiles_required` times.

## Instructions

### Compilation

```sh
make        # builds ./codexion with cc -Wall -Wextra -Werror -pthread
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

### Execution

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning |
|---|---|
| `number_of_coders` | Number of coders, and of dongles |
| `time_to_burnout` | ms a coder can go without starting a compile |
| `time_to_compile` | ms a compile takes (both dongles held) |
| `time_to_debug` | ms spent debugging |
| `time_to_refactor` | ms spent refactoring |
| `number_of_compiles_required` | Stop once every coder has compiled this many times |
| `dongle_cooldown` | ms a dongle stays unavailable after release |
| `scheduler` | `fifo` or `edf` |

All numeric arguments must be non-negative integers that fit in an `int` (`number_of_coders` must be at least 1); the scheduler must be exactly `fifo` or `edf`. Any other input is rejected and the program exits with status 1.

Example:

```sh
./codexion 4 800 200 200 200 5 50 edf
```

Output format, one line per state change:

```
timestamp_in_ms X has taken a dongle
timestamp_in_ms X is compiling
timestamp_in_ms X is debugging
timestamp_in_ms X is refactoring
timestamp_in_ms X burned out
```

## Blocking cases handled

### Deadlock prevention (Coffman's conditions)

A deadlock needs all four Coffman conditions at once: mutual exclusion, hold and wait, no preemption, and circular wait. Codexion breaks two of them.

- **Hold and wait**: a coder never holds one dongle while waiting for the other. It takes both in one step, under both dongles' mutexes, or takes neither (`try_take_both` in `dongles/acquire_dongles.c`).
- **Circular wait**: to decide, a coder locks the mutexes of its two dongles and of each neighbour's far dongle (up to 4), always in the same global order, lower address first (`lock_neighbourhood` in `dongles/lockset.c`). They are only held for a quick check, never during a compile. The same request is put in both dongles' heaps, so every waiting coder has a single key that is strictly ordered against everyone else's. The coder with the smallest key is first in both of its heaps, so it can always go as soon as its dongles are free: a cycle of coders each waiting for the next cannot form.

### Starvation prevention and fair arbitration

Each dongle owns a priority queue (a binary heap written from scratch in `heap/`). Before waiting, a coder pushes the same request `{coder_id, deadline, time_of_creation}` into the heaps of both of its dongles. A coder takes its dongles when its request is at the top of both heaps, both dongles are free, and both cooldowns are over (with one guarded exception, described below):

- with `fifo`, the heap is ordered by `time_of_creation`, so requests are served in arrival order;
- with `edf`, it is ordered by `deadline = last_compile_start + time_to_burnout`, with ties broken by coder number (odd numbers first, then the lower number), so the order is always deterministic. Neighbours have different parity, so at the start, when every deadline is equal, every other coder compiles first instead of a chain where each coder waits for the previous one.

Since a coder who just compiled gets a later deadline than one who is waiting, nobody can grab the same dongle again and again while a neighbour starves.

**Idle dongles are not wasted.** Being first in line on a dongle reserves it. If that coder is also stuck on its other side, the dongle would sit idle and its other neighbour would wait too, and so on: a chain where only one coder in the chain compiles at a time, which burns out large tables. So a coder may use a dongle where its neighbour W is ahead in line, but only when both of these hold (`may_use` in `dongles/may_use.c`):

- W cannot start right now anyway: its other dongle is taken, cooling down, or promised to someone else;
- W can afford the wait: its deadline is more than `time_to_compile + dongle_cooldown + 10 ms` away, so W is never pushed towards burnout by being passed.

When W can start, or is getting close to its deadline, the queue order is strict.

**Fair start.** All threads are created while the main thread holds `stop_mutex`, and every thread begins by reading the stop flag, so nobody starts before the start time is set. Even-numbered coders then wait 5 ms (or `time_to_compile` if shorter) before asking for dongles. Neighbours have different parity, so on the first round every other coder compiles, instead of whoever's thread happened to run first.

### Cooldown handling

Each dongle stores `last_used`, the time it was released. A coder at the top of the heap still waits until `now - last_used >= dongle_cooldown`. That wait is a `pthread_cond_timedwait` sized to the remaining cooldown, so the thread wakes up exactly when the dongle becomes usable instead of busy-looping.

### Precise burnout detection

A dedicated monitor thread checks every coder about every 0.5 ms (`usleep(500)`). For each coder it reads `last_compiled` under that coder's mutex and compares it with the current time. As soon as one coder reaches `time_to_burnout`, the monitor sets the stop flag and prints `burned out` while holding the print mutex, so no other line can appear after it, well within the 10 ms the subject allows. Sleeping coders use `smart_sleep`, which sleeps in short steps and checks the stop flag, so every thread notices the end of the simulation quickly.

### Log serialization

Every log line goes through `print_message`, which takes `print_mutex` around the `printf`. Two messages can never be mixed on one line.

## Thread synchronization mechanisms

| Primitive | Where | Protects |
|---|---|---|
| `pthread_mutex_t` per dongle (`t_dongle.mutex`) | `dongles/` | The dongle's heap, its `available` flag and `last_used`. It is only held for short checks and updates, never during a compile |
| `pthread_cond_t` per dongle (`t_dongle.cond`) | `dongles/` | Waiting queue: coders who are not first in the heap, or are waiting for the cooldown, sleep on it |
| `pthread_mutex_t` per coder (`t_coder.mutex`) | `coders/coder_utils.c` | `last_compiled` and `times_compiled`, which the coder writes and the monitor reads |
| `print_mutex` | `sim/sim_utils.c` | Standard output |
| `stop_mutex` | `sim/sim_utils.c` | The `stopped` flag shared by every thread |

### How they work together

1. **Request**: `add_request` locks each dongle's mutex in turn, inserts the coder's request in its heap, broadcasts the condition so waiters re-check, and unlocks.
2. **Wait**: `wait_for_both` loops while the simulation runs. Each turn, `try_take_both` locks the neighbourhood's mutexes in address order and checks that both dongles are free and off cooldown, and that `may_use` allows both. If not, it unlocks and the coder sleeps on its left dongle's condition with `pthread_cond_timedwait` (1 ms at most), so it always re-checks even if the change happened on another dongle.
3. **Take**: when the check passes, the coder removes its request from both heaps (`heap_remove`), sets both `available` flags to 0 and unlocks. From then on the flags, not the mutexes, mark the dongles as taken.
4. **Release**: `release_dongles` locks each dongle, sets `available` back to 1, stamps `last_used` for the cooldown, broadcasts the condition and unlocks.

### Race conditions prevented

- **Coder vs monitor**: the coder writes `last_compiled` and `times_compiled` and the monitor reads them at the same moment. Both sides go through `get_last_compiled`, `set_last_compiled`, `increment_compilation` and `get_n_compilation`, which all take the coder's mutex.
- **Stop flag**: every thread reads `stopped` through `sim_stopped` and the monitor writes it through `stop_simulation`, both under `stop_mutex`. After setting the flag, the monitor locks each dongle and broadcasts on its condition so no coder stays asleep on a dongle after the simulation ends.
- **Two coders, one dongle**: the heap, `available` and `last_used` are only read or changed with the dongle's mutex held, and a coder checks and takes both dongles while holding both mutexes, so two coders can never take the same dongle.
- **Output**: `print_mutex` makes each log line atomic.

## Resources

### References

- E. W. Dijkstra, *Hierarchical ordering of sequential processes* (1971), the origin of the dining philosophers problem.
- E. G. Coffman, M. Elphick, A. Shoshani, *System Deadlocks*, ACM Computing Surveys (1971), the four deadlock conditions.
- [POSIX Threads Programming, Lawrence Livermore National Laboratory](https://hpc-tutorials.llnl.gov/posix/)
- Linux man pages: `pthread_mutex_lock(3p)`, `pthread_cond_wait(3p)`, `pthread_cond_timedwait(3p)`, `gettimeofday(2)`
- [Dining philosophers problem, Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Earliest deadline first scheduling, Wikipedia](https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling)
- [Binary heap, Wikipedia](https://en.wikipedia.org/wiki/Binary_heap)

### AI usage

Claude (Anthropic) was used throughout development as an assistant for:

- discussing the architecture of the simulation (threads, dongles, monitor, scheduler);
- debugging concurrency problems such as deadlocks and data races;
- refining the scheduling and synchronization techniques;
- writing this README lol

All design decisions were reviewed, tested and validated by the project author, who is responsible for the final code.

