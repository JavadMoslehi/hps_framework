#ifndef HPS_MEMORY_ALIGNMENT_H
#define HPS_MEMORY_ALIGNMENT_H

/* Portable alignment arithmetic for byte offsets, not arbitrary pointers. */
#include <hps/memory/region.h>

HPS_BEGIN_DECLS

/*
 * Round value upward to the next multiple of alignment.
 * alignment must be nonzero; it need not be a power of two.
 * On error, *out remains unchanged. Does not align arbitrary pointers.
 */
hps_memory_status_t hps_memory_align_up_offset(const size_t value,
                                              const size_t alignment,
                                              size_t *out);

HPS_END_DECLS

#endif /* HPS_MEMORY_ALIGNMENT_H */
