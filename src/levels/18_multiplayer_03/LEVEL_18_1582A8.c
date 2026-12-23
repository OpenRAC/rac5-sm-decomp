/* RAC5 role
 * Symbol: func_1582A8
 * Name: FinishCaptureNodeTurn
 * Kind: descriptive
 * Subsystem: Multiplayer / Capture nodes
 * Confidence: medium
 * Behavior: Finishes the turn of a capture node. It rotates the stored axis
 *   by the final angle, writes the new facing to the object and sets its owner
 *   to mode 1. The next team becomes the current one and the taken flag is
 *   flipped. When the node is now taken, it calls func_1162F0 for the player
 *   held in the record, sets the slot value to 1000 times the team plus 2 and
 *   shows the captured message of that team to both players. Otherwise the
 *   slot value is 2002 and both players get a formatted text for the previous
 *   team. At the end it plays the sound D_001BF11C and clears the mode and the
 *   timer of the object.
 * Evidence: D_001D5F00 and D_001D5F18 hold the names mp46_red_captured and
 *   mp47_blue_captured. func_10DFE0 returns localized texts, func_072BC8 is
 *   the sound start function and the caller at LEVEL_18:0x158518 runs this
 *   body when the turn progress reaches 1. What the slot of func_11CA18
 *   controls is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1582A8; one complete USA placement
 */

/* LEVEL_18.REL:0x1582A8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
} Owner;

typedef struct {
    void *first_00;
    void *second_04;
    char pad_08[8];
    float angle_10;
    char pad_14[4];
    float current_18;
    char pad_1C[8];
    Vec3 axis_24;
    int slot_30;
    char pad_34[0xC];
    unsigned char team_40;
    unsigned char next_41;
    char pad_42;
    unsigned char taken_43;
} Node;

typedef struct {
    Vec3 right_00;
    char pad_0C[0x14];
    Vec3 forward_20;
    char pad_2C[0x19];
    unsigned char mode_45;
    char pad_46[0xE];
    Owner **owner_54;
    Node *node_58;
    char pad_5C[0x14];
    int timer_70;
} Object;

typedef struct {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float distance_1C;
    float falloff_20;
} Sound;

extern Sound *D_001BF11C;
extern char D_001D5F00[];
extern char D_001D5F18[];
extern char D_002E5500[];

extern int sprintf(char *out, const char *format, ...);
extern void func_1022B0(Vec3 *out, Vec3 *axis, float angle);
extern void func_135220(Owner *owner);
extern void func_1162F0(void *object);
extern void func_11CA18(int slot, float value, float time);
extern void func_0A6F20(int index, char *name, int id);
extern void func_0A6FA8(int index, char *text, int flag, int value);
extern char *func_10DFE0(int id);
extern void func_072BC8(Object *owner, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio,
                        int b0, float volume, float pitch, float distance, float falloff);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Show(Node *node, int team)
{
    func_11CA18(node->slot_30, team * 1000.0f + 2.0f, 2.0f);
}

#define SHOW_MESSAGE(player, name, id)    \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 40 of 149 words differ */ \
        func_0A6F20(player, name, id);    \
    } while (0)

static __inline__ void Announce(Node *node)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (node->team_40 == 0)
            SHOW_MESSAGE(i, D_001D5F00, 0x68E);
        else
            SHOW_MESSAGE(i, D_001D5F18, 0x68F);
    }
}

static __inline__ void Play(Object *o, Sound *sound)
{
    if (sound)
        func_072BC8(o, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->distance_1C,
                    sound->falloff_20);
}

void func_1582A8(Object *o)
{
    Node *node = o->node_58;
    Vec3 forward;
    int team;
    int i;
    long taken;
    int turned;

    node->current_18 = node->angle_10;
    func_1022B0(&forward, &node->axis_24, node->current_18);
    Copy(&o->forward_20, &forward);
    o->right_00.x = o->forward_20.z;
    o->right_00.z = -o->forward_20.x;
    func_135220(*o->owner_54);
    (*o->owner_54)->mode_45 = 1;
    team = node->team_40;
    node->team_40 = node->next_41;
    turned = node->taken_43 == 0;
    taken = turned;
    node->taken_43 = turned;
    if (taken) {
        if (node->first_00)
            func_1162F0(node->first_00);
        else if (node->second_04)
            func_1162F0(node->second_04);
        Show(node, node->team_40);
        Announce(node);
    } else {
        Show(node, 2);
        sprintf(D_002E5500, func_10DFE0(0x690), team == 0 ? func_10DFE0(0x665) : func_10DFE0(0x664));
        for (i = 0; i < 2; i++)
            func_0A6FA8(i, D_002E5500, 0, 0x5A);
    }
    Play(o, D_001BF11C);
    o->mode_45 = 0;
    o->timer_70 = 0;
}
