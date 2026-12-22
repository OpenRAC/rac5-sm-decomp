/* RAC5 role
 * Symbol: func_0B9898
 * Name: DrawMenuItemList
 * Kind: descriptive
 * Subsystem: Menu / Item list
 * Confidence: medium
 * Behavior: Draws the item list of the menu of the current player slot when
 *   the menu is in state 2, 3, 5 or 8. It draws two highlight frames and two
 *   counters for the selected entry, then one icon per entry, enlarged when
 *   selected and grey when the item is not available, with a small status
 *   gauge below usable items. The last part writes the name of the selected
 *   entry on one line, slightly smaller when the text is wider than its box.
 * Evidence: D_001B028C selects the 0x6C-byte menu record in D_001B0540 and
 *   one of the two player records D_001E4210 and D_001E7C00, whose word at
 *   +0xF8 is passed to func_021D08 with each item id. func_09C688 fills the
 *   rectangle of a layout element, func_09B4D0 draws an icon in it and
 *   func_10F9D0 returns a text by id. What the modes 1 and 2 list is not
 *   established: they take icons and texts from D_001B03C0 to D_001B03F0.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B9898; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B9898 */
typedef struct Rect {
    int x, y, w, h;
} Rect;

typedef struct Sub {
    char pad00[0x38];
    int v38;
} Sub;

typedef struct Obj {
    char pad00[0x10];
    Sub *subs[11];
    int cur;
    int v40;
} Obj;

typedef struct Info {
    char pad00[0x10];
    int id;
    int pad14;
    int draw;
} Info;

typedef struct Data {
    int count;
    int pad04;
    int stride;
    int pad0C;
    int *items;
    int pad14;
    int base1;
    int pad1C;
    int base2;
    int icons;
} Data;

typedef struct Slot {
    unsigned int state;
    char pad04[0x10];
    int sel;
    char pad18[0x24];
    unsigned char flag;
    char pad3D[7];
    int alpha;
    char pad48[0x10];
    int mode;
    char pad5C[0xC];
    Data *data;
} Slot;

typedef struct Base {
    char pad00[0xF8];
    int sel;
} Base;

extern int D_001B028C;
extern Slot D_001B0540[];
extern int D_001B03C0[];
extern int D_001B03D0[];
extern int D_001B03E0[];
extern int D_001B03F0[];
extern Base D_001E4210;
extern Base D_001E7C00;
extern char D_001C9E90[];

extern void func_096DD0(int a, int b);
extern float func_0A9DF0(void);
extern void func_09D380(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int field, float f3);
extern Obj *func_021D08(int h, int g);
extern Info *func_021D50(int h, int g);
extern int func_0226D0(int h, int g);
extern int func_021B90(int h, int g);
extern long func_021E08(int h, int g);
extern float func_021F28(int h, int g);
extern int func_021BE8(int h, int g);
extern int func_09C688(int id, Rect *r, float f);
extern int sprintf(char *, const char *, ...);
extern int func_0965A0(Rect *r);
extern int func_096600(Rect *r);
extern int func_0966B8(Rect *r);
extern void func_098710(short x, short y, char *s);
extern void func_0989C8(short x, short y, char *s, float sx, float sy);
extern int func_197EE0(float f);
extern void func_09B4D0(int h, Rect *r, unsigned int color);
extern void func_09A430(short x, short y, short w, short h, unsigned int color);
extern void func_0A6470(int base, unsigned int c0, unsigned int c1, float f0, float f1, float f2);
extern void func_096BF0(unsigned int color);
extern void func_096C00(int mode);
extern void func_0214D0(Base *base, char *out, int id, int size);
extern unsigned int func_0977F8(char *s);
extern char *func_10F9D0(int id);

static __inline__ Slot *Cur(void)
{
    return &D_001B0540[D_001B028C];
}

static __inline__ Base *Tbl(void)
{
    if (D_001B028C != 0) {
        if (D_001B028C == 1)
            return &D_001E7C00;
    }
    return &D_001E4210;
}

static __inline__ unsigned char IsUsable(int it)
{
    Obj *o = func_021D08(it, Tbl()->sel);

    if (func_0226D0(it, -1) != 0 && o->v40 == 0)
        return 0;
    return it != 0;
}

static __inline__ void Fx(int id, int a, float sx, float sy)
{
    func_09D380(id, a, 0, 0, sx, sy, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B9898(void)
{
    Rect r;
    char small[0x20];
    char big[0x100];
    Slot *s;
    int idx;
    float scale;
    float k;
    int obj;
    int textId;
    int mul;
    unsigned char i;
    Base *tbl;
    Obj *o;
    Info *p;
    unsigned int color;

    func_096DD0(D_001B028C, 0);
    idx = D_001B028C;
    s = &D_001B0540[idx];
    if (s->data == 0)
        return;
    scale = func_0A9DF0();
    textId = 0;
    obj = 0;
    mul = (s->mode != 0) ? 2 : 1;
    switch (s->state) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }
    Fx(0x49A, 0, 1.0f, 1.0f);
    if (s->sel != -1) {
        Fx(s->data->base1 + s->sel * mul, 2, scale, scale);
        Fx(s->data->base2 + s->sel * mul, 2, scale, scale);
        if (s->mode != 3 && IsUsable(Cur()->data->items[s->sel])) {
            Base *tbl = Tbl();
            Obj *o = func_021D08(s->data->items[s->sel], tbl->sel);

            if (o != 0) {
                func_09C688(0x4D, &r, 0.0f);
                sprintf(small, D_001C9E90, o->v40);
                func_098710(func_0965A0(&r), r.h, small);
                func_09C688(0x4E, &r, 0.0f);
                sprintf(small, D_001C9E90, o->subs[o->cur]->v38);
                func_098710(func_0965A0(&r), r.h, small);
            }
        }
    }
    for (i = 0; i < s->data->count; i++) {
        if (i != s->sel) {
            Fx(s->data->base1 + i * mul, 0, 1.0f, 1.0f);
            Fx(s->data->base2 + i * mul, 0, 1.0f, 1.0f);
        }
        func_09C688(i * s->data->stride + 0x51, &r, 0.0f);
        k = 1.0f;
        if (i == s->sel) {
            int d, dy;

            d = func_197EE0((float)func_096600(&r) * scale - (float)func_096600(&r));
            r.x -= d;
            r.w += d;
            dy = func_197EE0((float)func_0966B8(&r) * scale - (float)func_0966B8(&r));
            r.y -= dy;
            r.h += dy;
            k = scale;
        }
        tbl = Tbl();
        o = func_021D08(s->data->items[i], tbl->sel);
        p = func_021D50(s->data->items[i], -1);
        if (s->mode == 0) {
            if (s->data->items[i] != 0) {
                if (func_0226D0(s->data->items[i], tbl->sel) == 0 || o->v40 != 0)
                    color = 0xFFFFFFFF;
                else
                    color = 0xFF808080;
                func_09B4D0(p->draw, &r, color);
                if (i == s->sel) {
                    textId = p->id;
                    obj = s->data->items[i];
                }
            } else {
                func_09A430(r.x, r.y, r.w, r.h, 0x80404040);
            }
            if (IsUsable(Cur()->data->items[i]) && func_021B90(s->data->items[i], -1) != 0) {
                if (func_021E08(s->data->items[i], -1) != 0)
                    func_0A6470(s->data->icons + i * 3, 0xFF09A5D0, 0xFF1C35FF, func_021F28(s->data->items[i], -1), k,
                                k);
                else
                    func_0A6470(s->data->icons + i * 3, 0xFF60FFFF, 0xFF60FFFF, 1.0f, k, k);
                Fx(i + 0x31B, 0, k, k);
            }
        } else if (s->mode == 1) {
            if (i == s->sel)
                textId = D_001B03D0[i];
            func_09B4D0(D_001B03C0[i], &r, 0xFFFFFFFF);
        } else if (s->mode == 2) {
            if (i == s->sel)
                textId = D_001B03F0[i];
            func_09B4D0(D_001B03E0[i], &r, 0xFFFFFFFF);
        }
    }
    if (textId != 0 && s->flag == 0) {
        unsigned int len;
        int w;

        func_096BF0((s->alpha << 24) | 0xFFFFFF);
        func_09C688(0x4F, &r, 0.0f);
        if (func_021B90(obj, -1) != 0) {
            if (func_021BE8(obj, -1) != 0) {
                func_096BF0(0xFFFFFF89);
                func_096C00(0);
            }
            func_0214D0(Tbl(), big, obj, 0x100);
            len = func_0977F8(big);
            w = func_096600(&r);
            if (len >= (unsigned int)(w - 2))
                func_0989C8(func_0965A0(&r), r.h, big, 0.8f, 0.8f);
            else
                func_098710(func_0965A0(&r), r.h, big);
            if (func_021BE8(obj, -1) != 0) {
                func_096BF0(0xFFFFFFFF);
                func_096C00(1);
            }
        } else {
            func_098710(func_0965A0(&r), r.h, func_10F9D0(textId));
        }
    }
}
