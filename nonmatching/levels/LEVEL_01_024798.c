/* USA LEVEL_01.REL:0x024798, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 360/388 bytes, 79 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/15 placements.
 * Reopen: Recover the local max/min and float-conversion register lifetimes, then audit the relevant accepted upgrade helpers and local bindings.
 * No matching credit.
 */
typedef struct {
    unsigned char pad00[0x3c];
    int level;
    unsigned int field40;
    unsigned int points;
    int time;
} GadgetRecord;

typedef struct {
    unsigned char pad00[0x20];
    unsigned int limit;
} UpgradeStats;

extern long long func_024728(int mode, int field);
extern int func_024628(int mode, int field);
extern int func_0252D8(int mode, int field);
extern UpgradeStats *func_0246D0(int mode, int index, int field);
extern int func_024560(unsigned int mode, int field);
extern int func_028290(void);
extern unsigned int fptoui(float) __asm__("func_1EB278");
extern void func_0244C0(long long mode, long long field);
extern int D_0021A7F0;

int func_024798(int mode, unsigned int points, int field)
{
    GadgetRecord *record;
    unsigned int limit;
    unsigned int total;
    int index;

    if (!func_024728(mode, field))
        return 0;
    record = (GadgetRecord *)func_024628(mode, field);
    index = func_0252D8(mode, field);
    limit = func_0246D0(mode, index, -1)->limit;

    if (!func_024560(mode, -1)) {
        int player;
        int factor = 1;
        unsigned int maxPoints;

        if (func_028290())
            player = D_0021A7F0 + 10;
        else
            player = D_0021A7F0;

        if (record->time != 0) {
            int difference = player - record->time - record->level;
            factor = difference > 1 ? difference : 1;
        }
        points *= factor;
        maxPoints = fptoui((float)limit * 0.33333298563957214f);
        if (maxPoints < points)
            points = maxPoints;
    }

    total = record->points + points;
    record->points = total;
    if (total <= limit)
        return 0;
    record->points = total - limit;
    func_0244C0(mode, field);
    return 1;
}
