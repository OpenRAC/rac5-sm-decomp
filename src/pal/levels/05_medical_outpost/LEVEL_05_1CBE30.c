/* RAC5 role
 * Symbol: func_1CBE30
 * Name: ChooseCometDirection
 * Kind: descriptive
 * Subsystem: Weapons / Suck Cannon
 * Confidence: high
 * Behavior: Checks up to three hits within ten units and aims at the first candidate
 *   that differs from a compared entry. With no hits, turns by 30 to 60 degrees and
 *   reverses direction.
 * Evidence: SuckCannonComet_Update calls this routine. The inner loop accepts a single
 *   unequal pointer. It normalizes the result unless the squared length is nearly zero.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1CD2F8
 */
extern float sqrtf(float x);
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char pad0[0x10];
    Vec3 dir;
    unsigned char pad1C[0x14];
    void *ignored[3];
    unsigned char pad3C[0x4];
    unsigned char state;
} MoveState;

typedef struct {
    unsigned char pad0[0x30];
    Vec3 pos;
    unsigned char pad3C[0x1C];
    MoveState *move;
} Obj;

extern unsigned int func_01B980(void **out, int max, Vec3 *pos, int a3, int a4, int a5, int a6, float range);
extern void func_07DE50(void *obj, Vec3 *out, int a2, int a3);
extern void func_11FE80(void *a, void *b, float angle);

void func_1CBE30(Obj *o)
{
    void *hits[4];
    Vec3 targetPos;
    MoveState *st = o->move;
    unsigned int count = func_01B980(hits, 3, &o->pos, 0x129, 0x101, 0x22, 1, 10.0f);

    if (count != 0) {
        unsigned int i;
        for (i = 0; i < count; i++) {
            unsigned int j;
            for (j = 0; j < 3; j++) {
                if (hits[i] != st->ignored[j]) {
                    Vec3 *dir = &st->dir;
                    Vec3 *pos = &o->pos;
                    float lenSq;
                    func_07DE50(hits[i], &targetPos, 0, 0);
                    st->dir.x = targetPos.x - o->pos.x;
                    dir->y = targetPos.y - pos->y;
                    dir->z = targetPos.z - pos->z;
                    lenSq = st->dir.x * st->dir.x + dir->y * dir->y + dir->z * dir->z;
                    if (!(lenSq < 2.384185791015625e-7f)) {
                        float inv = 1.0f / sqrtf(lenSq);
                        st->dir.x *= inv;
                        dir->y *= inv;
                        dir->z *= inv;
                    }
                    st->state = 1;
                    return;
                }
            }
        }
    } else {
        float angle = (float)rand() * 4.656612873077392578125e-10f * 0.52359879f + 0.52359879f;
        Vec3 *dir = &st->dir;
        (void)rand();
        func_11FE80(dir, dir, angle);
        st->dir.x = -st->dir.x;
        dir->y = -dir->y;
        dir->z = -dir->z;
    }
}
