/* Allocation adds this accumulated size to the final request. */
u32 rad_pending_bytes[1] = {0}; /* D_01EFB020 */

/* Counts queued allocation results until the combined allocation. */
u32 rad_pending_count[1] = {0}; /* D_01EFB024 */

/* Each queued pointer receives its slice of the combined allocation. */
RadResultList rad_result_slots[1] = {
#include "data_inc/D_01EFB028.inc"
};

/* Each queued size advances the pointer to the next slice. */
RadSizeList rad_request_sizes[1] = {
#include "data_inc/D_01EFB02C.inc"
};

/* Reaching this count doubles the size of the request arrays. */
u32 rad_request_capacity[1] = {
#include "data_inc/D_01EFB030.inc"
};
