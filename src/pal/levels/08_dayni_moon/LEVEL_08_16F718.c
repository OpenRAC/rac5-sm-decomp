/* RAC5 role
 * Symbol: func_16F718
 * Name: TriggerChaseObjects
 * Kind: descriptive
 * Subsystem: Level logic / Combine chase
 * Confidence: high
 * Behavior: During the combine chase, after the sample reaches 1/50, checks a radius of
 *   0.75 around a point raised by 0.75 and a radius of one around each linked position.
 * Evidence: TriggerObjectsNearPoint receives the raised point first. The loop skips empty
 *   slots among twelve possible anchors.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x170A40
 */
struct Vec3 {
    float x, y, z;
};
struct Anchor {
    char pad[0x30];
    struct Vec3 pos;
};
struct Slot {
    struct Anchor *item;
    char pad[0x18];
};
struct Owner {
    char pad[0x58];
    struct Slot *slots;
};
extern struct Anchor D_002843D0;
extern float func_01ACC0(float *out);
extern void func_16F680(struct Vec3 *v, float s);

void func_16F718(struct Owner *o)
{
    float t[4];
    struct Vec3 v;
    unsigned i;
    int off;
    struct Anchor *a;
    struct Vec3 *p;
    struct Anchor *d;

    if (func_01ACC0(t) < (1.0f / 50.0f))
        return;
    d = &D_002843D0;
    p = &d->pos;
    v.x = d->pos.x;
    v.y = p->y + 0.75f;
    v.z = p->z;
    func_16F680(&v, 0.75f);
    for (i = 0, off = 0; i < 12; i++, off += 0x1C) {
        a = *(struct Anchor **)((char *)o->slots + off);
        if (a)
            func_16F680(&a->pos, 1.0f);
    }
}
