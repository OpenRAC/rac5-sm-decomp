/* USA Quodrona record offset callback. The pinned compiler links
 * 184 bytes with 17 differing words, first at +0x14. Retry the
 * ordering of the converted address, validity load and stores.
 */

typedef struct {
    unsigned int entry0;
    unsigned int entry4;
    unsigned int entry8;
    unsigned int entryC;
    unsigned int entry10;
} OffsetRecord;

typedef struct {
    unsigned char unknown00[0x40];
    unsigned int available;
} LinkedRecord;

typedef struct {
    unsigned char unknown00[0x54];
    OffsetRecord *offsets;
} Object;

extern unsigned int D_0020F9F4;

void func_1C7D30(Object *object)
{
    OffsetRecord *record = object->offsets;

    if (record->entry0 != 0) {
        unsigned int converted = record->entry0 + D_0020F9F4;
        if (((LinkedRecord *)converted)->available != 0)
            record->entry0 = converted;
        else
            record->entry0 = 0;
    }
    if (record->entry4 != 0)
        record->entry4 += D_0020F9F4;
    if (record->entryC != 0) {
        unsigned int converted = record->entryC + D_0020F9F4;
        if (((LinkedRecord *)converted)->available != 0)
            record->entryC = converted;
        else
            record->entryC = 0;
    }
    if (record->entry8 != 0) {
        unsigned int converted = record->entry8 + D_0020F9F4;
        if (((LinkedRecord *)converted)->available != 0)
            record->entry8 = converted;
        else
            record->entry8 = 0;
    }
    if (record->entry10 != 0) {
        unsigned int converted = record->entry10 + D_0020F9F4;
        if (((LinkedRecord *)converted)->available != 0)
            record->entry10 = converted;
        else
            record->entry10 = 0;
    }
}
