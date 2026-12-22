/* RAC5 role
 * Symbol: func_0C4C30
 * Name: UpdateQuickSelectInput
 * Kind: descriptive
 * Subsystem: Menu / Quick select
 * Confidence: high
 * Behavior: Handles the input of the quick select menu of the current player
 *   slot. While button bit 0x1000 is held it counts down a delay and then
 *   opens the menu, pausing the game unless the state is 6; on release it
 *   closes the menu, stores the selected item in D_001EB908 on the first page
 *   and returns to state 4. While the menu is open it moves the selection with
 *   the directional buttons through func_0C47D8 or with the stick, turning the
 *   stick angle into a segment number, and plays a sound when the selection
 *   changes. It returns nothing.
 * Evidence: func_019000 copies the state record, func_0C47D8 maps the
 *   directional buttons to the next index, func_0B0848 plays a menu sound, and
 *   the caller LEVEL_01:0x0CA790 passes the pad record and its button word.
 *   The use of the byte tables D_001F04F0 and D_001F04F8 is only partly known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C4C30; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C4C30 */
typedef struct {
    unsigned int state;
    int w_04;
    int w_08;
} Snapshot;

typedef struct {
    int count_00;
    int segments_04;
    int stride_08;
    int w_0C;
    int *items_10;
    int selected_14;
} Page;

typedef struct {
    unsigned int state_00;
    int w_04;
    int w_08;
    int w_0C;
    int w_10;
    int selected_14;
    unsigned char open_18;
    unsigned char locked_19;
    char pad_1A[2];
    int lock_1C;
    char pad_20[0xC];
    int delay_2C;
    int pressed_30;
    int released_34;
    char pad_38[0x20];
    int page_58;
    char pad_5C[0xC];
    Page *data_68;
} Menu;

typedef struct {
    int w_00;
    unsigned int buttons_04;
    unsigned char stickX_08;
    unsigned char stickY_09;
} Pad;

typedef struct {
    char pad_00[0x38];
    int w_38;
} Player;

extern Player *D_001E2EAC;
extern int D_001E2EB8;
extern unsigned char D_001E2EC0;
extern int D_001EB908;
extern int D_001F0164;
extern Menu D_001F0418[];
extern unsigned char D_001F04F0[];
extern unsigned char D_001F04F2;
extern unsigned char D_001F04F8[];
extern char D_00221EC0[];

extern float atan2f(float y, float x);
extern float floorf(float x);
extern Snapshot *func_019000(Snapshot *out);
extern void func_019028(int state, int arg);
extern void func_022208(char *record);
extern void func_028500(void);
extern int func_0287F8(void);
extern void func_080C60(unsigned int value);
extern int func_0B0848(int index);
extern void func_0B1738(void);
extern int func_0B6D00(int a, int b);
extern int func_0C47D8(int selected, unsigned int buttons);
extern void func_0C5B60(int value);

static __inline__ Menu *GetMenu(void)
{
    return &D_001F0418[D_001F0164];
}

static __inline__ unsigned int FramesBetween(int now, int then)
{
    if (now < then) {
        now -= 0xFFFFFF;
        return then - now;
    }
    return now - then;
}

static __inline__ void Unlock(Menu *m)
{
    m->lock_1C = 0;
    m->locked_19 = 0;
}

static __inline__ float Angle(float y, float x)
{
    if (x == 0.0f) {
        x += 0.000001f;
    }
    return atan2f(y, x);
}

static __inline__ int Round(float x)
{
    return (int)floorf(x + 0.5f);
}

static __inline__ void Select(Menu *m, int index)
{
    m->selected_14 = index;
    if (m->data_68->selected_14 != m->selected_14) {
        func_0B0848(8);
    }
    m->data_68->selected_14 = m->selected_14;
}

void func_0C4C30(Pad *pad, unsigned int buttons)
{
    Snapshot snap;
    Menu *m;
    unsigned int state;
    int direction;
    int *slot;

    slot = &D_001F0164;
    func_019000(&snap);
    state = snap.state;
    m = &D_001F0418[*slot];
    if (pad != 0 && m->page_58 != -1 && (pad->buttons_04 & 0x1000) && func_0287F8()) {
        D_001F04F8[D_001F0164] = 1;
        m->pressed_30 = D_001E2EB8;
        m->delay_2C--;
        if (m->delay_2C < 0) {
            m->delay_2C = 0;
        }
        if (m->delay_2C == 0) {
            m->open_18 = 1;
            func_0C5B60(1);
            m->pressed_30 -= 14;
            if (state != 6) {
                if (D_001E2EAC->w_38 != 0 || D_001E2EC0 != 0 || m->page_58 == 2) {
                    func_0B6D00(1, 0);
                } else if (D_001F04F2 != 0) {
                    func_080C60(0x80);
                    D_001F04F0[D_001F0164] = 1;
                }
                func_028500();
            }
        }
    } else {
        m->released_34 = D_001E2EB8;
        if (m->state_00 < 2 && D_001F04F8[D_001F0164] != 0) {
            D_001F04F8[D_001F0164] = 0;
            if (FramesBetween(m->released_34, m->pressed_30) < 4) {
                func_022208(D_00221EC0);
            }
            m->pressed_30 = m->released_34;
        }
        m->delay_2C = 4;
        if (m->open_18) {
            m->open_18 = 0;
            if (m->selected_14 != -1 && m->page_58 == 0) {
                if (GetMenu()->data_68->items_10[m->selected_14] != 0) {
                    D_001EB908 = m->data_68->items_10[m->selected_14];
                }
            }
            m->w_08 = 4;
            func_0B1738();
            func_080C60(2);
            D_001F04F0[D_001F0164] = 0;
            if (state != 4) {
                func_019028(4, 0);
            }
        }
    }
    if (!m->open_18) {
        return;
    }
    if (pad != 0) {
        direction = (pad->buttons_04 & 0xF0) != 0;
    } else {
        direction = 0;
    }
    if (pad != 0 && m->locked_19) {
        m->lock_1C--;
        if (m->lock_1C < 0) {
            Unlock(m);
        } else {
            int x = pad->stickX_08;

            if (x < 0xE0) {
                if (x > 0x20) {
                    Unlock(m);
                    goto unlocked;
                }
            }
            if (direction) {
                Unlock(m);
            }
        }
    }
unlocked:
    if (pad != 0 && !m->locked_19) {
        if (direction) {
            Select(m, func_0C47D8(m->selected_14, buttons));
        } else {
            int dx = pad->stickX_08 - 0x80;
            int dy = 0x80 - pad->stickY_09;
            float x = dx;
            float y = dy;
            float angle;

            if (dx * dx + dy * dy < 0x2400) {
                return;
            }
            angle = Angle(y, x);
            if (dx < 0 && dy < 0) {
                angle += 6.2831855f;
            } else if (dx >= 0 && dy < 0) {
                angle += 6.2831855f;
            }
            m->selected_14 = Round(angle / (6.2831855f / (float)m->data_68->segments_04));
            Select(m, m->selected_14 == m->data_68->count_00 ? 0 : m->selected_14);
        }
    }
}
