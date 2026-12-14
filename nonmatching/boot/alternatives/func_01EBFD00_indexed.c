/*
 * USA BOOT 0x01EBFD00, 68 bytes. Recovered from the retail program.
 * Direct indexing keeps the table base and the occupancy field separate.
 * Pinned -O2 -G0, pinned GNU as and isolated SN link reproduce all 68 bytes.
 * Pending review of the shared table binding and extent. No matching credit.
 */
typedef struct {
    unsigned char unknown[0x54];
    int used;
} Handle;

extern Handle D_01FDB850[8];

int func_01EBFD00(void)
{
    int index;

    for (index = 0; index < 8; ++index) {
        if (D_01FDB850[index].used == 0) {
            D_01FDB850[index].used = 1;
            return index;
        }
    }
    return -24;
}
