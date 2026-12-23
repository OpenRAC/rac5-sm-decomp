/* RAC5 role
 * Symbol: func_0294D8
 * Name: InitModelInstance
 * Kind: descriptive
 * Subsystem: Lightweight models / Instance setup
 * Confidence: high
 * Behavior: Fills a lightweight model instance from a model resource,
 *   according to the resource type. For type 0x10000001 it stores the model,
 *   two switch distances and, for each of six streams, the measured sizes,
 *   then allocates one block and builds the packets in it. For type 0x10000004
 *   it stores the scaled bounding sphere and, for two detail levels, the
 *   scaled distance and the list of parts that the part mask allows: the
 *   original list when all parts of the range count, otherwise a filtered
 *   copy; the packet tables are cleared.
 * Evidence: func_029AF0 measures a tagged stream into three words, and
 *   func_0D4FE0 and func_0D4F30 are allocators that receive the source name
 *   D_00162420 and a line number. The neighbours belong to
 *   CORE/Lightweight/LW_Model. The count and copy loops test the group of the
 *   last selected part instead of the current one. func_029B60 builds
 *   the packets of one stream.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0294D8, LEVEL_21.REL + 0x0294D8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0294D8 */
extern void *memset(void *dest, int value, unsigned int size);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[3];
    unsigned char group;
    int pad_04;
    int pad_08;
} Part;

typedef struct {
    int pad_00;
    float distance;
    int pad_08;
    int count;
    Part *parts;
    char pad_14[0x10];
} Detail;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    int pad_00;
    int detail_count;
    Detail details[6];
    Sphere bounds;
} StaticModel;

typedef struct {
    char pad_00[0x10];
    float distance;
    int pad_14;
    unsigned int *streams[6];
} DynamicModel;

typedef struct {
    int pad_00;
    unsigned int type;
    int pad_08;
    int key;
    char pad_10[0xC];
    void *data;
} Resource;

typedef struct {
    Part *parts;
    int pad_04;
    unsigned short count;
    unsigned short frame;
} PartList;

typedef struct {
    int count;
    int tag_size;
    int data_size;
} PacketSize;

typedef struct {
    void *tags;
    void *packet_data;
} Packet;

typedef struct {
    int dynamic;
    union {
        DynamicModel *model;
        Sphere bounds;
    } u;
    PartList lists[2];
    float distances[2];
    int key;
    PacketSize sizes[6];
    Packet packets[6];
} Instance;

extern char D_00162420[];

extern void func_029AF0(int *result, const unsigned int *stream);
extern void func_029B60(Packet *packet, char *tags, char *packet_data, PacketSize *size, Resource *resource, unsigned int *stream);
extern void *func_0D4FE0(int size, int zero, const char *file, int line);
extern void *func_0D4F30(int alignment, int size, int zero, const char *file, int line);

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline int IsSelected(const Part *part, unsigned int mask)
{
    return mask & (1 << part->group);
}

static inline int Min(int a, int b)
{
    return a < b ? a : b;
}

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

static inline void Filter(Part *out, const Part *part, int n, const Part *last, unsigned int mask)
{
    const Part *stop = part + n;

    for (; part != stop; part++) {
        if (IsSelected(last, mask))
            *out++ = *part;
    }
}

void func_0294D8(Instance *instance, Resource *resource, unsigned int mask)
{
    instance->key = resource->key;
    switch (resource->type) {
    case 0x10000001: {
        DynamicModel *model;
        int tag_size;
        int data_size;
        char *tags;
        char *packet_data;
        int i;
        int j;
        int k;

        instance->dynamic = 1;
        model = resource->data;
        instance->u.model = model;
        for (i = 0; i < 2; i++)
            instance->distances[i] = model->distance;
        tag_size = 0;
        data_size = 0;
        for (j = 0; j < 6; j++) {
            unsigned int *stream = model->streams[j];
            PacketSize *size = &instance->sizes[j];

            if (stream != 0)
                func_029AF0((int *)size, stream);
            else
                memset(size, 0, sizeof(PacketSize));
            tag_size += size->tag_size;
            data_size += size->data_size;
        }
        tag_size = (tag_size + 15) & ~15;
        tags = func_0D4FE0(tag_size + data_size, 0, D_00162420, 0xFA);
        packet_data = tags + tag_size;
        for (k = 0; k < 6; k++) {
            unsigned int *stream = model->streams[k];
            PacketSize *size = &instance->sizes[k];
            Packet *packet = &instance->packets[k];

            if (size->count == 0) {
                memset(packet, 0, sizeof(Packet));
            } else {
                func_029B60(packet, tags, packet_data, size, resource, stream);
                tags += size->tag_size;
                packet_data += size->data_size;
            }
        }
        break;
    }
    case 0x10000004: {
        StaticModel *model;
        Sphere *bounds;
        int i;

        instance->dynamic = 0;
        model = resource->data;
        bounds = &instance->u.bounds;
        Scale(&bounds->center, &model->bounds.center, 0.01f);
        bounds->radius = model->bounds.radius * 0.01f;
        for (i = 0; i < 2; i++) {
            Detail *detail = &model->details[Min(i, model->detail_count - 1)];
            Part *begin;
            Part *end;
            Part *first;
            Part *last;
            Part *part;
            Part *stop;
            int span;
            int total;
            int count;

            instance->distances[i] = detail->distance * 0.01f;
            begin = detail->parts;
            end = begin + detail->count;
            for (first = begin; first != end; first++) {
                if (IsSelected(first, mask))
                    break;
            }
            for (last = end - 1; last != begin - 1; last--) {
                if (IsSelected(last, mask))
                    break;
            }
            span = Max(last - first + 1, 0);
            total = span;
            if (span == 0) {
                instance->lists[i].parts = 0;
                instance->lists[i].count = 0;
            } else {
                count = 0;
                stop = first + total;
                for (part = first; part != stop; part++) {
                    if (IsSelected(last, mask))
                        count++;
                }
                if (count == total) {
                    instance->lists[i].parts = first;
                } else {
                    Part *parts = func_0D4F30(16, count * sizeof(Part), 0, D_00162420, 0x14B);

                    Filter(parts, first, total, last, mask);
                    instance->lists[i].parts = parts;
                }
                instance->lists[i].count = count;
            }
            instance->lists[i].frame = 0;
        }
        memset(instance->sizes, 0, sizeof(instance->sizes));
        memset(instance->packets, 0, sizeof(instance->packets));
        break;
    }
    }
}
