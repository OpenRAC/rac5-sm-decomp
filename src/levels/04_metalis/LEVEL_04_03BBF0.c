/* RAC5 role
 * Symbol: func_03BBF0
 * Name: AttachPlayerObject
 * Kind: descriptive
 * Subsystem: Player / Setup
 * Confidence: high
 * Behavior: Connects a new character object to the player record and returns
 *   1, or returns 0 when the player already has one. It restores the saved
 *   state and hides the player when that state says so, otherwise it resets
 *   the camera at the object. It copies the position to the player, puts it on
 *   the ground, makes the axes of the object perpendicular, registers its
 *   bounds and copies the matrix. Then it sets the callbacks, creates the
 *   wrench, the backpack of Clank and the Helipack when they are missing,
 *   resets the animation channels and seven smoothed values, and gives every
 *   object a link to the player.
 * Evidence: The three creations use the names Wrench, WrenchDefault,
 *   ClankPack and Helipack, which stand in the data of the module. func_018C98
 *   reads saved object state, func_04B648 probes the ground, func_0851A0 and
 *   func_098668 register bounds and func_07F9D0 creates an object from a class
 *   record. LEVEL_01_03B120.c calls this function with the global player
 *   record.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x03BBF0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x03BBF0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Player Player;
typedef struct Object Object;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[4];
    unsigned int *sounds;
    char pad_20[0x11];
    unsigned char bank;
    char pad_32[2];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad_00[8];
    float weight;
    char pad_0C[0xD0];
    void (*update)(void *actor);
    void (*animate)(void *actor);
    Player *player;
} Animator;

typedef struct {
    Player *player;
} Link;

struct Object {
    Matrix matrix;
    Model *model;
    unsigned char part;
    char pad_45[3];
    Animator *animator;
    char pad_4C[0xC];
    Link *link;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct Node Node;
struct Node {
    Node *next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Object *owner;
    Node **link;
};

typedef struct {
    char pad_00[0x18];
} Smoother;

typedef struct {
    char pad_00[0x40];
    float rate;
} Channel;

struct Player {
    Matrix matrix;
    char pad_040[0xC0];
    short animation;
    short last_animation;
    char pad_104[4];
    unsigned short state;
    unsigned short next_state;
    char pad_10C[0xF4];
    Vec4 heading;
    Vec4 wanted_heading;
    char pad_220[0xBC];
    float ground;
    float last_ground;
    char pad_2E4[0xAE];
    unsigned char blend_locked;
    char pad_393[0xD];
    Channel body;
    Vec4 lean;
    Vec4 wanted_lean;
    float speed;
    Channel upper;
    Channel head;
    Smoother smoothers[7];
    unsigned char smooth;
    char pad_539[0x63];
    Object *object;
    Object *clank;
    Object *wrench;
    Object *gadget;
    Object *helipack;
    Object *owner;
    char pad_5B4[0x38];
    char channels[2][0x1BC];
    char pad_964[0x1D8];
    char trail[0x494];
    Node node;
};

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x1C];
} Class;

typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} Registry;

typedef struct {
    char pad_00[0x68];
} Pool;

extern Player *D_0020DAA4;
extern Registry *D_002201B0;
extern char D_00227810[];
extern char D_00227818[];
extern char D_00227828[];
extern char D_00227838[];
extern Matrix D_00231740;
extern Pool D_00249EF8[2];
extern Vec4 D_0024F808;

extern float sqrtf(float x);
extern void func_002F78(float rate, Vec4 *position, int snap);
extern void func_003188(Vec4 *forward);
extern void func_0036C0(Vec4 *forward, int a, int b, float rate);
extern void func_003778(int a, float value, int b);
extern void func_0037A0(int a, float value, int b);
extern void func_0037D0(int a, float value, int b);
extern void func_0037F8(int a, float value, int b);
extern void func_013498(Smoother *smoother, float value, float rate, float damping, float limit);
extern int func_018C98(Object *object, void *other, unsigned short *saved, unsigned char *stage);
extern void func_028868(void *channels, Animator *animator);
extern void func_02A330(void *trail, Player *player);
extern void func_03A7C8(void *actor);
extern void func_03B450(void *actor);
extern void func_03D800(Player *player);
extern void func_03E230(void *actor);
extern int func_04B648(Player *player, float *height, float *water, int *status, Vec3 *normal, float reach, float scale);
extern void func_06C9C8(Player *player, unsigned int animation);
extern void func_06CA40(Player *player, int layer, int next, int animation);
extern Object *func_07F9D0(Class *type, unsigned int key, Matrix *matrix, int flags);
extern int func_0851A0(Vec4 *low, Vec4 *high, Object *object);
extern void func_08CC28(Channel *channel, int bone, int weight);
extern int func_08F070(Animator *animator, Channel *channel);
extern void func_098668(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern unsigned int func_11A9B0(char *name);
extern void func_136598(Player *player, unsigned int *sounds, unsigned int bank);

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Copy3(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec4 *v)
{
    float square = Dot(v, v);

    if (!(square < 2.3841858e-07f)) {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int GetFlags(Object *object)
{
    Part *part = &object->model->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->option_0C == 0)
        flags = plain;
    if (part->option_10 != 0)
        flags |= 0x100;
    if (part->option_14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Unlink(Node *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

static inline void MoveToPool(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int pool)
{
    Unlink(node);
    node->pool = pool;
    func_098668(&D_00249EF8[pool], node, low, high, flags);
}

static inline void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0851A0(&low, &high, node->owner))
        MoveToPool(node, &low, &high, flags, IsLarge(&low, &high));
    else
        Unlink(node);
}

static inline void SetOwner(Node *node, int kind, Object *owner)
{
    node->kind = kind;
    node->owner = owner;
}

static inline unsigned char IsVisible(const unsigned short *saved)
{
    return (*saved ^ 1) & 1;
}

static inline Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count; i++) {
        if (D_002201B0->classes[i].key == key)
            return &D_002201B0->classes[i];
    }
    return 0;
}

static inline Object *Create(unsigned int type, unsigned int key, Matrix *matrix)
{
    Class *type_class = FindClass(type);

    if (type_class == 0)
        return 0;
    return func_07F9D0(type_class, key, matrix, 0xFF);
}

static inline void SetChannel(Player *player, Channel *channel, int bone)
{
    func_08CC28(channel, bone, 1);
    func_08F070(player->object->animator, channel);
}

static inline void SetPlayer(Object *object, Player *player)
{
    if (object != 0)
        object->link->player = player;
}

int func_03BBF0(Player *player, Object *object, int place)
{
    unsigned short saved;
    int visible;
    float speed;

    if (player->owner != 0)
        return 0;
    player->owner = object;
    D_0020DAA4 = player;
    visible = 1;
    saved = 0;
    if (func_018C98(object, 0, &saved, 0)) {
        if (saved & 1) {
            player->last_animation = -1;
            player->animation = 0x21;
            player->state = 0;
            player->next_state = 0;
            object->flags |= 0x20;
            visible = 0;
        } else {
            func_03D800(player);
            func_003778(0, 1.0f, 3);
            func_0037A0(0, 1.0f, 3);
            func_0037D0(0, 1.0f, 3);
            func_0037F8(0, 1.0f, 3);
            func_002F78(0.0f, &object->matrix.position, 1);
            func_003188(&object->matrix.forward);
            func_0036C0(&object->matrix.forward, 0, 3, 1.0f);
        }
    }
    if (visible || place) {
        Copy3(&player->matrix.position, &object->matrix.position);
        func_02A330(player->trail, player);
        func_04B648(player, &player->matrix.position.y, 0, 0, 0, 10.0f, 0.2f);
        player->last_ground = player->ground = player->matrix.position.y;
        Normalize(&object->matrix.forward);
        Cross(&object->matrix.right, &object->matrix.up, &object->matrix.forward);
        object->matrix.right.w = 0.0f;
        Normalize(&object->matrix.right);
        Cross(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
        object->matrix.up.w = 0.0f;
        player->object = object;
        player->matrix = object->matrix;
        SetOwner(&player->node, 2, object);
        UpdateNode(&player->node, GetFlags(player->object) | 0x40);
        Copy(&player->heading, &player->matrix.forward);
        Copy(&player->wanted_heading, &player->matrix.forward);
    }
    object->animator->update = func_03A7C8;
    object->animator->animate = func_03B450;
    object->animator->player = player;
    if (IsVisible(&saved) && player->wrench == 0)
        player->wrench = Create(func_11A9B0(D_00227810), func_11A9B0(D_00227818), &D_00231740);
    if (player->wrench != 0) {
        Part *part = &player->wrench->model->parts[player->wrench->part];

        if (part->bank < 0xFF && part->sounds != 0)
            func_136598(player, part->sounds - 2, part->bank);
        player->wrench->animator->weight = 0.0f;
        player->wrench->flags |= 0x10;
        if (!visible)
            player->wrench->flags |= 0x20;
    }
    if (player->clank == 0)
        player->clank = Create(func_11A9B0(D_00227828), func_11A9B0(D_00227828), &D_00231740);
    if (player->clank != 0) {
        player->clank->animator->weight = 1.0f;
        if (!visible)
            player->clank->flags |= 0x20;
    }
    if (player->helipack == 0)
        player->helipack = Create(func_11A9B0(D_00227838), func_11A9B0(D_00227838), &D_00231740);
    func_028868(player->channels[0], player->object->animator);
    func_028868(player->channels[1], player->object->animator);
    func_06C9C8(player, 0x34);
    func_06CA40(player, 0, 0xFFFF, 0x34);
    SetChannel(player, &player->body, 2);
    player->body.rate = 0.001f;
    SetChannel(player, &player->upper, 0x36);
    SetChannel(player, &player->head, 0x4A);
    object->animator->animate = func_03E230;
    player->smooth = 1;
    player->lean = D_0024F808;
    player->wanted_lean = D_0024F808;
    player->speed = 0.0f;
    player->blend_locked = 0;
    speed = player->speed;
    func_013498(&player->smoothers[0], speed, 0.4f, 0.2f, 100000.0f);
    func_013498(&player->smoothers[1], speed, 0.4f, 0.2f, 100000.0f);
    func_013498(&player->smoothers[2], speed, 0.15f, 0.2f, 100000.0f);
    func_013498(&player->smoothers[3], speed, 0.15f, 0.2f, 100000.0f);
    func_013498(&player->smoothers[4], speed, 0.5f, 0.2f, 100000.0f);
    func_013498(&player->smoothers[5], speed, 0.3f, 0.2f, 100000.0f);
    func_013498(&player->smoothers[6], speed, 0.4f, 0.2f, 100000.0f);
    SetPlayer(player->object, player);
    SetPlayer(player->wrench, player);
    SetPlayer(player->gadget, player);
    SetPlayer(player->clank, player);
    SetPlayer(player->helipack, player);
    return 1;
}
