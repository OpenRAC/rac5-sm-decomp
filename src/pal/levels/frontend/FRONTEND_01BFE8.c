/* RAC5 role
 * Symbol: func_01BFE8
 * Name: DrawVolumeScreen
 * Kind: inferred
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Draws the sound screen: its title, two bars filled by a value of 0 to 255
 *   and the labels of the buttons.
 * Evidence: Both widths are a bar width times value1C or value18 divided by 255. That
 *   the values are the two volumes is an inference.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01D140
 */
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
    draw_sprite(0x3A3, 1.0f, 1.0f, 0.0f, 0.0f);
    func_00B8F0((void *)0xFFFFFFFF);
    func_010018(0x186, &rect, 0.0f);
    center = func_00B5E0(&rect);
    bottom = rect.edge.y1;
    text = func_01F778(0x160D);
    func_00CFE0(center, bottom, (unsigned char *)text);

    draw_sprite(0x527, 1.0f, 1.0f, 0.0f, 0.0f);
    func_010018(0x17F, &rect, 0.0f);
    func_00B690(&rect, 1, 1);
    width = (short)(int)(func_00B640(rect.values) * (((struct MenuProgress *)D_00027E9C)->value1C / 255.0f));
    rect.edge.x1 = rect.edge.x0 + width + 1;
    rect.edge.x0 = rect.edge.x0 + 1;
    func_00E538(1.0f, 1.0f, 0.0f, rect.edge.x0, rect.edge.y0, rect.edge.x1, rect.edge.y1,
                0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);

    func_010018(0x18B, &rect, 0.0f);
    center = rect.edge.x1;
    bottom = rect.edge.y1;
    text = func_01F778(0x15FB);
    func_00D6F0(center, bottom, (unsigned char *)text);

    func_010018(0x18E, &rect, 0.0f);
    center = rect.edge.x0;
    bottom = rect.edge.y1;
    text = func_01F778(0x164C);
    func_00C510(center, bottom, (unsigned char *)text);

    func_010018(0x185, &rect, 0.0f);
    func_00B690(&rect, 1, 1);
    width = (short)(int)(func_00B640(rect.values) * (((struct MenuProgress *)D_00027E9C)->value18 / 255.0f));
    rect.edge.x1 = rect.edge.x0 + width + 1;
    rect.edge.x0 = rect.edge.x0 + 1;
    func_00E538(1.0f, 1.0f, 0.0f, rect.edge.x0, rect.edge.y0, rect.edge.x1, rect.edge.y1,
                0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0);
}
