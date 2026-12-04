/* LEVEL_08:0x11CD60 -- placement copy of LEVEL_01_10C5C0.c: stores a rolling record pointer for each of N entries and queues one helper call per entry. */

typedef struct { float x, y, z; } VEC3;
typedef struct {
    char pad_00[8];
    char attachment[0x30];
    VEC3 pos;
    char pad_44[4];
} RatchetShipExhaust_JointStorage;

extern char D_0024F930[];
extern void func_11CE28(char *a, int b, int c, float d, float e, float f);

void RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStoragef(char *a0, int a1, unsigned int a2, RatchetShipExhaust_JointStorage *a3, float f12)
{
    char *base = D_0024F930 + (a1 << 7);
    unsigned int i;

    if (a3 == 0) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    for (i = 0; i < a2; i++) {
        *(char **)(base + 0x68) = a3[i].attachment;
        func_11CE28(a0, a1, 1, 0.0f, 0.0f, f12);
    }
}
