*This project has been created as part of the 42 curriculum by alusnia.*

# Philosophers 🍝

## Description
**Philosophers** is a simulation of the classic Dining Philosophers problem, designed to introduce the basics of threading a process, utilizing mutexes, and solving complex synchronization issues. 

The goal of this project is to manage multiple threads representing philosophers sitting at a round table with a large bowl of spaghetti in the center. Philosophers alternate between three states: **eating, sleeping, and thinking**. To eat, a philosopher must pick up two forks (one in each hand). Since the number of forks equals the number of philosophers, the simulation requires flawless concurrency design to prevent deadlocks (where everyone waits for a fork forever) and starvation (where a philosopher dies from not getting access to forks in time).

## Instructions

### Compilation
The project includes a `Makefile` that compiles the source files using `cc` with strict flags (`-Wall -Wextra -Werror`).
To compile the project, run:

    make

### Execution
The program accepts 4 or 5 arguments:

    ./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]

* `number_of_philosophers`: The number of philosophers and forks at the table.
* `time_to_die` (in milliseconds): If a philosopher didn’t start eating `time_to_die` milliseconds since the beginning of their last meal or the beginning of the simulation, they die.
* `time_to_eat` (in milliseconds): The time it takes for a philosopher to eat. During that time, they will need to hold two forks.
* `time_to_sleep` (in milliseconds): The time a philosopher will spend sleeping.
* `number_of_times_each_philosopher_must_eat` *(optional)*: If all philosophers have eaten at least this many times, the simulation stops. If not specified, the simulation stops only when a philosopher dies.

### Usage Examples

    # Classic test: no philosopher should die
    ./philo 5 800 200 200

    # Extreme edge-case stress test (tight margins)
    ./philo 200 400 197 197

## Technical Architecture & Optimizations

To handle extreme edge cases and the unpredictability of the OS scheduler, several advanced architectural choices were implemented:

* **Express Death Path (Fast-Track Monitoring):** Instead of creating a dedicated supervisor thread or putting the monitoring logic inside the philosopher threads, the main thread itself acts as the Monitor. It actively loops through the philosophers' memory. Once `time_to_die` is exceeded, the Monitor directly flags the system status as `STARVATION`. This bypasses standard routine queues, instantly breaking the execution loops of all living threads and preventing any delayed "death" logs.
* **Forced Synchronization & Odd-Table Bias:**
  * **Asymmetric Start:** Even-indexed philosophers wait exactly `time_to_eat` milliseconds before making their first move, perfectly splitting the table into two alternating groups and eliminating starting gridlocks.
  * **Anti-Theft Protocol:** On tables with an odd total number of philosophers (e.g., 5 or 199), a strict 1ms CPU yield is forced upon odd-indexed threads after thinking. This prevents "fast" threads from instantly waking up and repeatedly stealing forks from starved neighbors due to OS Scheduler bias.
* **Performance & Precision:**
  * **Custom Timekeeper (`ft_usleep`):** Standard Unix `usleep` is notoriously inaccurate and can over-sleep. This project implements a custom wait function combining micro-sleeps with active checking in the final milliseconds to achieve absolute precision.
  * **Valgrind/Helgrind Proofing:** To counter massive time dilation caused by memory scanners, timestamps (`ts_last_meal`) and a unified `start_time` buffer are forcefully pre-injected into all philosopher structures by the main thread *before* the `ALL_ALIVE` barrier is lifted. This guarantees no philosopher is incorrectly flagged as dead within the first virtual microsecond of execution.

## Resources

**Classic References:**
* POSIX Threads (pthreads) Documentation & Man pages
* Advanced Programming in the UNIX Environment (APUE) - Chapter 11: Threads.
* Operating System Concepts (Silberschatz, Galvin, Gagne) - Chapter 6: Synchronization (The Dining Philosophers Problem).
