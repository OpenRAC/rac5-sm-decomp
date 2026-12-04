/*
 * USA LEVEL_01.REL candidate [0x04BD18, 0x04BEA8).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 396 / 400 bytes.
 * First differing word at +0x0.
 * Recover the row aggregate and copy order from callers and confirm the
 * alternate reset helper ABI before changing the prologue.
 */
extern const float D_00217E58[];
extern void func_03BE20(void *);
extern void func_0038B8(float *, void *, void *, float);
extern void func_003970(int, float, int);

void func_04BD18(void *actor)
{
    char *state = actor;
    float *transform = (float *)state;
    const float *saved = (const float *)(state + 0xadc);
    float *motion = (float *)(state + 0x200);
    float *previous = (float *)(state + 0x210);
    float *velocity = (float *)(state + 0x1b4);
    const float *saved_motion = saved + 8;
    float planar[3];

    *(float *)(state + 0xad8) = 0.0f;
    transform[8] = saved[8];
    transform[9] = saved[9];
    transform[10] = saved[10];
    transform[11] = saved[11];
    transform[0] = saved[0];
    transform[1] = saved[1];
    transform[2] = saved[2];
    transform[3] = saved[3];
    transform[4] = saved[4];
    transform[5] = saved[5];
    transform[6] = saved[6];
    transform[7] = saved[7];
    transform[12] = saved[12];
    transform[13] = saved[13];
    transform[14] = saved[14];
    transform[15] = saved[15];

    motion[0] = saved_motion[0];
    motion[1] = saved_motion[1];
    motion[2] = saved_motion[2];
    motion[3] = saved_motion[3];
    previous[0] = saved_motion[0];
    previous[1] = saved_motion[1];
    previous[2] = saved_motion[2];
    previous[3] = saved_motion[3];

    *(float *)(state + 0x25c) = 0.0f;
    *(float *)(state + 0x2dc) = transform[13];
    *(float *)(state + 0x258) = 0.0f;
    *(float *)(state + 0x254) = 0.0f;
    *(float *)(state + 0x2e4) = 0.0f;
    *(float *)(state + 0x2e0) = transform[13];
    *(int *)(state + 0x168) = 0;

    planar[0] = motion[0];
    planar[1] = 0.0f;
    planar[2] = motion[2];
    func_03BE20(actor);
    func_0038B8(planar, (void *)100, (void *)3, 1.0f);
    func_003970(100, 1.0f, 3);

    velocity[0] = D_00217E58[0];
    velocity[1] = D_00217E58[1];
    velocity[2] = D_00217E58[2];
}
