/* FRONTEND.REL:0x013C10, pinned / gnu-ee-trial.
 * Linked size is 680 bytes. Retail size is 684 bytes. The first differing word is at +0xC.
 * Recover source-level mode selection and the bounds contract used by the adjacent producer.
 */
struct Bounds {
    int left, top, right, bottom;
};

struct MenuRow {
    unsigned int icon;
    int reference;
    int field08;
    int left_anchor;
    int center_anchor;
    int right_anchor;
};

extern int D_000301AC;
extern int D_0003018C;
extern unsigned int D_00030190;
extern int D_00030198;
extern int D_000301B8;
extern int D_00030184;
extern int D_00030188;
extern const unsigned char *D_000301A0;
extern const unsigned char *D_000301A4;
extern struct MenuRow D_000301C0[];
extern char D_0012D230[];
extern char D_0012D268[];

extern void func_00ADF0(void *record);
extern void func_00BAD0(int mode, float *offset);
extern void func_0101D8(unsigned int icon, int x, int y, int reference, int color,
                        float scale);
extern void func_00B8F0(void *color);
extern void func_00DD40(char *record);
extern void func_010018(int anchor, float angle, struct Bounds *bounds);
extern int func_00B5E0(struct Bounds *bounds);
extern void func_00D298(short x, short y, const unsigned char *text,
                        float scale_x, float scale_y);
extern void func_00D948(short x, short y, const unsigned char *text,
                        float scale_x, float scale_y);
extern void func_00C7A8(short x, short y, const unsigned char *text,
                        float scale_x, float scale_y);

void func_013C10(void)
{
    struct Bounds bounds;
    short x, y;

    if (D_000301AC)
        return;
    func_00ADF0(D_0012D230);
    func_00BAD0(2, 0);
    if (!D_0003018C)
        return;

    func_0101D8(D_000301C0[D_000301B8].icon, 0xEF, 0x87,
                D_000301C0[D_000301B8].reference, -1, 0.0f);
    func_00B8F0((void *)0xFFFFFFFF);
    func_00DD40(D_0012D268);
    if (D_00030198)
        return;

    switch (D_00030190) {
    case 2:
        func_010018(D_000301C0[D_000301B8].center_anchor, 0.0f, &bounds);
        x = func_00B5E0(&bounds);
        y = bounds.bottom + (unsigned short)D_00030188;
        func_00D298(x, y, D_000301A4, 0.9f, 0.9f);
        break;
    case 1:
        func_010018(D_000301C0[D_000301B8].center_anchor, 0.0f, &bounds);
        x = func_00B5E0(&bounds);
        y = bounds.bottom + (unsigned short)D_00030188;
        func_00D298(x, y, D_000301A0, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_010018(D_000301C0[D_000301B8].left_anchor, 0.0f, &bounds);
        x = bounds.left + (unsigned short)D_00030184;
        y = bounds.bottom + (unsigned short)D_00030188;
        func_00C7A8(x, y, D_000301A0, 0.9f, 0.9f);
        func_010018(D_000301C0[D_000301B8].right_anchor, 0.0f, &bounds);
        x = bounds.right + (unsigned short)D_00030184;
        y = bounds.bottom + (unsigned short)D_00030188;
        func_00D948(x, y, D_000301A4, 0.9f, 0.9f);
        break;
    }
}
