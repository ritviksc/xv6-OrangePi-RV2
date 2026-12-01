# Atomics

Atomic operations are hardware instructions that perform a read-modify-write as a single indivsible unit/instruction.
No CPU can see an intermediate state, making atomics useful when we have shared state, which can be accessed by
multiple threads. In this context, threads can mean multiple CPUs trying to manipulate that shared state, or threads
within a process. 

**Note:** There is no benefit or purpose of using atomics in single threaded applications, and even in multi-threaded applications
where there is no **shared state**.

### Concurrency & Compilers

When we deal with concurrency, we must be careful to prevent data races. Data races occur when multiple threads try to 
access the same shared state and want to modify it, and without proper synchronisation, this is undefined behaviour.

**Formally we can say:**
If two or more threads access the same memory location concurrently, at least one access is a write, and the threads do not use atomics or synchronization primitives, a data race occurs. 
In C and C++, a data race results in Undefined Behavior(UB) — meaning the program's behavior becomes entirely unpredictable.

We also have to keep in mind the compiler will rearrange instructions to improve performance if it doesn't change the behaviour of the program.
In C and C++, the **"as-if"** rule is a foundational principle of compiler optimization. 
It dictates that a compiler is free to modify, rewrite, or reorder code in any way it sees fit, 
as long as the program's observable behavior remains exactly the same as if it had been executed precisely as written.

On top of that, modern CPUs can rearrange instructions as well to improve performance.

As you can see this can cause problems in multi-threaded code if dont use atomics and memory barriers.

