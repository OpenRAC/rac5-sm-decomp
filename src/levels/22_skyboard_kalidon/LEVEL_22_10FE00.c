/* RAC5 role
 * Symbol: func_10FE00
 * Name: UpdateAirRaceCameraTweaker
 * Kind: inferred
 * Subsystem: Skyboard race / Camera
 * Confidence: high
 * Behavior: Update method of a camera tweaker in the skyboard race. It keeps
 *   the position of the followed racer, or of the player when there is none,
 *   and while active looks for the last of four trigger volumes that contains
 *   it. When one does, it applies three camera ranges and then, by mode, a
 *   distance and height, an aim point with a tilt computed from the camera's
 *   up vector, or an alternative aim point with a fixed tilt.
 * Evidence: The class callback AirRaceCameraTweaker::update points here;
 *   func_0764B0 tests each volume in cand with the stored position, mode
 *   selects among three cases, func_003638 receives the target of the chosen
 *   volume, and atan2f of the dot product with up and the horizontal distance
 *   gives the tilt. Names of the camera setters' parameters are inferred.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10FE00; one complete USA placement
 */

/* LEVEL_22.REL:0x10FE00 */
extern float sqrtf(float x);
extern float atan2f(float y, float x);

typedef struct {
    float x;
    float y;
    float z;
} V3;

typedef struct {
    char pad0[0x24];
    V3 target;
    char pad30[8];
    float height;
} Cand;

typedef struct {
    Cand *cand[4];
    Cand *alt[4];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    unsigned char mode;
    unsigned char b39;
    char pad3A[2];
    float f3C;
} Rig;

typedef struct {
    char pad0[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Rig *rig;
    V3 *pos;
} Obj;

typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x108 - 0x3C];
    unsigned short mode;
} Game;

typedef struct {
    char pad0[0x30];
    V3 pos;
} Racer;

typedef struct {
    char pad0[0xC];
    V3 up;
} View;

extern Game D_00186D40;
extern int D_00153CFC;
extern void *D_001668A4;

extern void func_0319C0(void *obj);
extern Racer *func_1311E0(void *rec, unsigned int index);
extern int func_0764B0(void *p, V3 *v);
extern void func_003468(float x, int first, float y, int second);
extern void func_003498(float x, int first, float y, int second);
extern void func_003608(float x, int first, float y, int second);
extern void func_0035B8(float x, int first, float y, int second);
extern void func_003638(V3 *vec, int first, int second, float f);
extern void func_0038C8(float v);
extern void func_0038D8(float f12, float f13);
extern void func_0032E8(unsigned long value);
extern View *func_0031D0(void);

static __inline__ void SetVec(V3 *out, V3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_10FE00(Obj *o)
{
    Rig *rig = o->rig;
    V3 *pos = o->pos;
    Game *game = &D_00186D40;
    Racer *racer;
    View *view;
    V3 d;
    V3 *target;
    unsigned int i;
    int best;
    float side;
    float ahead;

    func_0319C0(game);
    if (D_00153CFC >= 0) {
        if (D_001668A4 != 0) {
            racer = func_1311E0(D_001668A4, (unsigned char)D_00153CFC);
            if (racer != 0) {
                SetVec(pos, &racer->pos);
            } else {
                SetVec(pos, &game->pos);
            }
        }
    } else {
        SetVec(pos, &game->pos);
    }
    if (o->state != 1) {
        return;
    }
    best = -1;
    for (i = 0; i < 4; i++) {
        if (rig->cand[i] != 0 && func_0764B0(rig->cand[i], pos) != 0) {
            best = i;
        }
    }
    if (best < 0 || game->mode == 5) {
        return;
    }
    func_003468(rig->f28, rig->b39, rig->f34, 2);
    func_003498(rig->f2C, rig->b39, rig->f34, 2);
    func_003608(rig->f3C, rig->b39, rig->f34, 0);
    switch (rig->mode) {
    case 0:
        func_0038D8(rig->f24, 1.0f);
        func_0038C8(rig->f20);
        if (rig->f30 != 0.0f && game->mode != 3) {
            func_0035B8(rig->f30, rig->b39, rig->f34, 0);
        }
        break;
    case 1:
        view = func_0031D0();
        func_003638(&rig->cand[best]->target, rig->b39, 0, rig->f34);
        func_0032E8(1);
        d.x = rig->cand[best]->target.x;
        d.y = rig->cand[best]->height - pos->y;
        d.z = rig->cand[best]->target.z;
        ahead = Dot(&d, &view->up);
        side = sqrtf(d.x * d.x + d.z * d.z);
        if (ahead != 0.0f) {
            func_0035B8(atan2f(ahead, side), rig->b39, rig->f34, 0);
        }
        break;
    case 2:
        if (rig->alt[best] != 0) {
            target = &rig->alt[best]->target;
        } else {
            target = &rig->cand[best]->target;
        }
        func_003638(target, rig->b39, 0, rig->f34);
        if (rig->f30 != 0.0f && game->mode != 3) {
            func_0035B8(rig->f30, rig->b39, rig->f34, 0);
        }
        break;
    }
}
