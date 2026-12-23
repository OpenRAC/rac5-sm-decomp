/* LEVEL_03:0x141010 -- switches a mode byte and releases a held object when entering mode 1. */
struct Held {
    char pad[0x64];
    unsigned int flags;
};
struct A {
    char pad[0xC];
    struct Held *held;
};
struct B {
    char pad[0x15];
    unsigned char flag;
};
struct Obj {
    char pad[0x45];
    unsigned char mode;
    char pad46[0x0E];
    struct A *a;
    struct B *b;
};
extern char D_00234F78[];
extern int func_12CF30(void);
extern void func_12CFB8(unsigned int value);
extern int func_12CF60(void);
extern void func_0B8D50(void *first, void *second);
extern void func_12D008(unsigned int value);
extern void func_07C468(struct Held *h, int a);

void func_141010(struct Obj *o, unsigned char from, unsigned char to)
{
    struct A *a;
    struct B *b;
    int r;
    if (from != to) {
        a = o->a;
        b = o->b;
        if (to == 1) {
            r = func_12CF30();
            func_12CFB8(0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                if (func_12CF60()) {
                    func_0B8D50(D_00234F78, (void *)0x2B8);
                    func_12D008(0);
                }
            } while (0);
            if (r != 0) {
                if (a->held != 0) {
                    if (a->held->flags & 1) {
                        func_07C468(a->held, 1);
                        a->held = 0;
                    }
                }
                b->flag = 1;
            }
        }
        o->mode = to;
    }
}

/* RAC5 role
 * Symbol: func_141010
 * Name: SetAirRaceInvitationState
 * Kind: descriptive
 * Subsystem: Moby / AirRaceInvitation
 * Confidence: high
 * Behavior: Changes the state of an air race invitation; a change to the
 *   same state does nothing. On entering state 1 it reads and clears two
 *   results of the race in global flag 0x4B. Bit 0x20 shows the skill point
 *   message. Bit 0x40 shuts down the start camera object and asks for the
 *   player to be moved to the warp position.
 * Evidence: The activate and update callbacks of the class
 *   AirRaceInvitation call it. The placement variables of the class are
 *   startTrigger, playerWarpPos, movieQueueTrigger and startCam, and the
 *   object at 0x0C is the last of them. LEVEL_03:0x141118 moves the player
 *   while the byte at 0x15 is set. D_00234F78 holds mt_got_a_skill_point,
 *   the race update at LEVEL_22:0x1305B8 sets bit 0x20, and func_07C468
 *   ends an object. That bit 0x40 stands for a finished visit to the race
 *   is read from its writers in the race module.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x141010; 2 complete USA placements
 *   share this behavior
 */
