/* RAC5 role
 * Symbol: func_121A58
 * Name: InitializeScaledKeyedMatrixState
 * Kind: descriptive
 * Subsystem: Object setup / Keyed table entry
 * Confidence: high
 * Behavior: Finds the table entry with a fixed key and returns 0 when it is
 *   absent. Stores the entry's word, copies a template matrix, sets its
 *   diagonal to 4 and one translation value to -1, stores a scale and the
 *   color 0xFFFFFFFF and returns 1.
 * Evidence: The lookup compares the key 0xB1FBDE2D at +0x24. The function
 *   has the field layout of the sibling that uses a diagonal of 1. The owner
 *   of the state block is not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x121A58; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x121A58 */
struct Ent1229A0 {
    char pad00[0x04];
    int w4;
    char pad08[0x1C];
    unsigned int key;
    char pad28[0x1C];
};

struct Tab1229A0 {
    char pad00[0x34];
    struct Ent1229A0 *ents;
    unsigned int count;
};

struct Obj1229A0 {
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

extern struct Tab1229A0 *D_001B5D20;
extern float D_001CE200[16];
extern float D_001BDE2C[];

static __inline__ struct Ent1229A0 *Find1229A0(void)
{
    unsigned int i;
    unsigned int key;

    key = 0xB1FBDE2D;
    for (i = 0; i < D_001B5D20->count; i++) {
        if (D_001B5D20->ents[i].key == key) {
            return &D_001B5D20->ents[i];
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

int func_121A58(struct Obj1229A0 *o)
{
    struct Ent1229A0 *e;

    e = Find1229A0();
    if (e == 0) {
        return 0;
    }
    o->wAC = e->w4;
    o->hAA = 0;
    o->bA8 = 0;
    o->w9C = 0;
    Copy16(o->m5C, D_001CE200);
    o->m5C[0] = 4.0f;
    o->m5C[5] = 4.0f;
    o->m5C[10] = 4.0f;
    o->m5C[14] = -1.0f;
    o->fA4 = D_001BDE2C[0];
    o->wA0 = 0xFFFFFFFF;
    return 1;
}
