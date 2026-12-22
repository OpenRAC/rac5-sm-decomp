/* RAC5 role
 * Symbol: func_1D95D0
 * Name: AddPositionToRunningAverage
 * Kind: descriptive
 * Subsystem: Vector math / Running average
 * Confidence: high
 * Behavior: Adds the X and Z of a sample object to the running average of
 *   the selected slot and raises the slot's count.
 * Evidence: The stored pair is scaled by the new count, the two coordinates
 *   at +0x30 and +0x38 are added, and the sum is divided by the count plus
 *   one. The meaning of a slot needs caller evidence.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D95D0; one complete USA placement
 */

/* LEVEL_02.REL:0x1D95D0 */
typedef struct {
    char pad00[0x30];
    float x;
    float y;
    float z;
} Sample;

typedef struct {
    char pad00[4];
    float v[2];
    unsigned char count;
    char pad0D[3];
} Slot;

typedef struct {
    char pad00[0x54];
    Slot *slots;
} Owner;

static __inline__ void Scale2(float *d, float *a, float f)
{
    d[0] = f * a[0];
    d[1] = f * a[1];
}

static __inline__ void AddXZ(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[2];
}

void func_1D95D0(Owner *o, Sample *b, int idx)
{
    Slot *s;
    float tmp[2];
    float inv;

    s = &o->slots[idx & 0xFF];
    inv = 1.0f;
    s->count++;
    Scale2(tmp, s->v, (float)s->count);
    AddXZ(tmp, tmp, &b->x);
    inv = inv / (float)(s->count + 1);
    Scale2(s->v, tmp, inv);
}
