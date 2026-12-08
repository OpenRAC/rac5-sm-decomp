/* USA position update, 188-byte retail body. The pinned GNU EE compiler
 * with -fno-schedule-insns links 180 bytes, with 28 differing words
 * starting at +0x34. The array makes the first position and the two
 * horizontal deltas explicit in a single stack buffer.
 * Reopen with the retail floating-point compare and branch scheduling.
 * No matching credit.
 */
typedef struct Object {
    char pad_00[0x30];
    float position[3];
    char pad_3C[0x18];
    struct Record *record;
} Object;

typedef struct Record {
    float x, z;
    char pad_08[8];
    int handle;
} Record;

extern void func_0818A8(int handle, float *position);
extern int func_02F540(Record *record, float *position, int mode);

void func_18B840(Object *o)
{
    Record *r = o->record;
    float work[6];
    float x, dx, dz, sq;
    float *pos;
    unsigned char inside;

    func_0818A8(r->handle, work);
    func_02F540(r, work, 0);
    pos = o->position;
    dz = work[2] - pos[2];
    work[5] = dz;
    dx = work[0] - pos[0];
    work[4] = dx;
    sq = dx * dx + dz * dz;
    inside = 1;
    if (!(sq <= 25.0f)) inside = 0;
    if (inside) {
        work[4] = pos[0];
        work[5] = pos[2];
    }
    r->x = work[0];
    r->z = work[2];
}
