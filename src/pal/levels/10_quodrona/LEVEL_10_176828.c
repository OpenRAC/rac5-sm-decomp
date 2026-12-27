/* RAC5 role
 * Symbol: func_176828
 * Name: TickStateTimer
 * Kind: inferred
 * Subsystem: Level objects
 * Confidence: medium
 * Behavior: Counts down a timer and returns 3 on the exit path or -1 while
 *   waiting.
 * Evidence: The exit test compares the result of func_173020 with 8 and
 *   checks func_173228. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x177B88
 */

typedef struct {
    char pad_00[4];
    float timer;
} Timer;

typedef struct {
    char pad_00[0x74];
    unsigned int flags;
    char pad_78[0x60];
    float fD8;
} Self;

extern void func_173718(Self *self);
extern int func_173020(char *object);
extern int func_173228(unsigned char *a0);

int func_176828(Timer *t, Self *self)
{
    func_173718(self);
    if (t->timer > 0.0f) {
        if (self->flags & 0x4000)
            self->fD8 += 0.0159999989f;
    } else if (func_173020((char *)self) != 8 || func_173228((unsigned char *)self) != 0) {
        return 3;
    }
    t->timer -= (1.0f / 25);
    return -1;
}
