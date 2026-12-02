typedef void (*MovieCompletion)(void *context);

/* LEVEL_23:0x0C58A0 -- placement copy of LEVEL_01_0CEA68.c: menu input handler: on cancel or confirm plays the cue and changes the global state, on select plays the cue for the highlighted entry, arms the swirl effect for entry kinds 5/0/2, starts the entry's action; otherwise passes the pad bits on, then refreshes the entry's item. */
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
extern char D_002FDD28[];
extern struct Ent D_001D6218[];
extern unsigned char D_001C72D1;
extern unsigned int func_07DEE0(int value);
extern int func_0B11A0(char *p);
extern int func_0ACDE8(int index);
extern int func_0B38C0(void);
extern void func_019338(int state, int arg);
extern void func_0BB4F8(void);
extern void func_0248C8(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3);
extern void func_0C5E08(void *context);
extern int func_0B0440(char *o, int arg);
extern int func_1257E8(int idx, int val);

void func_0C58A0(void)
{
    struct Ent *ent;
    struct Rec *rec;
    unsigned int pad;

    ent = 0;
    pad = func_07DEE0(0x6B10);
    rec = (struct Rec *)func_0B11A0(D_002FDD28);
    if (rec != 0) {
        ent = &D_001D6218[rec->idx];
    }
    if (pad & 0x8) {
        func_0ACDE8(0);
        func_019338(4, 0);
    } else if (pad & 0x1000) {
        func_0ACDE8(0);
        if (func_0B38C0() == 0) {
            func_019338(4, 0);
        }
    } else if (pad & 0x4000) {
        if (ent != 0) {
            func_0ACDE8(1);
            if (ent->w4 == 5) {
                if (ent->w8 == 0 || ent->w8 == 2) {
                    g_RENDEREFFECT_SWIRLY_Active = 1;
                }
            }
            if (D_001C72D1 != 0) {
                func_0BB4F8();
            }
            func_0248C8(ent->w4, ent->w8, 0, func_0C5E08, 0, 0, -1, 0);
        } else {
            func_0ACDE8(0xC);
        }
    } else {
        func_0B0440(D_002FDD28, pad);
    }
    if (rec != 0 && ent != 0 && ent->wC != 0) {
        func_1257E8(0, ent->wC);
    }
}
