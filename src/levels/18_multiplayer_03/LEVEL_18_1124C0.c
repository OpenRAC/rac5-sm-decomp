/* RAC5 role
 * Symbol: func_1124C0
 * Name: AddPlayerScoreForObject
 * Kind: inferred
 * Subsystem: Multiplayer / Score
 * Confidence: medium
 * Behavior: Checks whether an object's configuration has kind 0xB or 0xD or
 *   one of two special keys. If so, and the owning player exists and its word
 *   at 0xFC8 is below the limit returned by func_025C18, it adds the given
 *   amount to that player's entry in the total table. It returns nothing.
 * Evidence: The table D_001B9790 is indexed by the player's number at 0xF4
 *   minus one, and func_025C18 returns the constant 19. That the totals are
 *   scores is inferred from the per-player accumulation; the two keys are
 *   hashed names whose text is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1124C0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1124C0 */
typedef struct {
    char pad_00[0xF4];
    int index_F4;
    char pad_F8[0xED0];
    unsigned int lock_FC8;
} Player;

typedef struct {
    char pad_00[0x24];
    int key_24;
    char pad_28[0x17];
    unsigned char kind_3F;
} Cfg;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;
    char pad_44[0x14];
    Player **owner_58;
} Obj;

extern int D_001B9790[];
extern unsigned int func_025C18(void);

static __inline__ int IsSpecial(int key)
{
    return key == 0x9412C3E8 || key == 0x7C7A2E3F;
}

void func_1124C0(Obj *o, int amount)
{
    Player *p;
    Cfg *cfg;
    int scoring;

    if (o != 0) {
        cfg = o->cfg_40;
        scoring = 0;
        if (cfg->kind_3F == 0xB || cfg->kind_3F == 0xD || (unsigned char)IsSpecial(cfg->key_24)) {
            scoring = 1;
        }
        if (scoring != 0) {
            p = *o->owner_58;
            if (p != 0) {
                if (p->lock_FC8 < func_025C18()) {
                    D_001B9790[p->index_F4 - 1] = D_001B9790[p->index_F4 - 1] + amount;
                }
            }
        }
    }
}
