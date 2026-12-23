/* RAC5 role
 * Symbol: func_0B9858
 * Name: UpdateQuickSelectInput
 * Kind: descriptive
 * Subsystem: Multiplayer menu / Quick select
 * Confidence: high
 * Behavior: Handles the input of the quick select ring of the current player
 *   slot. While button bit 0x1000 is held it counts down a delay and then
 *   opens the ring. On release it swaps to the other weapon after a short
 *   press, or closes the ring, stores the selected item in D_001AAA88 when it
 *   can be used, and returns to state 4. While the ring is open it moves the
 *   selection with the directional buttons through func_0B92A0 or with the
 *   stick, turning the stick angle into a segment number, and plays a sound
 *   when the selection changes.
 * Evidence: func_018B70 copies the state record, func_0B92A0 maps the
 *   directional buttons to the next index, func_0A50B0 plays a menu sound,
 *   func_0220C8 and func_022A90 give the amount and the kind of an item.
 *   D_001E4090 and D_001E7A80 are the records of the two local players. The
 *   use of the byte tables D_001AF4A0 and D_001AF4A8 is only partly known. The
 *   first look-up of the player is not used; the game loads the constant 1 and
 *   the upper half of the address of D_001AF10C for it.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B9858; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B9858 */
typedef struct {
    int mode;
    int previous;
    int argument;
} GameMode;

typedef struct {
    int count;
    int slices;
    int stride;
    int pad0C;
    int *items;
    int index;
} RingData;

typedef struct {
    unsigned int state;
    char pad04[4];
    int nextState;
    char pad0C[8];
    int index;
    unsigned char open;
    unsigned char locked;
    char pad1A[2];
    int lockTime;
    char pad20[0xC];
    int holdTime;
    int pressFrame;
    int releaseFrame;
    int buttons;
    char pad3C[0x1C];
    int page;
    char pad5C[0xC];
    RingData *data;
} Ring;

typedef struct {
    int pad00;
    int buttons;
    unsigned char stickX;
    unsigned char stickY;
} Pad;

typedef struct {
    char pad000[0xF8];
    int team;
    char pad0FC[0x8A4];
    int weapon;
} Player;

typedef struct {
    char pad00[0x40];
    int amount;
} Item;

extern int D_001AF10C;
extern Ring D_001AF3C0[];
extern unsigned char D_001AF4A0[];
extern unsigned char D_001AF4A2;
extern unsigned char D_001AF4A8[];
extern int D_001A1AE4;
extern int D_001AAA88;
extern Player D_001E4090;
extern Player D_001E7A80;

extern float atan2f(float y, float x);
extern float floorf(float value);
extern GameMode *func_018B70(GameMode *mode);
extern void func_018B98(int state, int argument);
extern int func_027E58(void);
extern void func_027B70(void);
extern void func_0BA960(int value);
extern void func_079328(unsigned int value);
extern unsigned int func_025618(int weapon, int team);
extern void func_021540(Player *player, int value);
extern Item *func_0220C8(unsigned int item, int team);
extern int func_022A90(int item, int sub);
extern void func_0A5F08(void);
extern int func_0A50B0(int sound);
extern int func_0B92A0(int index, unsigned int buttons);

static __inline__ int GetMode(void)
{
    GameMode mode;

    func_018B70(&mode);
    return mode.mode;
}

static __inline__ Ring *GetRing(void)
{
    return &D_001AF3C0[D_001AF10C];
}

static __inline__ Player *GetPlayer(void)
{
    if (D_001AF10C != 0) {
        if (D_001AF10C == 1)
            return &D_001E7A80;
    }
    return &D_001E4090;
}

static __inline__ int GetItem(int index)
{
    return GetRing()->data->items[index];
}

static __inline__ unsigned char IsUsable(int item)
{
    Item *entry = func_0220C8(item, GetPlayer()->team);

    if (func_022A90(item, -1) != 0 && entry->amount == 0)
        return 0;
    return item != 0;
}

static __inline__ unsigned int FramesSince(int now, int then)
{
    if (now < then)
        return 0xFFFFFF + then - now;
    return now - then;
}

static __inline__ int GetStickX(Pad *pad)
{
    return pad->stickX;
}

static __inline__ int WrapIndex(int index, int count)
{
    return index == count ? 0 : index;
}

static __inline__ void ApplyIndex(Ring *ring)
{
    if (ring->data->index != ring->index)
        func_0A50B0(8);
    ring->data->index = ring->index;
}

static __inline__ int Round(float value)
{
    return (int)floorf(value + 0.5f);
}

static __inline__ float GetAngle(float y, float x)
{
    if (x == 0.0f)
        x += 1e-06f;
    return atan2f(y, x);
}

void func_0B9858(Pad *pad, int buttons)
{
    /* Looked up and not used below. The game starts this test of the slot number: it loads the constant 1 and the upper half
       of the address of D_001AF10C before the first call. */
    Player *owner = GetPlayer(); /* FAKEMATCH: nobody reads this player; the lookup only accounts for a constant and half of an address in front of the first call; without it the code is 4 bytes longer */
    int mode = GetMode();
    Ring *ring = GetRing();
    int pressed;

    ring->buttons = pad ? pad->buttons : 0;
    if (pad && ring->page != -1 && (pad->buttons & 0x1000) && func_027E58()) {
        D_001AF4A8[D_001AF10C] = 1;
        ring->pressFrame = D_001A1AE4;
        ring->holdTime--;
        if (ring->holdTime < 0)
            ring->holdTime = 0;
        if (ring->holdTime == 0) {
            ring->open = 1;
            func_0BA960(1);
            ring->pressFrame -= 14;
            if (mode != 6) {
                if (D_001AF4A2) {
                    func_079328(0x80);
                    D_001AF4A0[D_001AF10C] = 1;
                }
                func_027B70();
            }
        }
    } else {
        ring->releaseFrame = D_001A1AE4;
        if (ring->state < 2 && D_001AF4A8[D_001AF10C]) {
            D_001AF4A8[D_001AF10C] = 0;
            if (FramesSince(ring->releaseFrame, ring->pressFrame) < 4) {
                Player *player = GetPlayer();
                int weapon = func_025618(player->weapon, player->team);

                if (weapon)
                    func_021540(player, weapon);
            }
            ring->pressFrame = ring->releaseFrame;
        }
        ring->holdTime = 4;
        if (ring->open) {
            ring->open = 0;
            if (ring->index != -1 && ring->page == 0) {
                if (IsUsable(GetItem(ring->index)))
                    D_001AAA88 = ring->data->items[ring->index];
            }
            ring->nextState = 4;
            func_0A5F08();
            func_079328(2);
            D_001AF4A0[D_001AF10C] = 0;
            if (mode != 4)
                func_018B98(4, 0);
        }
    }
    if (ring->open) {
        pressed = pad ? (pad->buttons & 0xF0) != 0 : 0;
        if (pad && ring->locked) {
            ring->lockTime--;
            if (ring->lockTime < 0 || (GetStickX(pad) < 0xE0 && GetStickX(pad) > 0x20) || pressed) {
                ring->lockTime = 0;
                ring->locked = 0;
            }
        }
        if (pad && !ring->locked) {
            if (pressed) {
                ring->index = func_0B92A0(ring->index, buttons);
                ApplyIndex(ring);
            } else {
                int x = pad->stickX - 0x80;
                int y = 0x80 - pad->stickY;
                float along = x;
                float up = y;
                float angle;

                if (x * x + y * y < 0x2400)
                    return;
                angle = GetAngle(up, along);
                if (x < 0 && y < 0)
                    angle += 6.2831855f;
                else if (x >= 0 && y < 0)
                    angle += 6.2831855f;
                ring->index = Round(angle / (6.2831855f / ring->data->slices));
                ring->index = WrapIndex(ring->index, ring->data->count);
                ApplyIndex(ring);
            }
        }
    }
}
