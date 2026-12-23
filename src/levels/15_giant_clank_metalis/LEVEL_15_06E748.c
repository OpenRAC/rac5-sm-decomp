/* RAC5 role
 * Symbol: func_06E748
 * Name: EvaluateAnimationTrack
 * Kind: descriptive
 * Subsystem: Animation / Key decoding
 * Confidence: high
 * Behavior: Evaluates one animation track at a given time and writes
 *   rotation, scale and translation of its bone. A track with one key is
 *   unpacked once and then copied from the cursor; for other tracks the
 *   function finds the two keys around the time, keeps them unpacked in the
 *   cursor and interpolates. Channels that the track does not contain take the
 *   default pose of the skeleton.
 * Evidence: The caller, LEVEL_01:0x08B1B8 and its copies in the other
 *   modules, passes the animation, its time, a track, a cursor and an element
 *   of the shared pose. func_0E86F8 interpolates the rotations, and D_001870B4
 *   is the current skeleton with its default pose.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x06E748, LEVEL_21.REL + 0x06E748; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x06E748 */
typedef unsigned char u8;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    Quat rotation;
    Vec3 scale;
    float pad1C;
    Vec3 translation;
    float pad2C;
} Component;

typedef struct {
    int pad00;
    u8 count;
    char pad05[3];
    void *bones;
    Component *defaults;
} Skeleton;

typedef struct {
    int pad00;
    u8 bone;
    u8 channels;
    char pad06[2];
    unsigned int key_count;
    const u8 *keys;
} Track;

typedef struct {
    char pad00[0x28];
    float length;
} Animation;

typedef struct {
    unsigned int key;
    float start;
    float end;
    int flags;
    Component from;
    Component to;
} Cursor;

extern struct {
    Skeleton *skeleton;
} D_001870B4;
extern int D_001870C0;
extern int D_001870C4;
extern struct {
    int count;
} D_001870C8;
extern int D_001870CC;

extern void func_0E86F8(Quat *out, const Quat *a, const Quat *b, float t);

static __inline__ float ReadTime(const u8 **data)
{
    short value = (*data)[0] | (*data)[1] << 8;

    *data += 2;
    return value * 0.00390625f;
}

static __inline__ void ReadRotation(const u8 **data, Quat *out)
{
    float scale = 0.0019569471f;
    const u8 *p = *data;
    unsigned int b0 = p[0];
    unsigned int b1 = p[1];
    unsigned int b2 = p[2];
    unsigned int b3 = p[3];
    unsigned int b4 = p[4];

    out->x = (b0 << 2 | b1 >> 6) * scale - 1.0f;
    out->y = ((b1 & 0x3F) << 4 | b2 >> 4) * scale - 1.0f;
    out->z = ((b2 & 0xF) << 6 | b3 >> 2) * scale - 1.0f;
    out->w = ((b3 & 3) << 8 | b4) * scale - 1.0f;
    *data += 5;
}

static __inline__ short ReadShort(const u8 *p)
{
    return p[0] | p[1] << 8;
}

static __inline__ void UnpackTranslation(const u8 *data, Vec3 *out)
{
    float x = ReadShort(data) * 0.1f;
    float y = ReadShort(data + 2) * 0.1f;
    float z = ReadShort(data + 4) * 0.1f;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void ReadTranslation(const u8 **data, Vec3 *out)
{
    float x = ReadShort(*data) * 0.1f;
    float y = ReadShort(*data + 2) * 0.1f;
    float z = ReadShort(*data + 4) * 0.1f;

    *data += 6;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void ReadScale(const u8 **data, Vec3 *out)
{
    const u8 *p = *data;
    unsigned int value = p[0];

    value |= p[1] << 8;
    value |= p[2] << 16;
    value |= p[3] << 24;
    out->x = (value >> 20 & 0x3FF) * 0.015625f;
    out->y = (value >> 10 & 0x3FF) * 0.015625f;
    out->z = (value & 0x3FF) * 0.015625f;
    *data += 4;
}

static __inline__ void LerpTranslation(Component *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->translation.x = a->x + (b->x - a->x) * t;
    out->translation.y = a->y + (b->y - a->y) * t;
    out->translation.z = a->z + (b->z - a->z) * t;
}

static __inline__ void LerpScale(Component *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->scale.x = a->x + (b->x - a->x) * t;
    out->scale.y = a->y + (b->y - a->y) * t;
    out->scale.z = a->z + (b->z - a->z) * t;
}

static __inline__ int GetKeySize(const Track *track)
{
    int size = track->channels & 1 ? 7 : 2;

    if (track->channels & 2)
        size += 6;
    return (track->channels & 4) + size;
}

static __inline__ void FindKeys(Animation *animation, float time, Track *track, Cursor *cursor, const u8 **from, const u8 **to, float *t, int looped)
{
    int size = GetKeySize(track);
    float start;
    float end;
    int last;
    int moved;

    do {
        *from = track->keys + cursor->key * size;
        last = !(cursor->key < track->key_count - 1);
        if (last) {
            if (looped)
                *to = track->keys;
            else
                *to = *from;
        } else {
            *to = *from + size;
        }
        start = ReadTime(from);
        end = ReadTime(to);
        if (last)
            end = animation->length;
        moved = 0;
        if (time < start) {
            if (cursor->key == 0)
                break;
            cursor->key--;
            moved = 1;
        }
        if (end < time) {
            if (last)
                break;
            cursor->key++;
            moved = 1;
        }
        if (moved)
            D_001870C0++;
    } while (moved);
    if (last && !looped)
        *t = 0.0f;
    else
        *t = (time - start) / (end - start);
    cursor->start = start;
    cursor->end = end;
}

void func_06E748(Animation *animation, float time, Track *track, Cursor *cursor, Component *out, int bone, int looped)
{
    if (track->key_count == 1) {
        if (cursor->flags & 1) {
            /* FAKEMATCH: asm block: retail copies the 48 bytes on $t0 to $t2 with a nop after each access, which no C form gives */
            __asm__ __volatile__(
                "lq $8, 0(%1)\n\tnop\n\tlq $9, 16(%1)\n\tnop\n\tlq $10, 32(%1)\n\tnop\n\t"
                "sq $8, 0(%0)\n\tnop\n\tsq $9, 16(%0)\n\tnop\n\tsq $10, 32(%0)"
                : : "r"(out), "r"(&cursor->from) : "$8", "$9", "$10", "memory");
            /* FAKEMATCH: empty barrier that clobbers $s1 once out is dead, so $s1 is saved as a quadword like in retail; without it 20 of 1094 words differ */
            __asm__ __volatile__("" : : "r"(cursor) : "$17");
        } else {
            const u8 *data = track->keys + 2;
            const u8 **stream = &data;

            if (track->channels & 1) {
                ReadRotation(stream, &out->rotation);
                cursor->from.rotation = out->rotation;
            } else {
                out->rotation = D_001870B4.skeleton->defaults[bone].rotation;
                cursor->from.rotation = out->rotation;
            }
            if (track->channels & 2) {
                UnpackTranslation(data, &out->translation);
                cursor->from.translation = out->translation;
                data += 6;
            } else {
                out->translation = D_001870B4.skeleton->defaults[bone].translation;
                cursor->from.translation = out->translation;
            }
            if (track->channels & 4) {
                ReadScale(&data, &out->scale);
                cursor->from.scale = out->scale;
            } else {
                out->scale = D_001870B4.skeleton->defaults[bone].scale;
                cursor->from.scale = out->scale;
            }
            cursor->flags |= 1;
        }
        D_001870C4++;
    } else if ((cursor->flags & 1) && cursor->start <= time && time <= cursor->end) {
        float t = (time - cursor->start) / (cursor->end - cursor->start);

        if (track->channels & 1)
            func_0E86F8(&out->rotation, &cursor->from.rotation, &cursor->to.rotation, t);
        else
            out->rotation = D_001870B4.skeleton->defaults[bone].rotation;
        if (track->channels & 2)
            LerpTranslation(out, &cursor->from.translation, &cursor->to.translation, t);
        else
            out->translation = D_001870B4.skeleton->defaults[bone].translation;
        if (track->channels & 4)
            LerpScale(out, &cursor->from.scale, &cursor->to.scale, t);
        else
            out->scale = D_001870B4.skeleton->defaults[bone].scale;
        D_001870CC++;
    } else {
        const u8 *from;
        const u8 *to;
        float t;

        FindKeys(animation, time, track, cursor, &from, &to, &t, looped);
        if (track->channels & 1) {
            Quat *a = &cursor->from.rotation;
            Quat *b = &cursor->to.rotation;

            ReadRotation(&from, a);
            ReadRotation(&to, b);
            func_0E86F8(&out->rotation, a, b, t);
        } else {
            out->rotation = D_001870B4.skeleton->defaults[bone].rotation;
        }
        if (track->channels & 2) {
            Vec3 *a = &cursor->from.translation;
            Vec3 *b = &cursor->to.translation;

            ReadTranslation(&from, a);
            ReadTranslation(&to, b);
            LerpTranslation(out, a, b, t);
        } else {
            out->translation = D_001870B4.skeleton->defaults[bone].translation;
        }
        if (track->channels & 4) {
            Vec3 *a = &cursor->from.scale;
            Vec3 *b = &cursor->to.scale;

            ReadScale(&from, a);
            ReadScale(&to, b);
            LerpScale(out, a, b, t);
        } else {
            out->scale = D_001870B4.skeleton->defaults[bone].scale;
        }
        cursor->flags |= 1;
        D_001870C8.count++;
    }
}
