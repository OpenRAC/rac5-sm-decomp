/* LEVEL_01.REL:0x04D7D8, pinned / gnu-ee-trial.
 * Linked size is 644 bytes. Retail size is 664 bytes. The first differing word is at +0x20.
 * Recover the transition comparison order and review the cleanup stub contract.
 */
struct TransitionActor {
    char pad000[0xD8];
    unsigned int flags;
    char pad0DC[0x102 - 0xDC];
    short pending;
    char pad104[0x15C - 0x104];
    float time;
    unsigned int step;
    char pad164[0x334 - 0x164];
    void *auxiliary;
    char pad338[0x36C - 0x338];
    int state;
    char pad370[0x59C - 0x370];
    char *object;
};

struct PlayMode {
    char pad00[0x24];
    int mode;
};

struct TransitionCounter {
    char pad00[0x0A];
    unsigned char current;
    char pad0B[3];
    unsigned char limit;
};

extern struct PlayMode *D_001F3FAC;
extern const float D_0020E3B8[];
extern int D_0021A7F0;
extern struct TransitionCounter D_00230F30;

extern int func_07CAB8(char *object, int value);
extern int func_04DAA0(struct TransitionActor *actor, int state, float time);
extern void func_135E18(void *auxiliary);
extern int func_04DA70(struct TransitionActor *actor, int state, int a2, int a3,
                         float start, float end);

void func_04D7D8(struct TransitionActor *actor)
{
    if ((unsigned int)actor->state - 0x55 < 2) {
        int started = 0;
        int ready;

        if (actor->time == 0.0f) {
            if (D_001F3FAC->mode != 2 || (actor->flags & 0x4100)) {
                if (actor->flags & 0x4000) {
                    actor->step = 2;
                    actor->time = D_0020E3B8[2];
                    started = 1;
                    if (D_0021A7F0 == 8 &&
                        (unsigned int)D_00230F30.limit - 1 < 0x3F) {
                        D_00230F30.current++;
                    }
                }
            }
        }

        ready = func_07CAB8(actor->object, 0);
        if (ready || started) {
            actor->state = actor->state == 0x55 ? 0x57 : 0x58;
            if (ready) {
                func_04DAA0(actor, actor->state, 0.0f);
            } else {
                func_135E18(actor->auxiliary);
                func_04DA70(actor, actor->state, 0, 1, 0.15f, 0.0f);
            }
        }
        return;
    }

    if (actor->time == 0.0f) {
        if (D_001F3FAC->mode != 2 || (actor->flags & 0x4100)) {
            if (actor->flags & 0x4000) {
                actor->step = 2;
                actor->time = D_0020E3B8[2];
                if (D_0021A7F0 == 8 &&
                    (unsigned int)D_00230F30.limit - 1 < 0x3F) {
                    D_00230F30.current++;
                }
            }
        }
    }

    if (func_07CAB8(actor->object, 0) && actor->time == 0.0f) {
        unsigned int next = actor->step + 1;
        const unsigned int last = 2;

        if (D_0021A7F0 == 8 &&
            (unsigned int)D_00230F30.limit - 1 < 0x3F) {
            D_00230F30.current = 0;
        }
        actor->time = D_0020E3B8[actor->step];
        actor->step = *(next < last ? &next : &last);
        actor->pending = 0x47;
    }
}
