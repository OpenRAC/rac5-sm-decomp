/* USA LEVEL_01.REL:0x088BA8, 48-byte body.
 * Pinned GNU EE with -O2 -G0 reproduces all 20 compared placements.
 * The 16 bytes after the return in LEVEL_01 remain outside the C body.
 * Callers pass the object pointer and test the returned integer.
 * A missing link returns zero without accessing its flags.
 */
typedef struct {
    unsigned char unknown_00[0x14];
    unsigned char flags;
} LinkedRecord;

typedef struct {
    unsigned char unknown_00[0x18];
    LinkedRecord *link;
} ObjectRecord;

int func_088BA8(void *object)
{
    ObjectRecord *record = object;
    LinkedRecord *link = record->link;

    if (link == 0 || ((link->flags ^ 1) & 1) != 0)
        return 0;
    return 1;
}
