/* USA LEVEL_18.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_150520.c
   (LEVEL_16.REL 0x150520), placed at 0x14EC98..+208. Calls and data
   use this module's local addresses; the comments below describe the original. */
struct Q16 {
    void *first;
    int flag;
};

struct P16 {
    char pad0[0x45];
    unsigned char b45;
    char pad1[0x58 - 0x46];
    struct Q16 *q;
    char pad2[0x64 - 0x5C];
    unsigned int flags;
    char pad3[0x70 - 0x68];
    int z70;
};

extern char D_001D5118[];
extern char D_001D5128[];

void func_036A40(void *p);
void func_1162F0(void *p);
void func_14EA50(struct P16 *p, int a, int b);
void func_0A6F20(int i, char *file, int line);

void func_150520(struct P16 *p)
{
    struct Q16 *q;
    void *s0;
    int i;

    q = p->q;
    s0 = q->first;
    if (s0 != 0) {
        func_036A40(s0);
        q->first = 0;
        func_1162F0(s0);
    }
    p->z70 = 0;
    p->b45 = 2;
    p->flags = p->flags | 0x20;
    func_14EA50(p, 0, 0);
    for (i = 0; i < 2; i++) {
        if (q->flag != 0) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 11 of 52 words differ */ func_0A6F20(i, D_001D5118, 0x697); } while (0);
        } else {
            func_0A6F20(i, D_001D5128, 0x698);
        }
    }
}

/* RAC5 role
 * Symbol: func_150520
 * Name: ScoreFlag
 * Kind: descriptive
 * Subsystem: Multiplayer / Capture the flag
 * Confidence: high
 * Behavior: Completes the capture of a flag. It takes the flag away from
 *   its carrier, counts a point for him and sends the flag back to its base
 *   without the usual message. Then both players hear and read that the red
 *   team scored when it was the blue flag, or that the blue team scored
 *   otherwise.
 * Evidence: The strings are mp54_red_scored and mp55_blue_scored.
 *   LEVEL_16:0x150488 calls this function when the carrier is within 6
 *   units of the object that the placement variables of the class FlagCTF
 *   name enemyBase. func_036A40 clears the carried object of a player,
 *   func_1162F0 raises his count and adds up both teams, and func_14EA50 is
 *   the accepted return of a flag.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x14EC98; 4 complete USA placements
 *   share this behavior
 */
