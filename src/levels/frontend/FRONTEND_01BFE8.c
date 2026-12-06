/* FRONTEND:0x01BFE8, 812 bytes. Draws the two progress meters and their labels; the two sprite draws go through a small inline wrapper (needed for the float argument copies). */
union Rect {
    struct {
        int x0, y0, x1, y1;
    } edge;
    int values[4];
};

struct MenuProgress {
    char pad00[0x18];
    int value18;
    int value1C;
};

extern char *D_00027E9C;
extern char D_00032528[];

extern void func_01B158(void);
extern void func_012A18(void *record);
extern void func_010CA0(int id, unsigned char layer, int a2, int a3,
                        float scale_x, float scale_y, float angle, unsigned int color, float extra);
extern void func_00B8F0(void *color);
extern void func_010018(int id, union Rect *rect, float angle);
extern int func_00B5E0(union Rect *rect);
extern char *func_01F778(int id);
extern void func_00CFE0(short x, short y, unsigned char *text);
extern void func_00B690(union Rect *rect, short dx, short dy);
extern int func_00B640(int *rect);
extern void func_00E538(float scale_x, float scale_y, float angle,
                        short left, short top, short right, short bottom,
                        unsigned int color0, unsigned int color1,
                        unsigned int color2, unsigned int color3);
extern void func_00D6F0(short x, short y, unsigned char *text);
extern void func_00C510(short x, short y, unsigned char *text);

static inline void draw_sprite(int id, float scale_x, float scale_y, float angle, float extra)
{
    func_010CA0(id, 0, 0, 0, scale_x, scale_y, angle, 0xFFFFFFFF, extra);
}

void func_01BFE8(void)
{
    union Rect rect;
    short center, bottom, width;
    char *text;

    func_01B158();
    func_012A18(D_00032528);
    draw_sprite(0x3B6, 1.0f, 1.0f, 0.0f, 0.0f);
    func_00B8F0((void *)0xFFFFFFFF);
    func_010018(0x19A, &rect, 0.0f);
    center = func_00B5E0(&rect);
    bottom = rect.edge.y1;
    text = func_01F778(0x1DC);
    func_00CFE0(center, bottom, (unsigned char *)text);

    draw_sprite(0x52B, 1.0f, 1.0f, 0.0f, 0.0f);
    func_010018(0x191, &rect, 0.0f);
    func_00B690(&rect, 1, 1);
    width = (short)(int)(func_00B640(rect.values) * (((struct MenuProgress *)D_00027E9C)->value1C / 255.0f));
    rect.edge.x1 = rect.edge.x0 + width + 1;
    rect.edge.x0 = rect.edge.x0 + 1;
    func_00E538(1.0f, 1.0f, 0.0f, rect.edge.x0, rect.edge.y0, rect.edge.x1, rect.edge.y1,
                0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);

    func_010018(0x19F, &rect, 0.0f);
    center = rect.edge.x1;
    bottom = rect.edge.y1;
    text = func_01F778(0x1CA);
    func_00D6F0(center, bottom, (unsigned char *)text);

    func_010018(0x1A2, &rect, 0.0f);
    center = rect.edge.x0;
    bottom = rect.edge.y1;
    text = func_01F778(0x21B);
    func_00C510(center, bottom, (unsigned char *)text);

    func_010018(0x197, &rect, 0.0f);
    func_00B690(&rect, 1, 1);
    width = (short)(int)(func_00B640(rect.values) * (((struct MenuProgress *)D_00027E9C)->value18 / 255.0f));
    rect.edge.x1 = rect.edge.x0 + width + 1;
    rect.edge.x0 = rect.edge.x0 + 1;
    func_00E538(1.0f, 1.0f, 0.0f, rect.edge.x0, rect.edge.y0, rect.edge.x1, rect.edge.y1,
                0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);
}
