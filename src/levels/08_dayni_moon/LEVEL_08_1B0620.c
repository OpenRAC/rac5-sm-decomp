/* RAC5 role
 * Symbol: func_1B0620
 * Name: UpdateHazard
 * Kind: descriptive
 * Subsystem: Actors / Moving hazard
 * Confidence: medium
 * Behavior: Per-frame update of a moving hazard. It sets the volume and
 *   clears a flag of a music track, counts down a delay after which
 *   func_1B3438 becomes the next callback, and lowers the object timer by 1.
 *   In state 0 it calls func_1B0248 to move the object. In state 1, once the
 *   timer is used up, it either changes the mode when the end depth was
 *   reached, or places the object at the column where the player is expected,
 *   10 higher and 20 back, returns to state 0 and starts two sounds. The
 *   marker of the owner position is drawn every frame.
 * Evidence: func_1B0248 is the accepted falling update of the same object;
 *   func_02B1F8 steps a motion record a number of frames ahead, here the
 *   distance divided by 1.5; func_088940 starts a positional sound. The class
 *   of the object and the effect of func_1B22A0 with mode 3 are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B0620; one complete USA placement
 */

/* LEVEL_08.REL:0x1B0620 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x38];
    float z_38;
} End;

typedef struct {
    int owner_00;
    char pad_04[4];
    End *end_08;
} Links;

typedef struct {
    char pad_00[0x19C];
    void *voice_19C;
    unsigned char delay_1A0;
    char pad_1A1[0x39C - 0x1A1];
    void *voice_39C;
} Scene;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x45 - 0x3C];
    unsigned char mode_45;
    unsigned char state_46;
    char pad_47[0x54 - 0x47];
    Links *links;
    Scene *scene;
    char pad_5C[0x64 - 0x5C];
    int flags_64;
    char pad_68[0x70 - 0x68];
    float timer_70;
} Obj;

typedef struct {
    char pad_00[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct {
    char pad_00[4];
    unsigned int flags_04;
    unsigned char volume_08;
} Track;

typedef struct {
    char pad_00[0x30];
    float x_30;
    float y_34;
    float z_38;
    char pad_3C[0xB3C - 0x3C];
    char motion_B3C[4];
} Player;

extern void (*D_002853B8)(void);
extern Player D_002843D0;
extern char D_00284298[];
extern Sound *D_003E7BA0[2];

extern Track *func_08FEC8(int mask);
extern Track *func_08FF00(int mask);
extern void func_0900B8(int mask, int volume, int limit);
extern void func_090168(int mask, int value);
extern void func_16F600(int owner, Vec3 *out);
extern void func_1B0248(Obj *o);
extern void func_1B22A0(Obj *o, int previous, int next);
extern void func_1B3438(void);
extern void func_1B36E8(Vec3 *pos);
extern int func_233E00(float x);
extern void func_02B1F8(char *motion, Vec3 *out, int steps, char *gravity);
extern void func_088940(Obj *o, Sound *sound, void **voice, int loop, int c4, int b1, int priority, int b0, float f0, float f1, float f2, float f3);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Play(Obj *o, Sound *sound, void **voice)
{
    if (sound != 0)
        func_088940(o, sound, voice, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
}

void func_1B0620(Obj *o)
{
    Vec3 pos;
    Vec3 point;
    Scene *scene;
    Links *links;
    Player *player;
    float gap;
    int steps;

    scene = o->scene;
    links = o->links;
    func_0900B8(2, func_08FEC8(2)->volume_08, 0xFF);
    func_090168(2, func_08FF00(2)->flags_04 & 0xFFFFFFEF);
    if (scene->delay_1A0 != 0) {
        scene->delay_1A0--;
        if (scene->delay_1A0 == 0)
            D_002853B8 = func_1B3438;
    }
    func_16F600(links->owner_00, &pos);
    o->timer_70 -= 1.0f;
    switch (o->state_46) {
    case 0:
        func_1B0248(o);
        break;
    case 1:
        if (o->timer_70 <= 0.0f) {
            if (links->end_08->z_38 <= pos.z) {
                func_1B22A0(o, o->mode_45, 3);
                return;
            }
            Copy(&o->pos, &pos);
            player = &D_002843D0;
            o->pos.y += 10.0f;
            o->pos.z += -20.0f;
            gap = player->z_38 - (o->pos.z + 10.0f);
            if (gap < 5.0f) {
                o->pos.x = player->x_30;
                o->pos.z += gap - 0.75000006f;
            } else {
                steps = func_233E00(gap / 1.5000001f + 0.5f);
                func_02B1F8(player->motion_B3C, &point, steps, D_00284298);
                o->pos.x = point.x;
            }
            o->state_46 = 0;
            o->flags_64 &= ~0x20;
            Play(o, D_003E7BA0[0], &scene->voice_39C);
            Play(o, D_003E7BA0[1], &scene->voice_19C);
        }
        break;
    }
    pos.z += 27.0f;
    func_1B36E8(&pos);
}
