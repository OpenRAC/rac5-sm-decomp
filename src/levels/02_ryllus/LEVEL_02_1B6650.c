/* RAC5 role
 * Symbol: func_1B6650
 * Name: ChooseChaseState
 * Kind: descriptive
 * Subsystem: AI / Behavior
 * Confidence: medium
 * Behavior: Picks the next behavior code of an actor. It returns 1 when
 *   neither a valid target nor a free slot is found. Otherwise it moves the
 *   actor's slot claim if the target slot changed, issues the setup call for
 *   the target and runs one movement step. While the step is still going it
 *   returns 9 or 8 by whether the player is within 6 units when the actor is
 *   in state 8, and otherwise 7 or 10 by whether the player is at least 8
 *   units away. After the step it returns 13 when the actor's timer has run
 *   out and the result was 2, and 14 in all other cases.
 * Evidence: func_1B6550 and func_1B79C8 update the slot index at 0x69,
 *   func_167A78 and func_1679C8 release and take a slot, and func_031B88
 *   forwards to the movement step used by LEVEL_02 0x1B4470. func_01ACC0
 *   returns the global object assumed to be the player; the names of the
 *   states are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B6650; one complete USA placement
 */

/* LEVEL_02.REL:0x1B6650 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x60];
    void *w_60;
    int w_64;
    unsigned char b_68;
    unsigned char b_69;
    unsigned char b_6A;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[9];
    unsigned char b_45;
    char pad_46[0xE];
    State *state;
    char pad_58[0x18];
    float f_70;
} Actor;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Player;

extern int func_1B6550(Actor *a);
extern int func_1B79C8(Actor *a);
extern void func_167A78(void *w, unsigned char b);
extern void func_1679C8(int w, int b, int c);
extern void func_1D9698(void *w, unsigned int b);
extern int func_031B88(void *s, void *a, int w, int b, float f0, float f1, int one);
extern Player *func_01ACC0(void);

int func_1B6650(Actor *a)
{
    State *s;
    unsigned int old;
    int r;
    float d2;

    s = a->state;
    old = s->b_69;
    if (func_1B6550(a) == 0 && func_1B79C8(a) == 0) {
        return 1;
    }
    if (old != s->b_69) {
        func_167A78((void *)s->w_64, s->b_68);
        func_1679C8(s->w_64, s->b_68, s->b_69);
    }
    func_1D9698(s->w_60, s->b_69);
    r = func_031B88(s, a, s->w_64, s->b_6A, 0.9f, 1.5f, 1);
    if (r == 0) {
        Vec3 *pos = &a->pos;
        Player *p = func_01ACC0();
        float dx = pos->x - p->pos.x;
        float dz = pos->z - p->pos.z;

        d2 = dx * dx + dz * dz;
        if (a->b_45 == 8) {
            if (d2 <= 36.0f) {
                return 9;
            }
            return 8;
        }
        if (64.0f <= d2) {
            return 7;
        }
        return 10;
    }
    if (r != 2) {
        return 0xE;
    }
    if (!(a->f_70 <= 0.0f)) {
        return 0xE;
    }
    return 0xD;
}
