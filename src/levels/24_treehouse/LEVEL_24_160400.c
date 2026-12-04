/* LEVEL_24:0x160400 -- placement copy of LEVEL_03_17A350.c: looks up one record by key and precomputes the cosine and sine of a fixed angle into a global pair. */
extern int D_0035FF80;
extern float D_0035FF78[2];
extern struct GDE_Sound *func_11FB68(unsigned int value);
extern float cosf(float x);

void func_160400(void)
{
    float c;

    {
        struct GDE_Sound *resolved_sound = func_11FB68(0xa3c1cbdbu);
        D_0035FF80 = (int)resolved_sound;
    }
    c = cosf(0.10471976548433304f);
    D_0035FF78[1] = __builtin_sqrtf(1.0f - c * c);
    D_0035FF78[0] = c;
}
