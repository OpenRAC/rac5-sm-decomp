/* USA LEVEL_01.REL [0x153B38, 0x153F50), object gathering and rendering.
 * The pinned route emits 1048 bytes, with the first difference at +0x0.
 * Recover the scratch layout and value lifetimes around memset and gathering.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float v[9];
} M3;

typedef struct {
    float x, y, z, w;
} ClipPlane;

typedef struct {
    unsigned char reserved_00[0x60];
    ClipPlane planes[5];
} ClipView;

typedef struct {
    unsigned char reserved_00[2];
    unsigned short type;
    M3 rotation;
    Vec3 position;
    float distance;
    unsigned char reserved_38[0x4C];
} RenderItem;

typedef struct ItemBlock {
    struct ItemBlock *next;
    unsigned char reserved_04[8];
    RenderItem *items;
    int count;
} ItemBlock;

typedef struct {
    unsigned char reserved_00[8];
    ItemBlock *blocks;
} RenderGroup;

typedef struct {
    int model;
    unsigned char reserved_04[0x28];
} ItemType;

typedef struct {
    unsigned char reserved_00[0x10];
    float radius;
    unsigned char reserved_14[0x18];
    float scale;
    unsigned char reserved_30[0x80];
} RenderModel;

typedef struct {
    int i0;
    int i4;
    char pad0[0x80 - 0x8];
    float f80;
} Rec;

typedef struct {
    Rec record;
    unsigned char reserved_84[12];
} DrawPacket;

typedef struct {
    unsigned char reserved_00[0x1A9C];
    DrawPacket *front;
    DrawPacket *back;
} PacketPool;

extern const ClipView *D_001F6140;
extern const ItemType D_0021D3A0[];
extern RenderModel D_00391BAC[];
extern const unsigned int *D_00206D90;
extern PacketPool D_002330F8;

extern void *memset(void *, int, unsigned int);
extern void func_034098(char *object, int first, int second, unsigned char state);
extern void func_128DB8(M3 *destination, void *unused, M3 *source,
                        float x, float y, float z);
extern void func_034880(Rec *packet, int unused, int basis, int position,
                        int color, int mode, float inverse_scale);
extern void func_035788(int side, int packets, int count, char *model,
                        int *header, int first, int second);

void func_153B38(const RenderGroup *group)
{
    RenderItem *visible[3][256];
    int counts[3];
    int header[8];
    unsigned int color;
    const ClipView *view;
    ItemBlock *block;
    int i;

    memset(counts, 0, sizeof(counts));
    view = D_001F6140;
    for (block = group->blocks; block; block = block->next) {
        RenderItem *item = block->items;
        RenderItem *end = item + block->count;
        do {
            if (item->distance < 35.0f) {
                int model = D_0021D3A0[item->type].model;
                float limit = -D_00391BAC[model].radius;
                const ClipPlane *plane = view->planes;
                const ClipPlane *last = plane + 5;
                while (!(item->position.x * plane->x +
                         item->position.y * plane->y +
                         item->position.z * plane->z + plane->w < limit)) {
                    if (++plane == last) {
                        int count = counts[model];
                        if (count != 256) {
                            visible[model][count] = item;
                            counts[model] = count + 1;
                        }
                        break;
                    }
                }
            }
        } while (++item != end);
    }

    color = *D_00206D90 & 0x00FFFFFFu;
    func_034098((char *)header, -1, -1, 1);
    for (i = 0; i < 3; ++i) {
        RenderModel *model;
        DrawPacket *front;
        DrawPacket *back;
        int count = counts[i];
        int available;
        float scale;
        int j;
        if (count == 0)
            continue;

        front = D_002330F8.front;
        back = D_002330F8.back;
        available = back - front;
        if (count > available)
            count = available;
        if (count == 0)
            break;

        model = &D_00391BAC[i];
        scale = model->scale;
        for (j = 0; j != count; ++j) {
            RenderItem *item = visible[i][j];
            M3 basis;
            Vec3 position;
            DrawPacket *packet;
            unsigned int alpha;

            func_128DB8(&basis, 0, &item->rotation,
                         scale, scale, scale);
            position = item->position;
            if (item->distance < 30.0f) {
                alpha = 255;
                packet = front++;
            } else {
                alpha = (int)((1.0f - (item->distance - 30.0f) * 0.2f)
                              * 255.89999389648438f);
                packet = --back;
            }
            func_034880(&packet->record, (int)model, (int)&basis,
                         (int)&position, color | (alpha << 24), 2,
                         1.0f / scale);
        }
        j = front - D_002330F8.front;
        count = D_002330F8.back - back;
        {
            DrawPacket *first = D_002330F8.front;
            D_002330F8.front = front;
            D_002330F8.back = back;
            if (j != 0)
                func_035788(0, (int)first, j, (char *)model, header, 0, 0);
            if (count != 0)
                func_035788(1, (int)back, count, (char *)model, header, 0, 0);
        }
    }
}
