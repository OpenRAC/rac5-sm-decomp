/* LEVEL_01:0x18D3A8 -- once the frame counter reaches its start time, starts the queued ATRAC voice stream at the louder of the two volume settings and clears the queued name; releases the stream when it has stopped. */
typedef struct ATRACInst ATRACInst;

typedef struct {
    char pad00[0x18];
    int vol_a;
    int vol_b;
} Settings;

extern unsigned int D_001F3FB8;
extern unsigned int D_00208704;
extern char D_00208600[];
extern ATRACInst *D_002085F8;
extern Settings *D_001F3FAC;

extern void SND_SetVOVolume__Ff(float v);
extern ATRACInst *SND_PlayATRAC__FPCcPifb(const char *name, int *out, float vol, int loop);
extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInst *a);
extern void func_18D340(int a);

static __inline__ float *maxRef(float *a, float *b)
{
    return (*a < *b) ? b : a;
}

void func_18D3A8(void)
{
    float a;
    float b;
    float *p;
    float *q;

    if (!(D_001F3FB8 < D_00208704)) {
        if (D_00208600[0] != 0 && D_002085F8 == 0) {
            p = &a;
            q = &b;
            a = (float)D_001F3FAC->vol_b / 255.0f;
            b = (float)D_001F3FAC->vol_a / 255.0f;
            SND_SetVOVolume__Ff(*maxRef(p, q));
            D_002085F8 = SND_PlayATRAC__FPCcPifb(D_00208600, 0, 1.0f, 1);
            D_00208600[0] = 0;
        }
    }
    if (D_002085F8 != 0) {
        if (SND_IsATRACPlaying__FP13ATRACInstance(D_002085F8) == 0)
            func_18D340(0);
    }
}
