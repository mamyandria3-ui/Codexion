*This project has been created as part of the 42 curriculum by rivandri.*

# Codexion

## Description

**Codexion** is a concurrency simulation written in C for the 42 curriculum. Multiple coder threads sit in a circular co-working hub and compete for a limited number of USB dongles to compile quantum code. Each coder alternates between three phases: **compiling**, **debugging**, and **refactoring**. To compile, a coder must simultaneously hold **two dongles** (one in each hand). If a coder does not start a new compilation within `time_to_burnout` milliseconds, they **burn out** and the simulation stops.

The project implements a complete multithreaded simulation using POSIX threads (`pthread_create`, `pthread_join`), mutexes (`pthread_mutex_t`), and condition variables (`pthread_cond_t`). It supports two scheduling policies (**FIFO** and **EDF**), dongle cooldowns, anti-deadlock ordering, precise burnout detection, and thread-safe logging.

## Instructions

### Compilation

```bash
make
```

This produces the `codexion` binary at the root of the repository. Available rules: `all`, `clean`, `fclean`, `re`.

| Rule | Effect |
|---|---|
| `make` or `make all` | Compiles every `.c` file in `srcs/` into `srcs/*.o` and links them into the `codexion` binary at the repository root. |
| `make clean` | Removes all `.o` object files. Keeps the `codexion` binary. |
| `make fclean` | Runs `clean` and additionally removes the `codexion` binary. Restores the repository to a clean state. |
| `make re` | Runs `fclean` followed by `all`. Full rebuild from scratch. |

### Compilation flags

```
CFLAGS = -Wall -Wextra -Werror -pthread
```

- `-Wall -Wextra -Werror` — every compiler warning is treated as an error. The codebase compiles with **zero** warnings.
- `-pthread` — required for `pthread_create`, `pthread_mutex_*`, and `pthread_cond_*`. Must be passed both at compile time and at link time.

### Dependency tracking

The `%.o: %.c includes/codexion.h` rule declares `codexion.h` as a dependency of every object file. Modifying the header triggers a full recompilation, so the binary is never linked against stale `.o` files.

### No unnecessary relinking

The `$(NAME)` target depends on `$(OBJS)`, and `$(OBJS)` depends on the `.c` sources and the header. Running `make` twice in a row without changing any file prints `make: Nothing to be done for 'all'.` — no relink occurs.

### Execution

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> \
           <time_to_debug> <time_to_refactor> <number_of_compiles_required> \
           <dongle_cooldown> <scheduler>
```

All eight arguments are mandatory:

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders (also the number of dongles). Must be > 0. |
| `time_to_burnout` | Max time (ms) between two compilation starts before burnout. Must be >= 0. |
| `time_to_compile` | Duration (ms) of a compilation. Must be >= 0. |
| `time_to_debug` | Duration (ms) of the debug phase. Must be >= 0. |
| `time_to_refactor` | Duration (ms) of the refactor phase. Must be >= 0. |
| `number_of_compiles_required` | Simulation stops when all coders reach this count. |
| `dongle_cooldown` | Time (ms) a dongle stays unavailable after release. Must be >= 0. |
| `scheduler` | `fifo` (First In First Out) or `edf` (Earliest Deadline First). |

### Limitations

`number_of_coders` is capped at **300** in `validate_args()` to fail fast before hitting `ENOMEM` because each dongle owns a priority queue of capacity `n` or `EAGAIN` (one `pthread_t` per coder plus the monitor, `n + 1` threads total).

Values above 300 are rejected with `Error: invalid number_of_coders: <value>`. 300 keeps total heap memory
under ~1.5 MB and thread count well below typical `ulimit -u` (1024+).

### Examples

```bash
# 5 coders, FIFO, 3 compiles each
./codexion 5 5000 200 200 200 3 50 fifo

# 5 coders, EDF, longer timeout
./codexion 5 5000 200 200 200 3 50 edf

# Burnout scenario (very short timeout)
./codexion 2 50 200 200 200 1 50 fifo
```

### Output format

Every state change is logged to `stdout` with the following format:

```
timestamp_in_ms X <message>
```

Where `timestamp_in_ms` is the elapsed time since simulation start, `X` is the coder id (1..N), and `<message>` is one of:

- `has taken a dongle`
- `is compiling`
- `is debugging`
- `is refactoring`
- `burned out`

```bash
./codexion 2 50 200 200 200 1 50 fifo

0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
50 1 burned out
```

To check with Valgrind :

```bash
valgrind --leak-check=full --show-leak-kinds=all ./codexion 5 10000 200 200 200 1 50 fifo
```

### Norm

All code adheres to the 42 standard. To verify, run the `norminette` command from the root of the repository.

## Resources

### Documentation and references

- **POSIX Threads** — [pthreads(7) man page](https://man7.org/linux/man-pages/man7/pthreads.7.html), [pthread_mutex_lock(3)](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html), [pthread_cond_timedwait(3)](https://man7.org/linux/man-pages/man3/pthread_cond_timedwait.3p.html)
- **Valgrind / Helgrind / DRD** — [Valgrind manual](https://valgrind.org/docs/manual/manual.html)
- **Multithreading in C** [Geeks for geeks](https://www.geeksforgeeks.org/c/multithreading-in-c/)


### AI usage

AI was used as a **learning and review tool**. Specifically:

- **Understanding concepts**: explaining POSIX threading primitives, the four Coffman conditions, binary heap operations (sift-up / sift-down), and the semantics of `pthread_cond_timedwait` (absolute time vs relative time, spurious wakeups, the mandatory `while` loop).
- **Design review**: discussing architectural choices (one mutex per dongle vs. a global mutex, one heap per dongle vs. a global heap, order of lock acquisition, `signal` vs `broadcast` on each wakeup path).
- **Debugging assistance**: analysing failure logs from the test suite (`enadeaud/Testeur-Codexion`) and identifying whether each failure was a genuine bug, a timing flake, or an external tool false positive (e.g., Helgrind's known false positive on `pthread_cond_timedwait`).
- **Drafting the README.md**

## Blocking cases handled

### Deadlock prevention

Codexion reuses the classic Dining Philosophers problem. To prevent deadlock, the implementation **breaks the circular-wait condition** (one of the four Coffman conditions) by enforcing a **global lock ordering**: every coder takes the dongle with the **lowest index first**, then the other.

```c
first  = id - 1;
second = id % n;
if (first > second) { swap(first, second); }
```

Since all coders follow the same rule, no cycle of "A waits for B, B waits for A" can form. The other three Coffman conditions (mutual exclusion, hold-and-wait, no preemption) remain, but a single broken condition is sufficient to make deadlock impossible.

### Starvation prevention

- **FIFO**: the `arrival_seq` counter of each dongle is incremented atomically under `dongle.mutex`, and the heap serves the smallest `arrival_seq`.
- **EDF**: the heap serves the smallest `deadline = last_compile_start + time_to_burnout`. If a coder has not compiled yet, the deadline falls back to `start_ms + time_to_burnout` (the simulation start), so a coder that has never compiled is always prioritised over one that already has.
- **Tie-breaker**: on equal deadlines (rare in practice, but possible on the very first cycle), the implementation falls back to `arrival_seq`, then `coder_id` — guaranteeing a fully deterministic ordering.

### Dongle cooldown

After release, a dongle's `cooldown_until` is set to `now + dongle_cooldown`. `can_take_dongle` checks `get_time_ms() >= cooldown_until` before granting access. While waiting for the cooldown to expire, the waiter sleeps on `pthread_cond_timedwait` with an absolute target time, so it wakes up at exactly the right millisecond without busy-waiting.

### Precise burnout detection

A dedicated **monitor thread** polls every 500 µs, checking each coder's `last_compile_start + time_to_burnout` under `state_mutex`. Since the poll interval is 0.5 ms and the requirement is a 10 ms tolerance, the burnout log is always emitted well within the deadline.

### Log serialization

All `printf` calls go through a global `log_mutex`. A single `log_mutex` lock/unlock wraps each complete line, guaranteeing that no two messages ever interleave on one line. `log_burnout` bypasses the `is_stop` check, because it is the very message that triggers the shutdown.

### N = 1 edge case

For `number_of_coders = 1`, `first = 0` and `second = 0`. The coder takes dongle 0, then tries to take it again — which blocks, because the dongle is already held. The monitor detects the burnout at the deadline and stops the simulation. This strictly enforces *"compiling requires two dongles"*: a single physical dongle cannot satisfy that requirement.

### Non-determinism

Codexion is a concurrent system: two runs with identical arguments can produce different orderings of compilation events, different per-coder compile counts under tight timing parameters (e.g., coder cycle == dongle cycle), and different burnout timings. This is expected behaviour for any OS-scheduled multithreaded program and does not indicate a bug.

## Thread synchronization mechanisms

### Global state mutex (`s->state_mutex`)

Protects the fields shared between coders and the monitor:

- `s->stop` (the shutdown flag)
- `c->compiles_done` (per-coder compile count)
- `c->last_compile_start` (used by both burnout detection and EDF)

Example — `coder_should_stop`:

```c
pthread_mutex_lock(&s->state_mutex);
result = s->stop || (c->compiles_done >= s->compiles_required);
pthread_mutex_unlock(&s->state_mutex);
```

Reading `s->stop` without `state_mutex` would be a data race; even on architectures where `int` reads are atomic, POSIX does not guarantee memory visibility without synchronization.

### Log mutex (`s->log_mutex`)

A single global mutex wraps each complete log line. It is only held for the duration of one `printf`, never for any other operation.

```c
pthread_mutex_lock(&s->log_mutex);
if (!is_stop(s))
    printf("%ld %d is compiling\n", elapsed_ms(s), id);
pthread_mutex_unlock(&s->log_mutex);
```

`log_burnout` is the exception: it does not check `is_stop`, because it is the message that transitions `stop` from 0 to 1.

### Per-dongle mutex (`d->mutex`)

Each dongle owns its own mutex, protecting:

- `d->available`
- `d->cooldown_until`
- `d->queue` (the per-dongle priority queue)
- `d->arrival_counter`

Two coders requesting different dongles never block each other. This reduces contention to what is strictly necessary, and it is the reason there is no single "dongle mutex" for all dongles.

### Per-dongle condition variable (`d->cond`)

Waiters sleep on `d->cond` inside `wait_dongle`, always in a `while` loop:

```c
while (!is_stop(s) && !can_take_dongle(d, coder_id))
{
    target = compute_wait(d, coder_id);
    ts = ms_to_timespec(target);
    pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
}
```

The `while` loop is mandatory for two reasons:

1. **Spurious wakeups** — POSIX allows `pthread_cond_wait` / `pthread_cond_timedwait` to return without a corresponding `signal` / `broadcast`.
2. **Race between wake-up and re-acquisition** — several threads may be woken by a `broadcast`, but only one can actually take the dongle. The others must re-check their condition and go back to sleep.

### `broadcast` vs `signal`

- **`release_dongle`** uses `broadcast`. Several coders can be waiting on the same dongle. Under EDF the waiter that is "at the head of the heap" can change after a release (a coder with an earlier deadline may have arrived in the meantime). All waiters must therefore wake up and re-check their position. A `signal` would wake only one waiter — potentially the one that is not actually eligible — and the others would stay asleep until their timeout expires.
- **`set_stop`** is followed by a `broadcast` on every dongle's condition variable. This guarantees that every coder blocked in `wait_dongle` sees `is_stop(s) == 1` immediately, instead of waiting for the next timeout.

### Race conditions prevented

| Race | Prevention |
|---|---|
| Two coders incrementing `arrival_counter` | Both must hold `dongle.mutex` |
| Monitor reading `last_compile_start` while a coder updates it | Both hold `state_mutex` |
| Two `printf` calls interleaving | `log_mutex` wraps the whole line |
| Two coders both taking the same dongle | `can_take_dongle` + `heap_pop` under `dongle.mutex` |
| A coder logging after `burned out` | `log_*` checks `is_stop` under `log_mutex` |
