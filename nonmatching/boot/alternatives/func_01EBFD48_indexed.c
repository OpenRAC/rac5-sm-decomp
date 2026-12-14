/*
 * USA BOOT 0x01EBFD48, 64 bytes. Recovered from the retail program.
 * Reject an invalid index or an empty slot before clearing the flag.
 * Pinned -O2 -G0, pinned GNU as and isolated SN link reproduce all 64 bytes.
 * Pending review of the shared table binding and extent. No matching credit.
 */
typedef struct {
    unsigned char unknown[0x54];
    int used;
} Handle;

extern Handle D_01FDB850[8];

int func_01EBFD48(int index)
{
    if ((unsigned int)index >= 8 || D_01FDB850[index].used == 0)
        return -9;
    D_01FDB850[index].used = 0;
    return 0;
}
