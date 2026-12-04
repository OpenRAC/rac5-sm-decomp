/* USA LEVEL_01.REL 0x047D60, 616-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 544 bytes with 150 differing words,
 * first difference +0x8 in LEVEL_01.
 * Use the accepted 047598 sound path as a control for flag halfword stores and
 * the shared action tail. Then recheck the prologue and pointer guard.
 */
typedef struct SoundParams {
    char pad[0x14];
    float f0, f1, f2, f3;
} SoundParams;

typedef struct {
    char pad[0x24];
    int mode;
} Settings;

typedef struct Obj Obj;
typedef struct Voice Voice;

typedef struct {
    char pad0[0xd4];
    unsigned int state_flags;
    unsigned int action_flags;
    char pad_dc[4];
    float cooldown;
    char pad_e4[0x1e];
    unsigned short action;
    char pad_104[0x138];
    float speed;
    char pad_240[0x364];
    Obj *object;
    char pad_5a8[4];
    void *related;
    char pad_5b0[0x3f0];
    int category;
    char pad_9a4[0x29];
    unsigned char active;
} Actor;

extern Settings *D_001F3FAC;
extern SoundParams *D_001F4614;
extern int func_0250E8(int, int);
extern int func_023CC8(char *);
extern void func_0809D0(Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern int func_1C75A8(char *);
extern void func_023B90(char *, int);
extern int func_023B38(char *);
extern unsigned char func_023B70(char *);

void func_047D60(Actor *actor)
{
    unsigned int mask;

    if ((unsigned int)(unsigned long)actor + 0xc0u == 0)
        return;

    mask = D_001F3FAC->mode == 2 ? 0x4100 : 0x4000;
    if (actor->action_flags & mask) {
        if (actor->related == 0) {
            actor->action = 3;
            mask = D_001F3FAC->mode == 2 ? 0x4100 : 0x4000;
            actor->action_flags &= ~mask;
        } else if (0.001f < actor->speed || (actor->state_flags & 0x10) != 0 ||
                   0.0f < actor->cooldown) {
            actor->action = 0xe;
        } else {
            actor->action = 0x49;
        }
    } else if (D_001F4614 != 0 && actor->object != 0) {
        mask = D_001F3FAC->mode == 2 ? 0x2200 : 0x2000;
        if ((actor->action_flags & mask) != 0 &&
            func_0250E8(actor->category, -1) && !func_023CC8((char *)actor)) {
            SoundParams *sound = D_001F4614;

            if (sound != 0)
                func_0809D0(actor->object, (int)sound, 0, 0, 0, 0, 0, 1,
                             sound->f0, sound->f1, sound->f2, sound->f3);
        }
    }

    if (actor->action_flags & 0x8000) {
        if (actor->category != 1) {
            func_023B90((char *)actor, 1);
            actor->action = 0x24;
            return;
        }
        if (func_1C75A8((char *)actor->object)) {
            if (actor->category != 1)
                func_023B90((char *)actor, 1);
            actor->action = 0x24;
            return;
        }
    }

    if (actor->object != 0 && actor->active && actor->category != 1 &&
        func_023B38((char *)actor) == 6 && func_023B70((char *)actor) == 0xb)
        actor->action = 0x48;
}
