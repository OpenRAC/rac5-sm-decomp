/* RAC5 role
 * Symbol: func_029E90
 * Name: DrawModelQueue
 * Kind: descriptive
 * Subsystem: Lightweight models / Draw queue
 * Confidence: high
 * Behavior: Draws one of the two queues of lightweight model packets. It
 *   sends the first two level lights and the ambient color to the vector unit,
 *   sorts the packets by their key word, activates the material of each packet
 *   when its state changes, and for every instance selects a program by
 *   visibility, sends its color, tint, matrix and scale, and references the
 *   mesh data in the display list. Nothing happens when the queue is empty.
 * Evidence: D_0017B278 is the packet queue, func_029D30 is the comparator
 *   given to qsort and func_078070 activates a material. The light list and
 *   the ambient color are read from the level data D_0015B710. The meaning of
 *   the visibility codes 1 to 3 is inferred from the programs they select. One
 *   local vector is unused: the retail frame reserves these 16 bytes and no
 *   retail instruction touches them.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x029E90, LEVEL_21.REL + 0x029E90; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x029E90 */
typedef unsigned int QW __attribute__((mode(TI)));

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 rows[4];
} Matrix;

typedef struct {
    unsigned int w[4];
} Tag;

typedef struct {
    int w00;
    QW *cur;
    Tag *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DoubleBuffer;

typedef struct {
    Vec3 direction;
    int w0C;
    unsigned int color;
} Light;

typedef struct {
    unsigned int ambient;
    char pad04[8];
    Light *lights;
    unsigned int light_count;
} World;

typedef struct {
    int visibility;
    unsigned char r, g, b, a;
    char pad08[8];
    QW matrix[7];
    float scale;
    char pad84[0xC];
} Command;

typedef struct Material Material;

typedef struct {
    unsigned int index : 13;
    unsigned int layer : 5;
    unsigned int pass : 3;
    unsigned int state : 10;
    unsigned int done : 1;
    Command *commands;
    int command_count;
    void *data;
    unsigned int size;
    Material *material;
} Packet;

typedef struct {
    Packet packets[2][128];
    unsigned int order[128];
    int count[2];
    int entry;
    char pad1A0C[0x9C];
    Vec3 center;
    int mode;
} Renderer;

extern "C" void dlib_displist_qw(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern "C" void dlib_displist_add_call(DisplayList *list, void *packet) __asm__("dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata");
extern "C" void dlib_displist_add_ref(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");

extern "C" {
extern Renderer D_0017B278;
extern struct {
    World *active;
} D_0015B710;
extern Matrix D_0016C540;
extern Vec4 D_00162440;
extern DoubleBuffer db_dlist;
extern Tag g_cntTag;

extern void *memset(void *p, int c, unsigned int n);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern int func_029D30(const void *a, const void *b);
extern void func_029D40(int mode);
extern void func_029E30(void);
extern int func_0710B0(void *sphere, int mode, int count, void *extras);
extern int func_078070(Material *material, unsigned int slot, unsigned int frame, int upload);
extern void func_081270(int feature);
extern void func_081290(int feature);
extern void func_081378(int a0);
extern void func_081400(float u, float v);
extern void func_0814D8(float u, float v);
extern void func_082528(void);
extern int func_082600(int program);
}

static inline void Unpack(DisplayList *list, unsigned int address, const Vec4 *value)
{
    int count;

    *list->tag = g_cntTag;
    list->cur[0] = 0;
    ((unsigned int *)list->cur)[3] = 0x6C010000 | address;
    list->cur[1] = *(QW *)value;
    count = 1;
    count++;
    *(unsigned short *)list->tag = count;
    list->tag = (Tag *)(list->cur + 2);
    list->cur += 3;
}

static inline void EndTag(DisplayList *list)
{
    unsigned int *words;
    int count = 0;

    *list->tag = g_cntTag;
    words = (unsigned int *)list->cur;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0x13000000;
    list->cur++;
    count++;
    *(unsigned short *)list->tag = count;
    list->tag = (Tag *)list->cur;
    list->cur++;
}

static inline float Half(unsigned int value)
{
    return value >> 1;
}

extern "C" void func_029E90(int queue)
{
    int count = D_0017B278.count[queue];

    if (count != 0) {
        Matrix lights = D_0016C540;
        Matrix colors = D_0016C540;
        Vec4 white = D_00162440;
        DoubleBuffer *lists = &db_dlist;
        Vec3 direction;
        Light *light = D_0015B710.active->lights;
        unsigned int light_count = D_0015B710.active->light_count;
        unsigned int k;
        int i;
        int j;
        DisplayList *list;
        Packet *packets;
        unsigned int *order;
        int state;

        if (light_count > 2)
            light_count = 2;
        for (k = 0; k < light_count; k++) {
            direction.x = light[k].direction.x;
            direction.y = light[k].direction.y;
            direction.z = light[k].direction.z;
            if (k == 0) {
                lights.rows[0].x = direction.x;
                lights.rows[1].x = direction.y;
                lights.rows[2].x = direction.z;
                colors.rows[0].z = ((light[k].color >> 16) & 0xFF) * 0.5f;
                colors.rows[0].y = ((light[k].color >> 8) & 0xFF) * 0.5f;
                colors.rows[0].x = (light[k].color & 0xFF) * 0.5f;
            } else if (k == 1) {
                lights.rows[0].y = direction.x;
                lights.rows[1].y = direction.y;
                lights.rows[2].y = direction.z;
                colors.rows[1].z = ((light[k].color >> 16) & 0xFF) * 0.5f;
                colors.rows[1].y = ((light[k].color >> 8) & 0xFF) * 0.5f;
                colors.rows[1].x = (light[k].color & 0xFF) * 0.5f;
            } else if (k == 2) {
                lights.rows[0].z = direction.x;
                lights.rows[1].z = direction.y;
                lights.rows[2].z = direction.z;
                colors.rows[2].z = ((light[k].color >> 16) & 0xFF) * 0.5f;
                colors.rows[2].y = ((light[k].color >> 8) & 0xFF) * 0.5f;
                colors.rows[2].x = (light[k].color & 0xFF) * 0.5f;
            }
        }
        for (; light_count < 3; light_count++) {
            colors.rows[light_count].x = 0.0f;
            colors.rows[light_count].y = 0.0f;
            colors.rows[light_count].z = 0.0f;
            colors.rows[light_count].w = 0.0f;
        }
        colors.rows[3].z = ((D_0015B710.active->ambient >> 16) & 0xFF) * 0.5f;
        colors.rows[3].y = ((D_0015B710.active->ambient >> 8) & 0xFF) * 0.5f;
        colors.rows[3].x = (D_0015B710.active->ambient & 0xFF) * 0.5f;
        colors.rows[3].w = 128.0f;
        list = db_dlist.list;
        dlib_displist_qw(list, 0x15, &lights, 3);
        dlib_displist_qw(list, 0x18, &colors, 4);
        Vec4 ambient = { 0.0f, 0.0f, 0.0f, 1.0f };
        Vec4 spare; /* unused; the retail frame reserves these 16 bytes */
        Unpack(list, 0x1C, &ambient);
        packets = D_0017B278.packets[queue];
        for (i = 0; i < count; i++)
            D_0017B278.order[i] = *(unsigned int *)&packets[i];
        qsort(D_0017B278.order, count, sizeof(unsigned int), func_029D30);
        state = -1;
        func_029D40(queue);
        func_081378(1);
        func_081400(1.0f, 1.0f);
        func_0814D8(0.0f, 0.0f);
        D_0017B278.entry = func_0710B0(&D_0017B278.center, D_0017B278.mode, 0, 0);
        order = D_0017B278.order;
        for (j = 0; j < count; j++, order++) {
            Packet *packet = &packets[*order & 0x1FFF];
            Command *command;
            Command *end;

            if (packet->state != state) {
                state = packet->state;
                func_078070(packet->material, 0, packet->pass, 0);
                if (queue == 1) {
                    func_081270(4);
                    func_081290(0);
                }
            }
            command = packet->commands;
            end = command + packet->command_count;
            for (; command != end; command++) {
                Vec4 tint = { 0.0f, 0.0f, 0.0f, 128.0f };
                Vec4 color = { 0.0f, 0.0f, 0.0f, 128.0f };

                switch (command->visibility) {
                case 3:
                    func_082600(0x14);
                    break;
                case 2:
                    func_082600(0x11);
                    break;
                case 1:
                    func_082600(0x11);
                    break;
                }
                color.x = Half(command->r);
                color.y = Half(command->g);
                color.z = Half(command->b);
                color.w = Half(command->a);
                tint.x = 1.0f;
                tint.y = 1.0f;
                tint.z = 1.0f;
                tint.w = 1.0f;
                Unpack(lists->list, 0x1B, &color);
                Unpack(lists->list, 0x1D, &tint);
                dlib_displist_add_call(lists->list, command->matrix);
                Vec4 scale = { command->scale, command->scale, command->scale, 1.0f };
                dlib_displist_qw(lists->list, 0, &scale, 1);
                func_082528();
                dlib_displist_add_ref(lists->list, packet->data, packet->size >> 4);
                EndTag(lists->list);
            }
        }
        func_029E30();
    }
}
