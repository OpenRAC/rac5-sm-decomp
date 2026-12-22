/* RAC5 role
 * Symbol: func_1209B0
 * Name: InitializeKeyedMatrixState
 * Kind: descriptive
 * Subsystem: Object setup / Keyed table entry
 * Confidence: high
 * Behavior: Finds the table entry with a fixed key and returns 0 when it is
 *   absent. Stores the entry's word, copies a template matrix, sets its
 *   diagonal to 1 and its translation row, stores a scale and the color
 *   0x00FFFFFF and returns 1.
 * Evidence: The lookup compares the key 0xB1FBDE2D at +0x24. The translation
 *   uses 0, a global float and -0.1. The accepted sibling for another matrix
 *   scale has the same field layout.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1209B0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1209B0 */
struct Ent120F88 {
    char pad00[0x04];
    int w4;
    char pad08[0x1C];
    unsigned int key;
    char pad28[0x1C];
};

struct Tab120F88 {
    char pad00[0x34];
    struct Ent120F88 *ents;
    unsigned int count;
};

struct Obj120F88 {
    char pad00[0x5C];
    float m5C[16];
    int w9C;
    unsigned int wA0;
    float fA4;
    char bA8;
    char padA9;
    short hAA;
    int wAC;
};

extern struct Tab120F88 *D_001A7EA0;
extern float D_001C0100[16];
extern float D_001AF638[1];
extern float D_001AF634[1];

static __inline__ struct Ent120F88 *Find120F88(void)
{
    unsigned int i;
    unsigned int key;

    key = 0xB1FBDE2D;
    for (i = 0; i < D_001A7EA0->count; i++) {
        if (D_001A7EA0->ents[i].key == key) {
            return &D_001A7EA0->ents[i];
        }
    }
    return 0;
}

static __inline__ void Copy16(float *dst, float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

int func_1209B0(struct Obj120F88 *o)
{
    struct Ent120F88 *e;

    e = Find120F88();
    if (e == 0) {
        return 0;
    }
    o->wAC = e->w4;
    o->hAA = 0;
    o->bA8 = 0;
    o->w9C = 0;
    Copy16(o->m5C, D_001C0100);
    o->m5C[0] = 1.0f;
    o->m5C[5] = 1.0f;
    o->m5C[10] = 1.0f;
    o->m5C[14] = -0.1f;
    o->m5C[13] = D_001AF638[0];
    o->m5C[12] = 0.0f;
    o->fA4 = D_001AF634[0];
    o->wA0 = 0x00FFFFFF;
    return 1;
}
