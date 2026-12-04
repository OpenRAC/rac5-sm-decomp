/* LEVEL_01:0x10C5C0 -- stores a rolling record pointer for each of N entries and queues one helper call per entry. */

typedef struct { float x, y, z; } VEC3;
typedef struct {
    char pad_00[8];
    char attachment[0x30];
    VEC3 pos;
    char pad_44[4];
} RatchetShipExhaust_JointStorage;

extern char D_00206A70[];
extern void func_10C688(char *a, int b, int c, float d, float e, float f);

void RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStoragef(char *a0, int a1, unsigned int a2, RatchetShipExhaust_JointStorage *a3, float f12)
{
    char *base = D_00206A70 + (a1 << 7);
    unsigned int i;

    if (a3 == 0) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    for (i = 0; i < a2; i++) {
        *(char **)(base + 0x68) = a3[i].attachment;
        func_10C688(a0, a1, 1, 0.0f, 0.0f, f12);
    }
}
