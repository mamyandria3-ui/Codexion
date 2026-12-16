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
| `time_to_burnout` | Max time (ms) between two compilation starts before burnout. Must be > 0. |
| `time_to_compile` | Duration (ms) of a compilation. Must be > 0. |
| `time_to_debug` | Duration (ms) of the debug phase. Must be > 0. |
| `time_to_refactor` | Duration (ms) of the refactor phase. Must be > 0. |
| `number_of_compiles_required` | Simulation stops when all coders reach this count. |
| `dongle_cooldown` | Time (ms) a dongle stays unavailable after release. Must be >= 0. |
| `scheduler` | `fifo` (First In First Out) or `edf` (Earliest Deadline First). |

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

## Resources

### Documentation and references

- **POSIX Threads** — [pthreads(7) man page](https://man7.org/linux/man-pages/man7/pthreads.7.html), [pthread_mutex_lock(3)](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html), [pthread_cond_timedwait(3)](https://man7.org/linux/man-pages/man3/pthread_cond_timedwait.3p.html)
- **The Dining Philosophers problem** — Dijkstra's original paper and its modern interpretation (resource hierarchy, breaking circular wait).
- **Coffman conditions** — E. G. Coffman, M. Elphick, A. Shoshani (1971), *"System Deadlocks"*, ACM Computing Surveys.
- **Binary heaps** — CLRS *Introduction to Algorithms*, chapter 6 (Heapsort and Priority Queues).
- **Earliest Deadline First** — C. L. Liu, J. W. Layland (1973), *"Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment"*.
- **Valgrind / Helgrind / DRD** — [Valgrind manual](https://valgrind.org/docs/manual/manual.html)

### AI usage

AI was used as a **learning and review tool**, not as a code generator. Specifically:

- **Understanding concepts**: explaining POSIX threading primitives, the four Coffman conditions, binary heap operations (sift-up / sift-down), and the semantics of `pthread_cond_timedwait` (absolute time vs relative time, spurious wakeups, the mandatory `while` loop).
- **Design review**: discussing architectural choices (one mutex per dongle vs. a global mutex, one heap per dongle vs. a global heap, order of lock acquisition, `signal` vs `broadcast` on each wakeup path).
- **Debugging assistance**: analysing failure logs from the test suite (`enadeaud/Testeur-Codexion`) and identifying whether each failure was a genuine bug, a timing flake, or an external tool false positive (e.g., Helgrind's known false positive on `pthread_cond_timedwait`).
- **Test review**: validating that the tests cover the required cases (N=1 edge case, cooldown behaviour, FIFO/EDF divergence, precise burnout timing).

Every line of code in `srcs/` and `includes/` was written by the author and is fully understood, explainable, and defensible.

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

## Technical choices

### One heap per dongle (not one global heap)

The scheduler requirement is local: *"when multiple coders request the same dongle"*. Two coders requesting different dongles must not compete. A per-dongle heap keeps each priority queue independent and lets the fairness policy (FIFO or EDF) operate on a per-resource basis, without global contention.

### Heap implementation

A binary min-heap in a contiguous array, capacity fixed at `number_of_coders` (no `realloc`, which is not in the allowed function list). Three operations plus two internal primitives:

- `heap_push` — append, then `sift_up`
- `heap_pop` — save root, move last element to root, `sift_down`
- `heap_peek` — read root in O(1)
- `sift_up` / `sift_down` — internal, `static`

The comparator is delegated to `req_priority` (in `scheduler.c`), which dispatches to `fifo_cmp` or `edf_cmp` based on `s->scheduler`.

### Order of lock acquisition

Within a coder, the only locks held simultaneously are the ones acquired by the caller before calling the next function. The critical rule is:

- **Never hold two `dongle.mutex` at the same time.** `take_dongle` acquires `d->mutex`, pushes, waits, pops, unlocks. Then `take_two_dongles` acquires the second dongle's mutex.
- **Never acquire `state_mutex` while holding a `dongle.mutex` in a way that could conflict with the monitor.** In practice, `is_stop` acquires `state_mutex` while `d->mutex` is held; the monitor acquires `state_mutex` first, then releases it before touching any dongle mutex (via `broadcast_all`). So the lock order is always `dongle.mutex → state_mutex`, never the reverse.
- **Never log while holding a `dongle.mutex`.** `log_take` and `log_debugging` are called after `unlock`, to avoid holding a dongle mutex across a `log_mutex` acquisition.

### `timedwait` absolute time

`pthread_cond_timedwait` takes an **absolute** `struct timespec`, not a relative duration. `ms_to_timespec(target)` converts a `long` (ms since epoch, as returned by `gettimeofday`) into the `{tv_sec, tv_nsec}` pair expected by the function. Using a relative time would cause every `timedwait` to return immediately because the timestamp would be in the past.

### `number_of_compiles_required = 0`

Accepted at parse time. `all_compiles_done` returns 1 immediately because every coder already has `compiles_done (0) >= compiles_required (0)`. The simulation ends after the first coder finishes its initial compile cycle (the monitor may stop the simulation as soon as it observes the condition — the exact point is timing-dependent).

### Files organization

| File | Responsibility |
|---|---|
| `parsing.c` | Argument parsing, validation, usage |
| `utils.c` | `ft_atoi_strict`, `parse_scheduler`, `ft_is_digit` |
| `state.c` | `is_stop`, `set_stop` |
| `time_utils.c` | `get_time_ms`, `ms_to_timespec`, `sleep_ms`, `elapsed_ms` |
| `log.c` | Thread-safe logging |
| `heap.c` | Heap operations (push/pop + sift) |
| `heap_utils.c` | Heap init/free/peek/empty |
| `scheduler.c` | FIFO / EDF comparator, `compute_wait` |
| `dongle.c` | Dongle take/release, `take_two_dongles`, `wait_dongle` |
| `coder.c` | `coder_routine`, `do_compile`, `release_two_dongles`, `coder_should_stop` |
| `monitor.c` | Monitor thread, burnout detection, shutdown broadcast |
| `init.c` | Allocation, initialization, thread creation, join |
| `cleanup.c` | Resource destruction, memory release |
| `main.c` | Entry point only |

Every `.c` file contains **at most 5 functions** (public + static). No global variables are used anywhere in the project.

## Test suite

The project has been validated against **`enadeaud/Testeur-Codexion`**, a public test suite widely used in the 42 community. Results:

- **Functional tests** (FIFO, EDF, N=1 to N=200, burnout scenarios, cooldown scenarios): all OK.
- **Valgrind memcheck**: 0 leaks, 0 errors.
- **Valgrind DRD**: 0 data races.
- **Valgrind Helgrind**: reports `pthread_cond_{signal,broadcast}: dubious` inside `pthread_cond_timedwait`. This is a **known false positive** documented in the Valgrind FAQ: Helgrind's Eraser algorithm does not understand glibc's internal futex handling during timeout management. DRD, which uses a happens-before algorithm without false positives, confirms there is no data race in the code.
- **Timing flakes** (e.g., `n=200 edf` or `cooldown 400 fifo` under heavy CPU load): when a test fails once and passes on re-run, the cause is OS scheduling and load, not a logic bug.

## Author

- **rivandri** — 42 Antananarivo