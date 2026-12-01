# Valgrind Analysis

## 1. Stack Example

The stack_example program demonstrates recursion and stack frame creation.

Valgrind should report no memory errors or memory leaks.

Each recursive call creates a separate stack frame. Local variables are automatically destroyed when their function returns.

## 2. Heap Example

The heap_example program demonstrates dynamic allocation and memory leaks.

Error type: Definitely lost memory.

Memory object: Alice's dynamically allocated name.

Cause: person_free_partial() releases the Person structure but does not release p->name.

Alice's name remains allocated without an accessible pointer.

Bob's name and structure are released correctly.

Correct cleanup:
    free(p->name);
    free(p);

## 3. Aliasing Example

The aliasing_example program demonstrates use-after-free.

Error types:
- Invalid read.
- Invalid write.

Memory object: The allocated array of five integers.

Cause: Pointer b is assigned the address stored in pointer a.

Both pointers refer to the same heap allocation.

When free(a) executes, the allocation is released. Pointer b still contains the old address, but accessing it is invalid.

Reading b[2] and writing b[3] cause use-after-free errors.

## 4. Crash Example

The crash_example program demonstrates NULL pointer dereferencing.

Error type: Invalid write.

Memory object: No valid allocated object exists.

Cause: allocate_numbers(0) returns NULL without allocating memory.

The statement nums[0] = 42 attempts to write through a NULL pointer.

This causes a segmentation fault.

## 5. Uninitialized Memory

The programs initialize their array elements before using them.

No intentional uninitialized memory access is present in the normal execution paths.

## 6. AI Explanation Corrections

### Heap Example

An incorrect explanation might claim that freeing Alice's Person structure also frees her name.

This is wrong because the name is a separate heap allocation. free(p) only releases the Person structure.

### Aliasing Example

An incorrect explanation might claim that b = a creates an independent array.

This is wrong because pointer assignment copies the address, not the array data. Both pointers refer to the same allocation.

### Crash Example

An incorrect explanation might claim that allocate_numbers(0) allocates an empty array.

This is wrong because the function returns NULL before malloc() is called.

## 7. Conclusion

Valgrind helps identify memory misuse through runtime evidence.

The programs demonstrate:
- Stack frame management.
- Memory leaks caused by lost ownership.
- Use-after-free caused by pointer aliasing.
- Invalid writes caused by NULL pointer dereferencing.

Every Valgrind warning must be connected to the actual memory object, pointer ownership, and object lifetime.
