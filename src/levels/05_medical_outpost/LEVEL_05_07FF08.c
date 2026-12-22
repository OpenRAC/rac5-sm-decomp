/* RAC5 role
 * Symbol: func_07FF08
 * Name: SetPackedNibble
 * Kind: descriptive
 * Subsystem: Saved data / Packed table
 * Confidence: high
 * Behavior: Stores a 4-bit value for an index below 0x400 in the current
 *   table. Values below 15 are stored plus one, so 0 can mean an unset entry.
 * Evidence: D_002096F0 selects a 0x200-byte table at +0x10520 of the global
 *   block. The low index bit selects the high or low half of the byte. Values
 *   above 15 are not masked. The meaning of the value needs its reader.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x07FF08; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x07FF08 */
typedef struct {
    char pad_00000[0x10520];
    unsigned char packed[1][0x200];
} Save;
extern int D_002096F0;
extern Save *D_001E332C;

void func_07FF08(unsigned int index, unsigned int value)
{
    unsigned char *entry;

    if (index >= 0x400)
        return;
    if (value < 15)
        value++;
    entry = &D_001E332C->packed[D_002096F0][index >> 1];
    if (index & 1)
        *entry = (*entry & 0x0f) | (value << 4);
    else
        *entry = (*entry & 0xf0) | value;
}
