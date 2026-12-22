/* RAC5 role
 * Symbol: func_037478
 * Name: InitBotFlingerEffects
 * Kind: descriptive
 * Subsystem: Vehicles / Bot flinger
 * Confidence: high
 * Behavior: Runs once per level, guarded by D_00209580. For each of four
 *   texture variants (one when D_0022F770 is 2) it obtains a request word and
 *   fills a row of three effect records: rows after the first are copies of
 *   row 0, and every record receives the request word of its row. It then
 *   resolves three fixed sound hashes and five hashes from D_00222A38 into
 *   globals.
 * Evidence: The body is the level_setup slot shared by BotFlinger and
 *   EnemyBotFlingerVehicle. func_0738A0 is the accepted particle request cache
 *   lookup and func_130418 resolves a sound definition from a hash. The
 *   meaning of D_0022F770 is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x037478; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x037478 */
typedef struct {
    int unk_00[4];
    int request;
    int unk_14[12];
} Effect;

typedef struct {
    Effect effects[3];
} EffectRow;

extern unsigned char D_00209580;
extern int D_0022F770;
extern unsigned int D_002AF2C0[];
extern EffectRow D_00209250[];
extern int D_0020922C;
extern int D_00209230;
extern int D_00209234;
extern int D_00209238[5];
extern unsigned int D_00222A38[5];

extern int func_0738A0(unsigned int flags);
extern void *func_130418(unsigned int signature);

static __inline__ void CopyEffect(Effect *dst, Effect *src)
{
    *dst = *src;
}

static __inline__ unsigned int PackTexture(unsigned int texture, unsigned int mode)
{
    return (texture << 16) | mode;
}

void func_037478(void)
{
    unsigned int row;
    unsigned int column;
    unsigned int sound;
    unsigned int rows;
    int request;

    if (D_00209580 != 0) {
        return;
    }
    D_00209580 = 1;
    rows = 4;
    if (D_0022F770 == 2) {
        rows = 1;
    }
    for (row = 0; row < rows; row++) {
        request = func_0738A0(PackTexture(D_002AF2C0[row + 0x82], 0x58006041));
        for (column = 0; column < 3; column++) {
            if (row != 0) {
                CopyEffect(&D_00209250[row].effects[column], &D_00209250[0].effects[column]);
            }
            D_00209250[row].effects[column].request = request;
        }
    }
    D_0020922C = (int)func_130418(0xE6D21F57);
    D_00209230 = (int)func_130418(0x150A68D2);
    D_00209234 = (int)func_130418(0xAFD91A72);
    for (sound = 0; sound < 5; sound++) {
        D_00209238[sound] = (int)func_130418(D_00222A38[sound]);
    }
}
