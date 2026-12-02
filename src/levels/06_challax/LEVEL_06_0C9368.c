typedef void (*MovieCompletion)(void *context);

/* LEVEL_06:0x0C9368 -- placement copy of LEVEL_01_0CEA68.c: menu input handler: on cancel or confirm plays the cue and changes the global state, on select plays the cue for the highlighted entry, arms the swirl effect for entry kinds 5/0/2, starts the entry's action; otherwise passes the pad bits on, then refreshes the entry's item. */
struct Rec {
    char pad0[0xD4];
    int idx;
};

struct Ent {
    int w0;
    int w4;
    int w8;
    int wC;
};

extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern char D_00319668[];
extern struct Ent D_001F1D18[];
extern unsigned char D_001E2DD1;
extern unsigned int func_080E98(int value);
extern int func_0B4D08(char *p);
extern int func_0B0848(int index);
extern int func_0B7420(void);
extern void func_019028(int state, int arg);
extern void func_0BF058(void);
extern void func_024EF0(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3);
extern void func_0C98D0(void *context);
extern int func_0B3FA8(char *o, int arg);
extern int func_12A740(int idx, int val);

void func_0C9368(void)
{
    struct Ent *ent;
    struct Rec *rec;
    unsigned int pad;

    ent = 0;
    pad = func_080E98(0x6B10);
    rec = (struct Rec *)func_0B4D08(D_00319668);
    if (rec != 0) {
        ent = &D_001F1D18[rec->idx];
    }
    if (pad & 0x8) {
        func_0B0848(0);
        func_019028(4, 0);
    } else if (pad & 0x1000) {
        func_0B0848(0);
        if (func_0B7420() == 0) {
            func_019028(4, 0);
        }
    } else if (pad & 0x4000) {
        if (ent != 0) {
            func_0B0848(1);
            if (ent->w4 == 5) {
                if (ent->w8 == 0 || ent->w8 == 2) {
                    g_RENDEREFFECT_SWIRLY_Active = 1;
                }
            }
            if (D_001E2DD1 != 0) {
                func_0BF058();
            }
            func_024EF0(ent->w4, ent->w8, 0, func_0C98D0, 0, 0, -1, 0);
        } else {
            func_0B0848(0xC);
        }
    } else {
        func_0B3FA8(D_00319668, pad);
    }
    if (rec != 0 && ent != 0 && ent->wC != 0) {
        func_12A740(0, ent->wC);
    }
}
