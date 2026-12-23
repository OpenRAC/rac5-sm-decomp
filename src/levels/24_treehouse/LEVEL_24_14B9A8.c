/* RAC5 role
 * Symbol: func_14B9A8
 * Name: PayOutBolts
 * Kind: inferred
 * Subsystem: Economy / Bolts
 * Confidence: medium
 * Behavior: Computes how many bolts an object pays out and passes the amount
 *   to func_14B350. Two crate models use the global payout, a base plus a
 *   random part, times func_025DD8; other objects use func_14BB08. The amount
 *   is halved once or twice by the object's packed counter in the save data.
 * Evidence: The counter is a four bit value taken from D_001C4C2C with the
 *   level index D_001EB570 and the object's index in D_001D7A10, and it is
 *   limited to 2. Nothing happens when D_001D83AC is not set. That the amounts
 *   are bolts is inferred from the crate models.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x14B9A8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x14B9A8 */
typedef struct {
    float *factor;
    int base;
    int range;
} Payout;

typedef struct {
    char pad_00[0x58];
    Payout *payout;
} Controller;

typedef struct {
    char pad_00[0x24];
    int id;
    char pad_28[0x17];
    unsigned char category;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    char pad_44[0x18];
    void *placement;
    char pad_60[0x20];
} Moby;

typedef struct {
    char pad_00[0x44];
    Moby *mobies;
} World;

typedef struct {
    char pad_00000[0x10520];
    unsigned char packed[1][0x200];
} Save;

extern Controller *D_001D83AC;
extern World *D_001D7A10;
extern Save *D_001C4C2C;
extern int D_001EB570;

extern int rand(void);
extern int func_025DD8(void);
extern int func_14BB08(Moby *moby);
extern void func_14B350(Moby *moby, unsigned int amount);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int Limit(unsigned int value, unsigned int most)
{
    return *Min(&value, &most);
}

static __inline__ int GetRandom(int range)
{
    return range ? rand() % range : 0;
}

void func_14B9A8(Moby *moby)
{
    Payout *payout;
    unsigned int count;
    unsigned int index;
    unsigned int amount;
    int crate;

    if (D_001D83AC == 0)
        return;
    payout = D_001D83AC->payout;
    crate = 0;
    if (moby->model->id == 0x114CD815 || moby->model->id == 0x4109ABC7)
        crate = 1;
    count = 0;
    if (moby->model->category == 1 && moby->placement != 0) {
        index = moby - D_001D7A10->mobies;
        if (index < 0x400) {
            count = D_001C4C2C->packed[D_001EB570][index >> 1];
            if (index & 1)
                count >>= 4;
            else
                count &= 0xF;
        }
    }
    if (crate)
        amount = (payout->base + GetRandom(payout->range)) * func_025DD8();
    else
        amount = func_14BB08(moby);
    func_14B350(moby, amount >> Limit(count, 2));
}
