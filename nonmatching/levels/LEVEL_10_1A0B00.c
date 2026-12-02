/* USA LEVEL_10.REL 0x1A0B00. 356-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 360 linked bytes, 87 differing words, first differing word +0x8.
 * The hit result can be used before the three point words have been
 * initialized. Recover the caller's stack ownership on that path and the
 * ordering of the sound preparation.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct Voice Voice;
typedef struct Obj Obj;

typedef void (*OnHit)(Obj *, float, int, int, Vec4 *, Vec3 *, Obj *);
typedef struct {
    char pad_00[0x20];
    OnHit hit;
} Operations;

typedef struct {
    char pad_00[0x90];
    Obj *ignore;
} State;

struct Obj {
    char pad_00[0x20];
    Vec3 direction;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Operations *ops;
    char pad_44[0x14];
    State *state;
    char pad_5C[0x14];
    float timer;
};

typedef struct {
    char pad_00[0x10];
    Obj *blocker;
    int kind;
    Vec3 point;
    float dist;
} Hit;

typedef struct {
    char pad_00[0x14];
    float f14, f18, f1C, f20;
} Sound;

extern Sound *D_00211818;
extern void *memcpy(void *, const void *, unsigned int);
extern void func_1A0020(Obj *, Vec3 *);
extern int func_1A0C68(Obj *, Hit *, Vec3 *, Obj *);
extern void func_0EF270(unsigned int, float *);
extern void func_081000(Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern void func_07CCA0(Obj *, int);

int func_1A0B00(Obj *o)
{
    State *state = o->state;
    Vec3 *pos = &o->position;
    Vec3 origin;
    Hit hit;

    o->timer -= 1.0f;
    if (o->timer <= 0.0f) {
        func_0EF270(0, &pos->x);
    } else {
        origin.x = pos->x;
        origin.y = pos->y;
        origin.z = pos->z;
        func_1A0020(o, pos);
        if (!func_1A0C68(o, &hit, &origin, state->ignore)) {
            return 0;
        }
        if (hit.kind == 2) {
            Vec4 point;
            OnHit callback;

            memcpy(&point, &hit.point, sizeof(hit.point));
            point.w = 1.0f;
            callback = hit.blocker->ops->hit;
            if (callback) {
                callback(hit.blocker, 5.0f, 1, 1, &point, &o->direction, o);
            }
        }
        func_0EF270(0, &pos->x);
    }

    if (D_00211818) {
        Sound *sound = D_00211818;
        func_081000(o, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->f14, sound->f18, sound->f1C, sound->f20);
    }
    func_07CCA0(o, 1);
    return 1;
}
