/* RAC5 role
 * Symbol: func_1C1E88
 * Name: TryTriggerNearPlayer
 * Kind: descriptive
 * Subsystem: Triggers / Player proximity
 * Confidence: medium
 * Behavior: Returns 0 unless the player is within 1.5 units of the object's
 *   height and within 0.75 units, in the plane, of the point one forward
 *   vector away from the object. When both tests pass it reads a value from a
 *   table row chosen by the number in D_00264470 and by the selector from
 *   func_0288B8, passes it with the point, the forward vector and the object
 *   to func_01AE28, and returns 1.
 * Evidence: func_01ACA0 returns the address of a fixed position record and
 *   func_01AE28 forwards the position to a method of a global manager. That
 *   the position belongs to the player is inferred from its use in other
 *   proximity tests, and the meaning of the table value is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C1E88; one complete USA placement
 */

/* LEVEL_08.REL:0x1C1E88 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj {
    char pad[0x20];
    Vec4 forward;
    Vec4 pos;
} Obj;

typedef struct Entry {
    char pad[0x20];
    float value;
} Entry;

extern char D_00263A80[];
extern int D_00264470;

extern Vec4 *func_01ACA0(void);
extern int func_0288B8(void);
extern int func_01AE28(int a, int b, Vec4 *pos, Vec4 *dir, Obj *o, float value, float raise);
extern float fabsf(float x);

static __inline__ void AddXZ(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->z = a->z + b->z;
}

int func_1C1E88(Obj *o)
{
    Vec4 point;
    float delta[2];
    Vec4 *player;
    char *entry;
    int offset;

    player = func_01ACA0();
    if (fabsf(o->pos.y - player->y) <= 1.5f) {
        AddXZ(&point, &o->pos, &o->forward);
        delta[0] = point.x - player->x;
        delta[1] = point.z - player->z;
        if (delta[0] * delta[0] + delta[1] * delta[1] <= 0.5625f) {
            point.y = o->pos.y;
            point.w = 0.0f;
            entry = D_00263A80;
            offset = func_0288B8() * 16 + 4;
            offset += (D_00264470 - 1) * 64;
            entry += offset;
            func_01AE28(2, 2, &point, &o->forward, o, ((Entry *)entry)->value, 0.0f);
            return 1;
        }
    }
    return 0;
}
