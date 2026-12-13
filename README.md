*This project has been created as part of the 42 curriculum by **tsitoand***

# Codexion


Master concurrent programming in C through an intense simulation where coders race against burnout while competing for scarce USB dongles. Implement POSIX threads, mutexes, condition variables, and sophisticated scheduling algorithms (FIFO/EDF) to orchestrate resource sharing, prevent deadlocks, and ensure fair access—all while keeping your coders productive before the deadline strikes.

## Instructions

Clone the repository using on your computeur
```shell
git clone <link>
```
### How to run it

*  ### With Makefile

```shell
make [target]
```

List of target available

* `all`: compile alle the program with `cc` using the flags `-Wall -Wextra -Werror -pthread`

* `clean`: remove object file

* `fclean`: remove object file and final binary file

* `leak`: look

* `re`: remove object file and binary file and recreate it

* ### then run with

```shell
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

* **number_of_coders**: The number of coders and also the number of dongles.

* **time_to_burnout** (in milliseconds): If a coder did not start compiling within
time_to_burnout milliseconds since the beginning of their last compile or the
beginning of the simulation, they burn out.

* **time_to_compile** : (in milliseconds): The time it takes for a coder to compile.
During that time, they must hold two dongles.

* **time_to_debug**: (in milliseconds): The time a coder will spend debugging.

* **time_to_refactor**: (in milliseconds): The time a coder will spend refactoring.
After completing the refactoring phase, the coder will immediately attempt to
acquire dongles and start compiling again.

* **number_of_compiles_required** If all coders have compiled at least this
many times, the simulation stops. Otherwise, it stops when a coder burns
out.

* **dongle_cooldown** (in milliseconds): After being released, a dongle is unavailable until its cooldown has passed.

* **scheduler**: The arbitration policy used by dongles to decide who gets them
when multiple coders request them.
The value must be exactly one of: `fifo` or `edf`

```mermaid
flowchart TB
  M[main] --> V[validate_input]
  V --> S[set_value]
  S --> T[création des threads]
  T --> CT
  T --> ST

  subgraph CT["Thread de chaque coder"]
    A[request_dongles] --> B[wait_turn]
    B --> C[ft_take_dongle]
    C --> D[ft_compiling]
    D --> E[ft_release_dongle]
    E --> F[debug et refactor]
    F -->|compilations restantes| A
    F -->|terminé| Z[fin du thread]
  end

  subgraph ST["Thread scheduler"]
    P[pick_coder] -->|trouvé| G[grant]
    P -->|personne| W[usleep 200]
    G --> H[attend who_s_turn = -1]
    H --> K[check_burnout]
    W --> K
    K --> P
    K -->|burnout ou all_done| X[fin]
  end

  A -.->|sheduler_cond| P
  G -.->|coder_cond| B
  C -.->|who_s_turn = -1| H
```


## Resources

* ## use of ai

## Blocking cases handled

**Deadlock prevention (Coffman's conditions).** Mutual exclusion and
no-preemption are inherent to the problem (a dongle is held by one coder and
cannot be taken away). We break the other two conditions:
- *Hold and wait*: a coder never holds one dongle while waiting for the other.
  A central scheduler grants both dongles at once, and only when both are free,
  so a coder either owns two dongles or none.
- *Circular wait*: requests are ordered by a single total order (arrival order
  for `fifo`, earliest burnout deadline for `edf`, ties broken by arrival).
  As a second safety net, the dongle mutexes are always locked in ascending
  index order.

**Starvation prevention.** Each dongle keeps a small queue of the coders that
want it. A coder is granted only if it is first in the queue of both its
dongles, so nobody can overtake a higher-priority neighbor. With `edf`, the
coder closest to burning out is served first.

**Cooldown handling.** Each dongle stores its release time. A dongle is
considered available only if it is free and `now >= release_time + cooldown`.
The scheduler re-checks this on every iteration.

**Precise burnout detection.** Time is measured with `CLOCK_MONOTONIC` in
nanoseconds. Burnout is checked by the scheduler on every loop and by each
coder while it sleeps (short sleep steps), and the deadline is measured from
the end of the coder's last compilation. The first coder to detect it prints
the message immediately and stops the simulation.

**Log serialization.** Every message goes through one `lock_print` mutex.
The "simulation is running" flag is read under the same mutex, so no message
can be printed after a burnout, and lines never interleave.

## Thread synchronization mechanisms

- `pthread_mutex_t lock_queue`: protects the dongle queues, the dongle state
  (free, release time), and the grant handshake fields (`allowed`,
  `who_s_turn`). It is the only lock held while deciding who gets the dongles.
- `pthread_mutex_t lock_print`: protects the output and the global
  `all_is_ok` flag.
- `pthread_mutex_t` per dongle: taken only after the scheduler has reserved
  the dongles, so these locks never block.
- `pthread_cond_t coder_cond` and `sheduler_cond`: they carry the events
  between threads. Every wait is in a `while` loop that re-checks its
  condition under `lock_queue`, so spurious wakeups and lost wakeups cannot
  break the logic.

**Custom event handshake between coders and the scheduler.**
1. A coder inserts its request in both dongle queues under `lock_queue`, then
   signals `sheduler_cond`.
2. The scheduler (which is also the monitor) picks a grantable coder, marks
   both dongles as taken, sets `allowed = 1`, and broadcasts `coder_cond`.
3. The coder waits on `while (!allowed)`, takes its dongles, sets
   `who_s_turn = -1`, and signals `sheduler_cond`. The scheduler waits on
   `who_s_turn` before granting the next coder.

**Race conditions prevented.** Two coders can never be granted the same dongle
because the grant and the `is_free = 0` update happen in one critical section.
Queue insertions in both dongles also happen in one critical section, so every
dongle sees the same order of requests. When a coder releases its dongles, the
release time and the `is_free` flag are updated under `lock_queue`, so the
scheduler never sees a half-updated dongle.