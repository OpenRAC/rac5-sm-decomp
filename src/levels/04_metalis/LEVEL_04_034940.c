/* RAC5 role
 * Symbol: func_034940
 * Name: InitBotFlingerEffects
 * Kind: descriptive
 * Subsystem: Vehicles / Bot flinger
 * Confidence: high
 * Behavior: Runs once per level, guarded by D_0020DA80. For each of four
 *   texture variants (one when D_00234170 is 2) it obtains a request word and
 *   fills a row of three effect records: rows after the first are copies of
 *   row 0, and every record receives the request word of its row. It then
 *   resolves three fixed sound hashes and five hashes from D_00227438 into
 *   globals.
 * Evidence: The body is the level_setup slot shared by BotFlinger and
 *   EnemyBotFlingerVehicle. func_070000 is the accepted particle request cache
 *   lookup and func_1364E8 resolves a sound definition from a hash. The
 *   meaning of D_00234170 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x034940; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x034940 */
typedef struct {
    int unk_00[4];
    int request;
    int unk_14[12];
} Effect;

typedef struct {
    Effect effects[3];
} EffectRow;

extern unsigned char D_0020DA80;
extern int D_00234170;
extern unsigned int D_002B25C0[];
extern EffectRow D_0020D750[];
extern int D_0020D72C;
extern int D_0020D730;
extern int D_0020D734;
extern int D_0020D738[5];
extern unsigned int D_00227438[5];

extern int func_070000(unsigned int flags);
extern void *func_1364E8(unsigned int signature);

static __inline__ void CopyEffect(Effect *dst, Effect *src)
{
    *dst = *src;
}

static __inline__ unsigned int PackTexture(unsigned int texture, unsigned int mode)
{
    return (texture << 16) | mode;
}

void func_034940(void)
{
    unsigned int row;
    unsigned int column;
    unsigned int sound;
    unsigned int rows;
    int request;

    if (D_0020DA80 != 0) {
        return;
    }
    D_0020DA80 = 1;
    rows = 4;
    if (D_00234170 == 2) {
        rows = 1;
    }
    for (row = 0; row < rows; row++) {
        request = func_070000(PackTexture(D_002B25C0[row + 0x82], 0x58006041));
        for (column = 0; column < 3; column++) {
            if (row != 0) {
                CopyEffect(&D_0020D750[row].effects[column], &D_0020D750[0].effects[column]);
            }
            D_0020D750[row].effects[column].request = request;
        }
    }
    D_0020D72C = (int)func_1364E8(0xE6D21F57);
    D_0020D730 = (int)func_1364E8(0x150A68D2);
    D_0020D734 = (int)func_1364E8(0xAFD91A72);
    for (sound = 0; sound < 5; sound++) {
        D_0020D738[sound] = (int)func_1364E8(D_00227438[sound]);
    }
}
