/* LEVEL_05:0x154610 -- placement copy of LEVEL_02_174860.c: advances an object's timer and, once the current table entry's time is reached, runs that entry's action and steps to the next entry. */

union Flags174860 {
    unsigned int w;
    unsigned char b;
};
struct Rec174860 {
    float t_00;
    float f_04;
    union Flags174860 fl_08;
};
struct Sub174860 {
    char pad_00[0x11];
    unsigned char b_11;
};
struct Obj174860 {
    char pad_00[0x54];
    struct Sub174860 *s_54;
    char pad_58[0x18];
    float f_70;
};
struct WAD_FILE_SOUND_BLOCK {
    unsigned int signature;
    char reserved_04[0xC];
    unsigned int flags;
    float value_14;
    float value_18;
    float value_1c;
    float value_20;
    int cleared_24;
};

extern struct Rec174860 D_0020D728[];
extern char D_00380B68[];
extern struct WAD_FILE_SOUND_BLOCK *D_001F6514;

int func_1544F8(struct Obj174860 *o, float f, int a, int b, int c, int d, int e);
void func_1BCE28(char *p, struct Obj174860 *o, unsigned int v);
void func_1BCE58(char *p, struct Obj174860 *o);
void func_07E070(struct Obj174860 *o, struct WAD_FILE_SOUND_BLOCK *cam, int a2, int a3, int t0, int t1, int t2, int t3,
                 float f12, float f13, float f14, float f15);

void func_154610(struct Obj174860 *o, float dt)
{
    struct Sub174860 *s;
    struct WAD_FILE_SOUND_BLOCK *cam;
    struct Rec174860 *rec;

    s = o->s_54;
    o->f_70 = o->f_70 + dt;
    rec = &D_0020D728[s->b_11];
    if (rec->t_00 <= o->f_70) {
        if (((rec->fl_08.w >> 2) & 0x3F) != 0) {
            func_1544F8(o, 0.0f, 0, 0, 0, 0, 0);
            return;
        }
        if ((rec->fl_08.w >> 1) & 1) {
            func_1BCE28(D_00380B68, o, 0xFFFFFFFF);
        } else {
            func_1BCE58(D_00380B68, o);
        }
        if (D_0020D728[s->b_11].fl_08.b & 1) {
            cam = D_001F6514;
            if (cam != 0) {
                func_07E070(o, cam, 0, 0, 0, 0, 0, 1, 1.0f, cam->value_18, cam->value_1c, D_0020D728[s->b_11].f_04);
            }
        }
        s->b_11 = s->b_11 + 1;
    }
}
