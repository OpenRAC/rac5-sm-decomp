typedef void (*MovieCompletion)(void *context);

/* LEVEL_02:0x0D53F8 -- placement copy of LEVEL_01_0CEA68.c: menu input handler: on cancel or confirm plays the cue and changes the global state, on select plays the cue for the highlighted entry, arms the swirl effect for entry kinds 5/0/2, starts the entry's action; otherwise passes the pad bits on, then refreshes the entry's item. */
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
extern char D_00343DE8[];
extern struct Ent D_00217DD8[];
extern unsigned char D_00208B51;
extern unsigned int func_08E950(int value);
extern int func_0C0D18(char *p);
extern int func_0BC930(int index);
extern int func_0C3430(void);
extern void func_01B188(int state, int arg);
extern void func_0CB068(void);
extern void func_027148(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary, void *context, int t2, int t3);
extern void func_0D5960(void *context);
extern int func_0BFFB8(char *o, int arg);
extern int func_13A420(int idx, int val);

void func_0D53F8(void)
{
    struct Ent *ent;
    struct Rec *rec;
    unsigned int pad;

    ent = 0;
    pad = func_08E950(0x6B10);
    rec = (struct Rec *)func_0C0D18(D_00343DE8);
    if (rec != 0) {
        ent = &D_00217DD8[rec->idx];
    }
    if (pad & 0x8) {
        func_0BC930(0);
        func_01B188(4, 0);
    } else if (pad & 0x1000) {
        func_0BC930(0);
        if (func_0C3430() == 0) {
            func_01B188(4, 0);
        }
    } else if (pad & 0x4000) {
        if (ent != 0) {
            func_0BC930(1);
            if (ent->w4 == 5) {
                if (ent->w8 == 0 || ent->w8 == 2) {
                    g_RENDEREFFECT_SWIRLY_Active = 1;
                }
            }
            if (D_00208B51 != 0) {
                func_0CB068();
            }
            func_027148(ent->w4, ent->w8, 0, func_0D5960, 0, 0, -1, 0);
        } else {
            func_0BC930(0xC);
        }
    } else {
        func_0BFFB8(D_00343DE8, pad);
    }
    if (rec != 0 && ent != 0 && ent->wC != 0) {
        func_13A420(0, ent->wC);
    }
}
