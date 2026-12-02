/* USA boot SCUS_976.15 at 0x01EBED60 (56 bytes).
 * Releases an in-use entry in the eight-slot CD file table. The common
 * error path returns -9 for either an invalid index or an unused slot.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    unsigned char pad[8];
    unsigned short in_use;
    unsigned char tail[2];
} CdFileSlot;

extern CdFileSlot D_01FDAE50[8];

int func_01EBED60(unsigned int index)
{
    CdFileSlot *slot;

    if (index < 8) {
        slot = &D_01FDAE50[index];
        if (slot->in_use != 0)
            goto release;
    }

    return -9;

release:
    slot->in_use = 0;
    return 0;
}
