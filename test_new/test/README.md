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


## Resources

* ## use of ai


## Blocking cases handled


## Thread synchronization mechanisms