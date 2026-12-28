/* Each used volume contributes its mask when it contains the query point. */
TriggerVolumeMask trigger_volume_masks[32] = {0}; /* D_L01_001EF2C0 */

/* Bounds the volume tests and advances when adding a volume. */
u32 trigger_volume_count[1] = {0}; /* D_L01_001EF3C0 */

/* Bits removed from the combined volume flags before clearing this mask. */
u32 trigger_clear_mask[1] = {0}; /* D_L01_001EF3C4 */

/* Bits added to the volume flags before clearing this mask. */
u32 trigger_set_mask[1] = {0}; /* D_L01_001EF3C8 */

/* Enables the point test against registered volumes. */
u8 trigger_volumes_enabled[28] = {
#include "data_inc/D_L01_001EF3D8.inc"
};
