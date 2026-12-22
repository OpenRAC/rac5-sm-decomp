/* RAC5 role
 * Symbol: func_037BB8
 * Name: InitBotFlingerEffects
 * Kind: descriptive
 * Subsystem: Vehicles / Bot flinger
 * Confidence: high
 * Behavior: Runs once per level, guarded by D_0023D480. For each of four
 *   texture variants (one when D_00264470 is 2) it obtains a request word and
 *   fills a row of three effect records: rows after the first are copies of
 *   row 0, and every record receives the request word of its row. It then
 *   resolves three fixed sound hashes and five hashes from D_00257738 into
 *   globals.
 * Evidence: The body is the level_setup slot shared by BotFlinger and
 *   EnemyBotFlingerVehicle. func_073C68 is the accepted particle request cache
 *   lookup and func_13B5A0 resolves a sound definition from a hash. The
 *   meaning of D_00264470 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x037BB8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x037BB8 */
typedef struct {
    int unk_00[4];
    int request;
    int unk_14[12];
} Effect;

typedef struct {
    Effect effects[3];
} EffectRow;

extern unsigned char D_0023D480;
extern int D_00264470;
extern unsigned int D_002E7040[];
extern EffectRow D_0023D150[];
extern int D_0023D12C;
extern int D_0023D130;
extern int D_0023D134;
extern int D_0023D138[5];
extern unsigned int D_00257738[5];

extern int func_073C68(unsigned int flags);
extern void *func_13B5A0(unsigned int signature);

static __inline__ void CopyEffect(Effect *dst, Effect *src)
{
    *dst = *src;
}

static __inline__ unsigned int PackTexture(unsigned int texture, unsigned int mode)
{
    return (texture << 16) | mode;
}

void func_037BB8(void)
{
    unsigned int row;
    unsigned int column;
    unsigned int sound;
    unsigned int rows;
    int request;

    if (D_0023D480 != 0) {
        return;
    }
    D_0023D480 = 1;
    rows = 4;
    if (D_00264470 == 2) {
        rows = 1;
    }
    for (row = 0; row < rows; row++) {
        request = func_073C68(PackTexture(D_002E7040[row + 0x82], 0x58006041));
        for (column = 0; column < 3; column++) {
            if (row != 0) {
                CopyEffect(&D_0023D150[row].effects[column], &D_0023D150[0].effects[column]);
            }
            D_0023D150[row].effects[column].request = request;
        }
    }
    D_0023D12C = (int)func_13B5A0(0xE6D21F57);
    D_0023D130 = (int)func_13B5A0(0x150A68D2);
    D_0023D134 = (int)func_13B5A0(0xAFD91A72);
    for (sound = 0; sound < 5; sound++) {
        D_0023D138[sound] = (int)func_13B5A0(D_00257738[sound]);
    }
}
