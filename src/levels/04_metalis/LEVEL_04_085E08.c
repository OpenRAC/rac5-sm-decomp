/* RAC5 role
 * Symbol: func_085E08
 * Name: SetPackedNibble
 * Kind: descriptive
 * Subsystem: Saved data / Packed table
 * Confidence: high
 * Behavior: Stores a 4-bit value for an index below 0x400 in the current
 *   table. Values below 15 are stored plus one, so 0 can mean an unset entry.
 * Evidence: D_00234170 selects a 0x200-byte table at +0x10520 of the global
 *   block. The low index bit selects the high or low half of the byte. Values
 *   above 15 are not masked. The meaning of the value needs its reader.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x085E08; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x085E08 */
typedef struct {
    char pad_00000[0x10520];
    unsigned char packed[1][0x200];
} Save;
extern int D_00234170;
extern Save *D_0020D12C;

void func_085E08(unsigned int index, unsigned int value)
{
    unsigned char *entry;

    if (index >= 0x400)
        return;
    if (value < 15)
        value++;
    entry = &D_0020D12C->packed[D_00234170][index >> 1];
    if (index & 1)
        *entry = (*entry & 0x0f) | (value << 4);
    else
        *entry = (*entry & 0xf0) | value;
}
