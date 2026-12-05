/* LEVEL_06:0x169258. Releases the GrindrailGate handle if it is active.
 * The local GNU replay produced 88 of the 92 expected bytes, with 4 of 23
 * word positions equal. The first difference is at +0x04. Reopen with
 * evidence for the original pool address and argument register lifetimes.
 */
typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
} GateRecord;

typedef struct {
    char pad00[0x58];
    GateRecord *record;
} Gate;

typedef struct {
    char data[0x68];
} Pool;

extern Pool D_0021C478[];
extern void func_08E4A8(Pool *, unsigned int);

void func_169258(Gate *gate)
{
    GateRecord *record = gate->record;
    Pool *pool = &D_0021C478[record->pool];
    unsigned int handle = record->handle;

    if (handle != 0xffffU) {
        func_08E4A8(pool, handle);
        record->handle = 0xffffU;
    }
}
