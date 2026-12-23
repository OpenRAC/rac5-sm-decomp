/* RAC5 role
 * Symbol: func_037678
 * Name: SetPlayerVisible
 * Kind: descriptive
 * Subsystem: Player / Visibility
 * Confidence: medium
 * Behavior: Shows or hides the object of the player: it sets or clears the
 *   hidden bit of its flags by the argument. When the player is hidden in
 *   state 0x21, the movement mode of that state is left.
 * Evidence: Bit 5 of the flag word is the hidden bit of an object.
 *   func_055DA0 leaves the movement mode by stopping its sound.
 *   LEVEL_01:0x03C060 calls this function together with others of the same
 *   kind for the parts of the player.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x037678; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x037678 */
struct Sub {
    unsigned char pad0[0x64];
    int w64;
};

struct Obj {
    unsigned char pad0[0x100];
    short h100;
    unsigned char pad1[0x59C - 0x102];
    struct Sub *p59C;
};

extern void func_055DA0(struct Obj *);

void func_037678(struct Obj *o, int flag)
{
    struct Sub *s;

    s = o->p59C;
    s->w64 = (s->w64 & -33) | (((flag ^ 1) & 1) << 5);
    if (o->h100 == 0x21) {
        if (flag == 0) {
            func_055DA0(o);
        }
    }
}
