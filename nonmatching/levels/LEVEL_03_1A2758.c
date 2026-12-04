/* USA LEVEL_03.REL:0x1A2758. Retained C candidate.
 * gnu-ee-trial-divpad/gnu-ee-trial -O2 -G0. 376/380 bytes, 35 differing
 * words, first at +0x6C. Recover the 3D cross-product helper and final
 * output-store schedule around the second target-position read.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xB3];
    unsigned char side;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x18];
    State *state;
} Obj;

extern const Vec3 D_00230D88;
extern char *func_01A0E0(void);
extern float sqrtf(float);

void func_1A2758(Obj *obj, Vec3 *out)
{
    State *state = obj->state;
    const Vec3 *target = (const Vec3 *)func_01A0E0();
    Vec3 delta;
    Vec3 offset;
    float d2;
    float side;

    delta.x = target->x - obj->pos.x;
    delta.z = target->z - obj->pos.z;
    d2 = delta.x * delta.x + delta.z * delta.z;
    if (!(d2 < 0.0000002384185791015625f)) {
        float inv = 1.0f / sqrtf(d2);
        delta.x *= inv;
        delta.z *= inv;
    }
    delta.y = 0.0f;

    offset.x = D_00230D88.y * delta.z - D_00230D88.z * delta.y;
    offset.y = D_00230D88.z * delta.x - D_00230D88.x * delta.z;
    offset.z = D_00230D88.x * delta.y - D_00230D88.y * delta.x;
    target = (const Vec3 *)func_01A0E0();
    side = -5.0f;
    if (state->side != 0)
        side = 5.0f;
    out->x = target->x + offset.x * side;
    out->y = 16.200000762939453f;
    out->z = target->z + offset.z * side;
}
