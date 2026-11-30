#ifndef HPS_MEMORY_OPERATIONS_H
#define HPS_MEMORY_OPERATIONS_H

/* ISO C90-compatible, freestanding memory primitives.
 * These functions never allocate, lock, invoke libc, or access global state.
 */

#include <hps/memory/region.h>

HPS_BEGIN_DECLS

/* Copy count bytes between non-overlapping accessible objects.
 * Overlap is a caller precondition: the C language cannot determine the
 * ordering of arbitrary unrelated object pointers portably. No partial
 * result is written on argument failure. NULL is accepted for count == 0.
 */
hps_memory_status_t hps_memory_copy(void *destination, const void *source,
                                    size_t count);

/* Set count writable bytes. NULL is accepted only for count == 0. */
hps_memory_status_t hps_memory_fill(void *destination, unsigned char value,
                                    size_t count);

/* Compare count bytes lexicographically as unsigned char values.
 * On failure *out_order is unchanged. Output may not alias input bytes.
 */
hps_memory_status_t hps_memory_compare(const void *left, const void *right,
                                       size_t count, int *out_order);

/* Overlap-safe move inside ONE caller-owned writable array.
 * All offsets and lengths are checked by subtraction before any access.
 * This avoids undefined relational comparisons between unrelated pointers.
 * No pointer arithmetic is performed on NULL. On error bytes are unchanged.
 * Cost: O(count) time, O(1) additional storage.
 */
hps_memory_status_t hps_memory_move_within(void *storage, size_t capacity,
                                           size_t destination_offset,
                                           size_t source_offset, size_t count);

HPS_END_DECLS

#endif /* HPS_MEMORY_OPERATIONS_H */
