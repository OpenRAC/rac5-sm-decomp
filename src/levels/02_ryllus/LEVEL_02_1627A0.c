/* Tests the height and planar distance from the reference position to the object. */
typedef struct {
    float x, y, z, w;
} Vec4;

extern void func_01AC80(Vec4 *out);

static __inline__ void Subtract3(Vec4 *out, const Vec4 *pos)
{
    out->x -= pos->x;
    out->y -= pos->y;
    out->z -= pos->z;
}

int func_1627A0(char *object)
{
    Vec4 delta;

    func_01AC80(&delta);
    Subtract3(&delta, (const Vec4 *)(object + 0x30));
    delta.y += 1.313f;
    if (0.4f < __builtin_fabsf(delta.y))
        return 0;
    return delta.x * delta.x + delta.z * delta.z < 2.25f;
}
