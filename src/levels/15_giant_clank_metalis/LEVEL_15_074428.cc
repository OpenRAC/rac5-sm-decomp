/* RAC5 role
 * Symbol: func_074428
 * Name: DrawQueuedMeshParts
 * Kind: descriptive
 * Subsystem: Render / Draw queue
 * Confidence: high
 * Behavior: Draws the queued mesh parts of the layers from the first to the
 *   last argument in two passes; the second pass takes only the entries whose
 *   buffer field is 3. It sets a fixed render state, then walks the entry list
 *   of every layer and texture index. For each entry it activates the material
 *   when material, frame or tint changed, sends the inverse scale, calls the
 *   context and matrix lists, sends an offset and a scale color, updates the
 *   alpha reference and the texture offset, starts the vertex program and
 *   references the geometry data. The state is reset at the end.
 * Evidence: The entry layout and the tables D_001ACDD8, D_001ACDE0 and
 *   D_001ACDE8 are those filled by the accepted queue function at 0x90178.
 *   func_078070 activates a material slot, func_082600 selects the vertex
 *   programs 0x11 and 0x14, and the dlib_displist imports append to the
 *   current display list. What the two passes stand for is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x074428, LEVEL_21.REL + 0x074428; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x074428 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct Tag {
    int word[4];
} Tag;

typedef struct DisplayList {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct DisplayDouble {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct Slot {
    u16 count;
    char pad02[0x12];
    u16 textures[8];
    float offset_u;
    float offset_v;
    char pad2C[8];
    u8 blend_mode;
    u8 alpha_mode;
    char pad36[6];
} Slot;

typedef struct Material {
    char pad00[0x68];
    u32 flags;
    u32 count;
    Slot slots[1];
} Material;

typedef struct DrawEntry {
    u32 offset_u : 8;
    u32 offset_v : 8;
    u32 index : 8;
    u32 option : 1;
    u32 flag : 1;
    u32 group : 3;
    u32 buffer : 2;
    u32 spare : 1;
    u32 matrix : 9;
    u32 depth : 11;
    u32 texture : 10;
    u32 layer : 2;
    float scale;
    u32 colour;
    u32 tint;
    void *second;
    u32 first;
    void *context;
    Material *material;
    struct DrawEntry *next;
} DrawEntry;

extern "C" {
extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern int D_0014AEC4;
extern struct {
    u32 value;
} D_0014B050;
extern struct {
    u32 value;
} D_0014B054;
extern Matrix D_0016C540;
extern void *D_001A21D0[];
extern u16 D_001ACDD8[4];
extern u16 D_001ACDE0[4];
extern DrawEntry *D_001ACDE8[4][768];

extern void *memset(void *p, int c, unsigned int n);
extern void func_071150(int a, int b, int c, int d);
extern void func_077D68(bool state);
extern int func_078070(Material *material, u32 index, u32 frame, int upload);
extern void func_081270(int state);
extern void func_081378(int state);
extern void func_081388(u32 color);
extern void func_0813D0(int a);
extern void func_0813E0(int a, int b);
extern void func_0813E8(int a, int b);
extern void func_0813F0(int a, int b);
extern void func_081400(float u, float v);
extern void func_081420(void);
extern void func_0814D8(float u, float v);
extern void func_081518(int a);
extern void func_081520(bool enabled);
extern void func_081528(int a, int b, int c, int d, int e);
extern int func_082600(int program);
extern void func_0828E8(bool enabled, u8 reference, u32 test);
void func_074428(u32 first_layer, u32 last_layer);
}

extern void List_AddWords(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void List_AddReference(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void List_AddCall(DisplayList *list, void *data) __asm__("dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata");
extern void List_StartProgram(DisplayList *list, int address) __asm__("dlib_displist_mscal__FP13DLIB_DISPLISTi");

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void SendOffset(DisplayList *list, Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((u32 *)list->next)[3] = 0x6C01001C;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(u16 *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void SendScale(DisplayList *list, Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((u32 *)list->next)[3] = 0x6C01001D;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(u16 *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void Flush(DisplayList *list)
{
    u32 *words;

    *(Tag *)list->tag = g_cntTag;
    words = (u32 *)list->next;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0x13000000;
    list->next += 0x10;
    *(u16 *)list->tag = 1;
    list->tag = list->next;
    list->next += 0x10;
}

void func_074428(u32 first_layer, u32 last_layer)
{
    Vec4 position;
    Matrix world;
    Matrix local;
    Vec4 offset;
    Vec4 scale;
    Vec4 inverse;
    Material *material = 0;
    u32 group = 0;
    u32 tint = 0;
    u32 matrix = 0xFFFF;
    bool flag = false;
    u32 reference = 0x40;
    u32 layer;
    u32 texture;
    u8 pass;
    DrawEntry *entry;
    DisplayDouble *lists;

    func_081270(5);
    func_081388(0xFFFFFFFF);
    func_0813D0(0);
    func_081270(4);
    func_081528(0, 2, 3, 0, 0);
    func_081270(0);
    func_081270(9);
    func_0813E0(1, 1);
    func_0813E8(0, 1);
    func_0813F0(0, 0);
    Clear(&position);
    func_071150((int)&position, 2, 0, 0);
    func_081270(10);
    func_081400(1.0f, 1.0f);
    func_081270(1);
    func_077D68(0);
    D_0014AEC4 = 0x18;
    lists = &db_dlist;
    world = D_0016C540;
    local = D_0016C540;
    Clear(&offset);
    offset.w = 1.0f;
    Clear(&scale);
    scale.w = 1.0f;
    func_0828E8(1, 0x40, 5);
    SendOffset(lists->list, &offset);
    SendScale(lists->list, &scale);
    for (pass = 0; pass < 2; pass++) {
        Flush(lists->list);
        if (pass) {
            func_082600(0x14);
        } else {
            func_082600(0x11);
        }
        Flush(lists->list);
        for (layer = first_layer; layer <= last_layer; layer++) {
            u32 last_texture;

            texture = D_001ACDD8[layer];
            last_texture = D_001ACDE0[layer];
            for (; texture <= last_texture; texture++) {
                for (entry = D_001ACDE8[layer][texture]; entry != 0; entry = entry->next) {
                    float size;

                    if (!((pass && entry->buffer == 3) || (!pass && entry->buffer != 3))) {
                        continue;
                    }
                    if (material != entry->material || entry->group != group
                        || ((material->flags & 0x20) && tint != entry->tint)) {
                        if (entry->material->flags & 0x20) {
                            D_0014B050.value = entry->tint;
                            tint = entry->tint;
                        } else {
                            D_0014B054.value = entry->colour;
                        }
                        func_078070(entry->material, 0, entry->group, 1);
                        group = entry->group;
                        material = entry->material;
                    }
                    size = 1.0f / entry->scale;
                    memset(&inverse, 0, sizeof(inverse));
                    inverse.x = size;
                    inverse.y = size;
                    inverse.z = size;
                    inverse.w = 1.0f;
                    List_AddWords(lists->list, 0, &inverse, 1);
                    if (entry->context) {
                        List_AddCall(lists->list, entry->context);
                    }
                    if (matrix != entry->matrix) {
                        List_AddCall(lists->list, D_001A21D0[entry->matrix]);
                        matrix = entry->matrix;
                    }
                    if (entry->flag != flag) {
                        flag = entry->flag;
                        func_077D68(flag);
                    }
                    func_081520(entry->option);
                    if (material->flags & 0x20) {
                        offset.x = (float)(entry->tint & 0xFF);
                        offset.y = (float)((entry->tint >> 8) & 0xFF);
                        offset.z = (float)((entry->tint >> 16) & 0xFF);
                        offset.w = (float)((entry->tint >> 24) & 0xFF);
                        if (material->flags & 4) {
                            offset.w = 253.0f;
                        }
                        SendOffset(lists->list, &offset);
                        scale.x = 0.0f;
                        scale.y = 0.0f;
                        scale.z = 0.0f;
                        scale.w = 1.0f;
                        SendScale(lists->list, &scale);
                    } else {
                        u32 colour = entry->colour;

                        if (material->flags & 8) {
                            scale.x = 1.0f;
                            scale.y = 1.0f;
                            scale.z = 1.0f;
                            scale.w = 1.0f;
                        } else {
                            scale.x = (float)(colour & 0xFF) / 255.0f;
                            scale.y = (float)((entry->colour >> 8) & 0xFF) / 255.0f;
                            scale.z = (float)((entry->colour >> 16) & 0xFF) / 255.0f;
                            scale.w = (float)((entry->colour >> 24) & 0xFF) / 255.0f;
                        }
                        if (material->flags & 4) {
                            scale.w = 0.99f;
                        }
                        SendScale(lists->list, &scale);
                        if (material->flags & 8) {
                            offset.x = 255.0f;
                            offset.y = 255.0f;
                            offset.z = 255.0f;
                            offset.w = 128.0f;
                            SendOffset(lists->list, &offset);
                        } else {
                            offset.x = 0.0f;
                            offset.y = 0.0f;
                            offset.z = 0.0f;
                            offset.w = 0.0f;
                            SendOffset(lists->list, &offset);
                        }
                    }

                    u8 alpha = entry->colour >> 24;
                    bool enabled = true;

                    if (material->slots[0].alpha_mode == 1) {
                        u32 value = alpha >> 2;

                        if (reference != value) {
                            func_0828E8(enabled, value, 5);
                            reference = value;
                        }
                    } else {
                        enabled = false;
                        if (reference != 0) {
                            reference = 0;
                            func_0828E8(enabled, 0x40, 5);
                        }
                    }
                    if (material->flags & 0x40) {
                        func_0814D8((float)entry->offset_u / 256.0f, (float)entry->offset_v / 256.0f);
                    } else {
                        func_0814D8(material->slots[0].offset_u, material->slots[0].offset_v);
                    }
                    func_081420();
                    func_081518(7);
                    Flush(lists->list);
                    List_StartProgram(lists->list, 0);
                    List_AddReference(lists->list, entry->second, entry->first >> 4);
                    Flush(lists->list);
                }
            }
        }
    }
    func_081378(1);
    func_0828E8(0, 0x40, 5);
    func_0814D8(0.0f, 0.0f);
    func_077D68(0);
    func_081520(0);
}
