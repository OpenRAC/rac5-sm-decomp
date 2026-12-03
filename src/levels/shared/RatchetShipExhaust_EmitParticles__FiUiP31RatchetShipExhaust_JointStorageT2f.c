typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[8];
    char attachment[0x30];
    VEC3 pos;
    char pad_44[4];
} RatchetShipExhaust_JointStorage;

extern float sqrtf(float);
extern void RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStoragef(char *a, int b, unsigned int count, RatchetShipExhaust_JointStorage *storage, float scale) __asm__("func_10C5C0");

static __inline__ void VEC3_Sub(VEC3 *r, const VEC3 *a, const VEC3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ void VEC3_Add(VEC3 *r, const VEC3 *a, const VEC3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ float VEC3_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void VEC3_SetLength(VEC3 *v, float len)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float s;

    if (len2 < 2.3841858e-07f) {
        return;
    }
    s = len / sqrtf(len2);
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

void RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f(char *a, unsigned int count, RatchetShipExhaust_JointStorage *target, RatchetShipExhaust_JointStorage *current, float scale)
{
    VEC3 step[2];
    float dist[2] = { 0.0f, 0.0f };
    unsigned int i;
    unsigned int k;
    int j;

    for (i = 0; i < count; i++) {
        VEC3_Sub(&step[i], &target[i].pos, &current[i].pos);
        dist[i] = VEC3_Length(&step[i]);
        VEC3_SetLength(&step[i], 0.125f);
    }
    for (j = 0; j < count; j++) {
        RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStoragef(a, j, count, target, scale);
    }
    while (dist[0] > 0.25f || dist[1] > 0.25f) {
        for (k = 0; k < count; k++) {
            VEC3_Add(&current[k].pos, &current[k].pos, &step[k]);
            dist[k] = dist[k] - 0.125f;
        }
        for (j = 0; j < 2; j++) {
            RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStoragef(a, j, count, current, scale);
        }
    }
}
