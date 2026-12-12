/* USA LEVEL_01:1D7958, 472-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler r5900-mfc1 (no nop after mfc1); options: default.
 * Compiled 496 bytes, 16 of 118 words; first difference +0x30. No matching credit.
 * The structure and constants match. Retail addresses the matrix row through a
 * pointer, keeps 0, 0.1 and 0.25 in registers for the whole loop, loads both table
 * values before the stores, and walks the entries with a pointer to their phase
 * field; ours rematerialises 0.1 in the wrap branch and schedules the stores first.
 * The colour test is an unsigned comparison in retail.
 * Reopen with a source shape for the wrap step and the fade colour that holds the
 * constants across the loop.
 */

/* LEVEL_01:0x1D7958 -- places seven trail entries behind a matrix's origin, stepping a quarter of the reversed up axis each time, with the shared zero velocity, two per-entry table values (the second wrapped into [0, 0.1]) and a colour whose alpha fades over the last four; then attaches the owner and initialises the twenty sub-objects. */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Mat4 {
    Vec4 row[4];
} Mat4;

typedef struct Entry {
    Vec3 pos;
    Vec3 vel;
    float f18;
    float phase;
    unsigned int color;
} Entry;

typedef struct Sub {
    char pad00[0x18];
} Sub;

typedef struct Group {
    Mat4 *owner;
    int f04;
    int f08;
    Entry entries[7];
    Sub subs[20];
} Group;

extern Vec3 D_00208DF0;
extern Vec3 D_00217E58;
extern float D_0022AD48[8];
extern float D_0022AD68[8];

extern void func_125E78(Vec3 *out, Mat4 *m, Vec3 *src);
extern void func_1D98E8(Sub *p, int flag);

void func_1D7958(Mat4 *m, Group *g)
{
    Vec3 pos;
    Vec3 dir;
    float sx;
    float sy;
    float sz;
    int i;
    int k;

    func_125E78(&pos, m, &D_00208DF0);
    dir.x = -m->row[1].x;
    sx = dir.x * 0.25f;
    dir.y = -m->row[1].y;
    sy = dir.y * 0.25f;
    dir.z = -m->row[1].z;
    sz = dir.z * 0.25f;
    for (i = 0; i < 7; i++) {
        Entry *e = &g->entries[i];

        pos.x += sx;
        pos.y += sy;
        pos.z += sz;
        e->pos.x = pos.x;
        e->pos.y = pos.y;
        e->pos.z = pos.z;
        e->vel.x = D_00217E58.x;
        e->vel.y = D_00217E58.y;
        e->vel.z = D_00217E58.z;
        e->f18 = D_0022AD48[i];
        e->phase = D_0022AD68[i];
        if (e->phase < 0.0f)
            e->phase = 0.1f - (0.0f - e->phase);
        else if (e->phase > 0.1f)
            e->phase = 0.0f + (e->phase - 0.1f);
        if ((unsigned)i < 3)
            e->color = 0xFFFFFFFF;
        else
            e->color = ((int)((7 - i) * 0.25f * 255.0f) << 24) | 0x00FFFFFF;
    }
    g->owner = m;
    g->f04 = 0;
    g->f08 = 0;
    for (k = 0; k < 20; k++)
        func_1D98E8(&g->subs[k], 1);
}
