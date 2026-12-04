/*
 * USA boot [0x01E70280, 0x01E70350).
 * Adapted from src/levels/shared/LEVEL_01_10C220.c for the USA boot.
 * The isolated SN link reproduces all 208 bytes with gnu-ee-trial -O2 -G0
 * and the pinned GNU assembler. Complete boot qualification is pending.
 */
extern int rand(void);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;
    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

void func_01E70280(float *out, float *in)
{
    out[0] = RandRange(-in[0], in[0]);
    out[1] = RandRange(-in[1], in[1]);
    out[2] = RandRange(-in[2], in[2]);
}
