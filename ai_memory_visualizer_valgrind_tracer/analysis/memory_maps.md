# Memory Maps Analysis

## 1. Stack Example

The program demonstrates recursion and stack frame lifetimes.

- main() calls walk_stack(0, 3).
- Each recursive call creates a separate stack frame.
- Each frame contains depth, max_depth, and marker.
- dump_frame() creates local_int, local_buf, and p_local.
- p_local points to local_int in the same function frame.
- When dump_frame() returns, its local variables cease to exist.
- Recursive calls return in reverse order, from depth 3 to depth 0.

### Memory Map

| Variable | Memory | Lifetime |
|---|---|---|
| depth | Stack | During walk_stack |
| max_depth | Stack | During walk_stack |
| marker | Stack | During walk_stack |
| local_int | Stack | During dump_frame |
| local_buf | Stack | During dump_frame |
| p_local | Stack | During dump_frame |

The observed addresses confirm that each recursive call has separate local variables. The addresses are illustrative and may change between executions.

## 2. Heap Example

The program demonstrates dynamic allocation and a deliberate memory leak.

person_new() allocates:
- A Person structure using malloc(sizeof(Person)).
- A separate character array for the person's name.

Alice and Bob have separate heap allocations.

### Memory Map

| Object | Memory | Status |
|---|---|---|
| alice | Stack | Pointer to Person |
| bob | Stack | Pointer to Person |
| Alice Person | Heap | Freed |
| Alice name | Heap | Leaked |
| Bob Person | Heap | Freed |
| Bob name | Heap | Freed |

### Execution

1. Alice's structure and name are allocated.
2. Bob's structure and name are allocated.
3. Bob's name is freed.
4. Bob's structure is freed.
5. person_free_partial(alice) frees Alice's structure only.
6. Alice's name allocation remains allocated.

### Important Finding

person_free_partial() calls free(p), but does not call free(p->name).

This causes a memory leak because the pointer to Alice's name is lost when her structure is freed.

## 3. Aliasing Example

The program demonstrates pointer aliasing and use-after-free.

make_numbers(5) allocates five integers on the heap.

The array contains:

- arr[0] = 0
- arr[1] = 11
- arr[2] = 22
- arr[3] = 33
- arr[4] = 44

### Memory Map

| Variable | Memory | Meaning |
|---|---|---|
| a | Stack | Pointer to heap array |
| b | Stack | Alias of a |
| arr | Stack | Local pointer in make_numbers |
| Array | Heap | Five integer elements |

### Execution Steps

1. make_numbers() allocates five integers.
2. arr points to the allocated memory.
3. The function returns the address.
4. a receives the returned address.
5. b = a copies the address, not the array.
6. Both pointers refer to the same allocation.
7. free(a) releases the allocation.
8. Both a and b become dangling pointers.
9. Reading b[2] causes undefined behavior.
10. Writing b[3] also causes undefined behavior.

### Observed Behavior

Before free(a), both pointers show the same address and both read 22 at index 2.

After free(a), b still contains the old address, but the allocated object no longer exists.

The displayed garbage value is not predictable. It may differ between executions.

## 4. Crash Example

The program demonstrates NULL pointer dereferencing.

### Execution Steps

1. main() initializes n to zero.
2. allocate_numbers(0) is called.
3. The condition n <= 0 is true.
4. The function returns NULL without allocating heap memory.
5. nums receives NULL.
6. nums[0] = 42 attempts to dereference NULL.
7. The program commonly terminates with a segmentation fault.

### Memory Map

| Variable | Memory | Value |
|---|---|---|
| n | Stack | 0 |
| nums | Stack | NULL |
| arr | Stack | NULL |
| Heap allocation | Heap | None |

No heap allocation occurs because malloc() is never reached.

## 5. AI Explanation Correction

An initial AI explanation might incorrectly suggest that b = a creates an independent copy of the array.

This is incorrect because pointer assignment copies the memory address, not the allocated data.

Both pointers refer to the same heap allocation.

Another possible mistake is assuming that free(alice) automatically releases Alice's name.

This is also incorrect. free() releases only the allocation passed to it.

### Corrected Understanding

- Pointer assignment copies an address.
- Multiple pointers can refer to one allocation.
- Freeing an allocation does not automatically invalidate other pointer variables.
- A dangling pointer retains its old address but cannot safely access the released object.
- Structure members allocated separately must be freed separately.
- NULL must be checked before dereferencing a pointer.

## 6. Conclusion

These four programs demonstrate stack frames, recursion, heap allocation, pointer aliasing, memory leaks, use-after-free, and NULL pointer dereferencing.

Stack variables have automatic lifetimes associated with their function calls.

Heap allocations remain allocated until explicitly released or until the process terminates.

Correct pointer ownership and memory management are essential for safe C programming.
