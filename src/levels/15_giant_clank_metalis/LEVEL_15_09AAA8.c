/* RAC5 role
 * Symbol: func_09AAA8
 * Name: RenderPauseMenu
 * Kind: descriptive
 * Subsystem: HUD / Pause menu
 * Confidence: high
 * Behavior: Draws the visible items of a pause menu. For every item in the
 *   visible range it draws the cursor widget of the selection and up to four
 *   nodes with a widget, a text and an icon, in the colors for normal,
 *   selected and inactive items; a scrolling menu places them line by line
 *   inside the scissor area. When the menu does not fit, it draws the scroll
 *   bar with its slider and one arrow for each direction that can still
 *   scroll.
 * Evidence: func_09A368 gives the range of items to draw, func_08B310,
 *   func_08A848 and func_08B9C0 print the centered, left and right aligned
 *   text, func_08FCC8 draws the widgets and func_0916F0 the arrows. The same
 *   function in OpenRAC/rac-sac-decomp is named PAUSEMENU_Render.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09AAA8, LEVEL_21.REL + 0x09AAA8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09AAA8 */
typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x0 */
    int top;                        /* 0x4 */
    int right;                      /* 0x8 */
    int bottom;                     /* 0xC */
} HUD_BoundingBox16;

typedef struct PauseMenuNode {
    int text;                       /* 0x00: string id, or a char pointer */
    unsigned int widget;            /* 0x04 */
    unsigned int boxWidget;         /* 0x08 */
    unsigned char isString;         /* 0x0C */
    char pad_0D[3];
    unsigned int icon;              /* 0x10 */
    unsigned int iconBoxWidget;     /* 0x14 */
    unsigned int color;             /* 0x18 */
    unsigned int selectedColor;     /* 0x1C */
    unsigned int inactiveColor;     /* 0x20 */
    unsigned char useNodeColor;     /* 0x24 */
    char pad_25[3];
    int justify;                    /* 0x28 */
    unsigned int iconColor;         /* 0x2C */
} PauseMenuNode;

typedef struct PauseMenuItem {
    PauseMenuNode nodes[4];         /* 0x00 */
    float scaleX;                   /* 0xC0 */
    float scaleY;                   /* 0xC4 */
    unsigned int widget;            /* 0xC8 */
    unsigned char active;           /* 0xCC */
    unsigned char visible;          /* 0xCD */
    char pad_CE[0x12];
    unsigned char useHackColor;     /* 0xE0 */
} PauseMenuItem;

typedef struct tPAUSEMENU {
    PauseMenuItem **items;          /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    int selection;                  /* 0x08 */
    float textScale;                /* 0x0C */
    float selectedTextScale;        /* 0x10 */
    unsigned int flags;             /* 0x14 */
    unsigned int widgetColor;       /* 0x18 */
    unsigned int cursorColor;       /* 0x1C */
    unsigned int selectedColor;     /* 0x20 */
    char pad_24[0x24];
    int itemHeight;                 /* 0x48 */
    char pad_4C[4];
    int limitTop;                   /* 0x50 */
    int limitBottom;                /* 0x54 */
    int limitLeft;                  /* 0x58 */
    int limitRight;                 /* 0x5C */
    char pad_60[0x14];
    unsigned int itemsPerPage;      /* 0x74 */
    unsigned int separatorColor;    /* 0x78 */
    unsigned int selectedSeparatorColor; /* 0x7C */
    char pad_80[8];
    int innerTop;                   /* 0x88 */
    int innerBottom;                /* 0x8C */
    unsigned int innerLeft;         /* 0x90 */
    int innerRight;                 /* 0x94 */
    int scrollBarMode;              /* 0x98 */
    unsigned char scrollBarOverlaps; /* 0x9C */
    char pad_9D[3];
    int scrollBarBorder;            /* 0xA0 */
    unsigned char hideCursor;       /* 0xA4 */
} tPAUSEMENU;

extern unsigned char D_00151678;
extern unsigned int D_00151674;

extern int func_089588(void);
extern void func_089578(int use);
extern void func_0899C8(unsigned short x, unsigned short y, unsigned short w, unsigned short h, int on);
extern void func_089970(void);
extern void func_09A368(tPAUSEMENU *self, unsigned int *start, unsigned int *end);
extern void func_08CD78(short x0, short y0, short x1, short y1, unsigned int color);
extern void func_08CE08(short x, short y, short r, short b, float sx, float sy,
                unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);
extern void func_0916F0(short x0, short y0, short x1, short y1, short x2, short y2,
                unsigned int color, float sx, float sy, float angle);
extern int func_08EF20(unsigned int widget, int visible);
extern void func_08FCC8(unsigned int widget, unsigned char mode, int x, int y, float scaleX,
                float scaleY, float angle, unsigned int color, float time);
extern void func_089558(unsigned int color);
extern int func_08EFD0(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void func_089568(unsigned int color);
extern void func_08A848(short x, short y, const char *text, int width, float scaleX, float scaleY);
extern void func_08B310(short x, short y, const char *text, float scaleX, float scaleY);
extern void func_08B9C0(short x, short y, const char *text, float scaleX, float scaleY);
extern void func_08DE18(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern int func_088F48(HUD_BoundingBox16 *box);
extern int func_088F78(HUD_BoundingBox16 *box);
extern int func_088FA8(HUD_BoundingBox16 *box);
extern char *func_0F1378(int id);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern unsigned int func_13FF70(float x);

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY,
                unsigned int color)
{
    func_08FCC8(widget, mode, x, y, scaleX, scaleY, 0.0f, color, 0.0f);
}

void func_09AAA8(tPAUSEMENU *self)
{
    HUD_BoundingBox16 box;
    char buffer[0x200];
    HUD_BoundingBox16 iconBox;
    unsigned int start;
    unsigned int end;
    int useEncodedColor;
    short y = 0;
    int showScrollBar;
    int scrollBarWidth;

    useEncodedColor = func_089588();
    func_089578(0);
    if (self->flags & 2) {
        y = self->limitTop;
        y += self->itemHeight;
        if (D_00151678)
            func_0899C8(self->limitLeft, self->limitTop, self->limitRight, self->limitBottom, 1);
    }

    start = 0;
    end = 0;
    showScrollBar = 0;
    func_09A368(self, &start, &end);
    if (self->scrollBarMode == 1 || ((start != 0 || end != self->numItems) && self->scrollBarMode != 0))
        showScrollBar = 1;
    scrollBarWidth = 0;
    if (showScrollBar)
        scrollBarWidth = self->scrollBarOverlaps ? 0 : 0x13;

    if (self->flags & 4)
        func_08CD78(self->limitLeft, self->limitTop, self->limitRight - scrollBarWidth,
                        self->limitBottom, 0x40400000);

    if (self->items != 0) {
        unsigned int i;
        unsigned int j;

        for (i = start; i < 0x400 && self->items[i] != 0 && i < end; i++) {
            unsigned char showInactive = !(unsigned char)(self->flags & 1);

            for (j = 0; j < 4; j++) {
                float scaleX;
                float scaleY;

                if (self->items[i]->visible) {
                    scaleX = j == 0 ? self->items[0]->scaleX : 1.0f;
                    scaleY = j == 0 ? self->items[0]->scaleY : 1.0f;

                    if (!(self->flags & 2)) {
                        if (i == self->selection && self->items[i]->active) {
                            if (self->items[i]->nodes[j].widget != 0) {
                                func_089558(self->widgetColor);
                                DrawWidget(self->items[i]->nodes[j].widget, 4, 0, 0, scaleX, scaleY, 0xFFFFFFFF);
                            }
                        } else if (showInactive && self->items[i]->nodes[j].widget != 0) {
                            unsigned int color = 0xFFFFFFFF;
                            unsigned char mode = 0;

                            if ((self->flags & 0x20) && self->items[i]->useHackColor) {
                                func_089558(D_00151674);
                                color = D_00151674;
                                mode = 4;
                            }
                            DrawWidget(self->items[i]->nodes[j].widget, mode, 0, 0, scaleX, scaleY, color);
                        }
                    }

                    if (j == 0 && i == self->selection && self->items[i]->active && self->items[i]->widget != 0xFFFFFFFF
                        && self->items[i]->widget != 0 && !self->hideCursor) {
                        func_08EF20(self->items[i]->widget, 1);
                        func_089558(self->cursorColor);
                        DrawWidget(self->items[i]->widget, 4, 0, 0, scaleX, scaleY, self->cursorColor);
                        func_08EF20(self->items[i]->widget, 0);
                    }
                    if (!(self->flags & 2)) {
                        if (self->items[i]->nodes[j].text != 0 && (self->items[i]->active || showInactive)) {
                            unsigned int normalColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].color : 0xFFFFFFFF;
                            unsigned int selectedColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].selectedColor : self->selectedColor;
                            unsigned int inactiveColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].inactiveColor : 0xFF808080;
                            unsigned int color = self->items[i]->active ? normalColor : inactiveColor;
                            float scale;
                            char *text;

                            if (i == self->selection) {
                                if (self->items[i]->active)
                                    color = selectedColor;
                                scale = self->selectedTextScale;
                            } else {
                                scale = self->textScale;
                            }
                            if (color == 0)
                                color = normalColor;

                            if (self->items[i]->nodes[j].boxWidget == 0xFFFFFFFF) {
                                box.left = 0xEE;
                                box.right = 0xF2;
                                box.top = i * 16 + 0x20;
                                box.bottom = i * 16 + 0x2F;
                            } else {
                                func_08EFD0(self->items[i]->nodes[j].boxWidget, &box, 0.0f);
                            }
                            func_089568(color);
                            text = self->items[i]->nodes[j].isString ? (char *)self->items[i]->nodes[j].text
                                                                     : func_0F1378(self->items[i]->nodes[j].text);
                            func_08B310(func_088F48(&box), box.bottom, text, scale, scale);

                            if (self->items[i]->nodes[j].icon != 0) {
                                unsigned int iconColor;

                                if (self->items[i]->nodes[j].iconBoxWidget == 0xFFFFFFFF) {
                                    box.left = 0x8E;
                                    box.right = 0xB2;
                                    box.top = i * 16 + 0x20;
                                    box.bottom = i * 16 + 0x2F;
                                } else {
                                    func_08EFD0(self->items[i]->nodes[j].iconBoxWidget, &box, 0.0f);
                                }
                                iconColor = self->items[i]->nodes[j].iconColor;
                                func_08DE18(self->items[i]->nodes[j].icon, &box, iconColor);
                            }
                        }
                    } else {
                        if (self->items[i]->nodes[j].text != 0 && (self->items[i]->active || showInactive)) {
                            unsigned int normalColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].color : 0xFFFFFFFF;
                            unsigned int selectedColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].selectedColor : 0xFFFFFFFF;
                            unsigned int inactiveColor = self->items[i]->nodes[j].useNodeColor ? self->items[i]->nodes[j].inactiveColor : 0xFF808080;
                            unsigned int color = self->items[i]->active ? normalColor : inactiveColor;
                            float scale;

                            if (i == self->selection) {
                                if (self->items[i]->active)
                                    color = selectedColor;
                                scale = self->selectedTextScale;
                            } else {
                                scale = self->textScale;
                            }

                            if (self->items[i]->nodes[j].boxWidget == 0xFFFFFFFF) {
                                box.left = 0xEE;
                                box.right = 0xF2;
                                box.top = 0x20;
                                box.bottom = 0x2F;
                            } else {
                                func_08EFD0(self->items[i]->nodes[j].boxWidget, &box, 0.0f);
                            }
                            box.bottom = box.bottom - box.top + y;
                            box.top = y;
                            if (box.right > self->innerLeft)
                                box.right -= scrollBarWidth;

                            if (i == self->selection && self->items[i]->active) {
                                if (self->items[i]->nodes[j].widget != 0) {
                                    func_089558(self->widgetColor);
                                    DrawWidget(self->items[i]->nodes[j].widget, 5,
                                                    func_088F48(&box), func_088F78(&box),
                                                    scaleX, scaleY, 0xFFFFFFFF);
                                }
                            } else if (showInactive && self->items[i]->nodes[j].widget != 0) {
                                DrawWidget(self->items[i]->nodes[j].widget, 1,
                                                func_088F48(&box), func_088F78(&box),
                                                1.0f, 1.0f, 0xFFFFFFFF);
                            }

                            if (self->flags & 8) {
                                unsigned int separatorColor = self->separatorColor;

                                if ((self->flags & 0x10) && i == self->selection)
                                    separatorColor = self->selectedSeparatorColor;
                                func_08CD78(box.left, box.top, box.right, box.bottom, separatorColor);
                            }

                            func_089568(color);
                            if (self->items[i]->nodes[j].isString)
                                strncpy(buffer, (char *)self->items[i]->nodes[j].text, 0x1FF);
                            else
                                strncpy(buffer, func_0F1378(self->items[i]->nodes[j].text), 0x1FF);

                            if (self->items[i]->nodes[j].justify == 0)
                                func_08A848(box.left, box.bottom - 2, buffer,
                                                func_088FA8(&box), scale, scale);
                            else if (self->items[i]->nodes[j].justify == 1)
                                func_08B310((box.left + func_088FA8(&box)) >> 1,
                                                box.bottom - 2, buffer, scale, scale);
                            else if (self->items[i]->nodes[j].justify == 2)
                                func_08B9C0(box.left + func_088FA8(&box) - 2,
                                                box.bottom - 2, buffer, scale, scale);

                            if (self->items[i]->nodes[j].icon != 0) {
                                unsigned int iconColor;

                                if (self->items[i]->nodes[j].iconBoxWidget == 0xFFFFFFFF) {
                                    iconBox.left = 0xEE;
                                    iconBox.right = 0xF2;
                                    iconBox.top = 0x20;
                                    iconBox.bottom = 0x2F;
                                } else {
                                    func_08EFD0(self->items[i]->nodes[j].iconBoxWidget, &iconBox, 0.0f);
                                }
                                iconBox.bottom = iconBox.bottom - iconBox.top + y;
                                iconBox.top = y;
                                iconColor = self->items[i]->nodes[j].iconColor;
                                func_08DE18(self->items[i]->nodes[j].icon, &iconBox, iconColor);
                            }
                        }
                    }
                }
            }
            y += self->itemHeight + 0x10;
        }

        if (showScrollBar) {
            float step;
            int middle;
            int arrowHeight;
            int arrowOffset;

            box.left = self->innerLeft;
            box.right = self->innerRight;
            box.top = self->innerTop;
            box.bottom = self->innerBottom;
            func_08CE08(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
                            0x40400000, 0x40400000, 0x40400000, 0x40400000, 0.0f);
            box.top += self->scrollBarBorder;
            box.bottom -= self->scrollBarBorder;
            box.right -= self->scrollBarBorder;
            box.left += self->scrollBarBorder;

            step = (float)box.bottom - (float)box.top;
            step /= (float)self->numItems;
            middle = (box.left + box.right) / 2;
            arrowHeight = self->scrollBarBorder * 2;
            if (step < arrowHeight)
                arrowHeight = step;
            arrowOffset = 0;
            if (arrowHeight < 4 && self->scrollBarBorder > 1) {
                arrowOffset = self->scrollBarBorder - 1;
                arrowHeight += arrowOffset;
            }

            if (start != 0) {
                int baseY = box.top + arrowHeight - arrowOffset;

                func_0916F0(box.left, baseY, middle, box.top - arrowOffset, box.right, baseY,
                                0xFFB07050, 1.0f, 1.0f, 0.0f);
            }
            if (self->itemsPerPage + start < self->numItems) {
                int baseY = box.bottom - arrowHeight + arrowOffset;

                func_0916F0(box.left, baseY, middle, box.bottom + arrowOffset, box.right, baseY,
                                0xFFB07050, 1.0f, 1.0f, 0.0f);
            }

            box.top += func_13FF70(step * (float)start);
            box.bottom = box.top + (int)((float)self->itemsPerPage * step);
            func_08CE08(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
                            0xFFB07050, 0xFFB07050, 0xFFB07050, 0xFFB07050, 0.0f);
        }

        func_089970();
        func_089578(useEncodedColor);
    }
}
