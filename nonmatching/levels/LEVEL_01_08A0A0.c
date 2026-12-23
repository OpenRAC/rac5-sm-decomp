/* RAC5 role
 * Symbol: func_08A0A0
 * Name: EvaluateAnimationTrack
 * Kind: descriptive
 * Subsystem: Animation / Key decoding
 * Confidence: high
 * Behavior: Evaluates one animation track at a given time and writes
 *   rotation, scale and translation of its bone. A track with one key is
 *   unpacked once and then copied from the cursor. For other tracks the two
 *   keys kept in the cursor are used while the time lies between them;
 *   otherwise the function steps through the packed keys until it finds the
 *   surrounding pair, unpacks both into the cursor and stores their times.
 *   The result is interpolated, and channels that the track does not
 *   contain take the default pose of the skeleton.
 * Evidence: The caller func_08B1B8 passes the animation, its time, a track,
 *   a cursor and an element of the shared pose, and names the same
 *   component layout. func_122D10 interpolates the rotations, D_0023F034 is
 *   the current skeleton with its default pose, and D_0023F040 to
 *   D_0023F04C count search steps and the three paths. The packed rotation
 *   has four 10-bit parts and the packed scale three.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x08A0A0; 20 USA placements
 */

/* USA LEVEL_01.REL:0x08A0A0, 4376 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 4352 bytes; 1076 differing words by position, 33 after alignment; first
 * difference +0x0. No matching credit.
 * Remaining difference: the path for a single cached key copies 48 bytes with three lq,
 * nop, sq groups on fixed registers in retail; a C copy uses other registers and is 24
 * bytes shorter. The output pointer in $s1 is saved with sq. The remaining code agrees.
 * Reopen when a quadword copy primitive with fixed registers is accepted.
 */
/* LEVEL_01:0x08A0A0 -- evaluates one animation track at a time: finds the two keys around it, unpacks them into the cursor and interpolates rotation, scale and translation. */
typedef unsigned char u8;
typedef unsigned int QW __attribute__((mode(TI)));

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
} D_0023F034;
extern int D_0023F040;
extern int D_0023F044;
extern struct {
    int count;
} D_0023F048;
extern int D_0023F04C;

extern void func_122D10(Quat *out, const Quat *a, const Quat *b, float t);

static __inline__ void CopyComponent(Component *out, const Component *in)
{
    QW *d = (QW *)out;
    const QW *s = (const QW *)in;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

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
            D_0023F040++;
    } while (moved);
    if (last && !looped)
        *t = 0.0f;
    else
        *t = (time - start) / (end - start);
    cursor->start = start;
    cursor->end = end;
}

void func_08A0A0(Animation *animation, float time, Track *track, Cursor *cursor, Component *out, int bone, int looped)
{
    if (track->key_count == 1) {
        if (cursor->flags & 1) {
            CopyComponent(out, &cursor->from);
        } else {
            const u8 *data = track->keys + 2;
            const u8 **stream = &data;

            if (track->channels & 1) {
                ReadRotation(stream, &out->rotation);
                cursor->from.rotation = out->rotation;
            } else {
                out->rotation = D_0023F034.skeleton->defaults[bone].rotation;
                cursor->from.rotation = out->rotation;
            }
            if (track->channels & 2) {
                UnpackTranslation(data, &out->translation);
                cursor->from.translation = out->translation;
                data += 6;
            } else {
                out->translation = D_0023F034.skeleton->defaults[bone].translation;
                cursor->from.translation = out->translation;
            }
            if (track->channels & 4) {
                ReadScale(&data, &out->scale);
                cursor->from.scale = out->scale;
            } else {
                out->scale = D_0023F034.skeleton->defaults[bone].scale;
                cursor->from.scale = out->scale;
            }
            cursor->flags |= 1;
        }
        D_0023F044++;
    } else if ((cursor->flags & 1) && cursor->start <= time && time <= cursor->end) {
        float t = (time - cursor->start) / (cursor->end - cursor->start);

        if (track->channels & 1)
            func_122D10(&out->rotation, &cursor->from.rotation, &cursor->to.rotation, t);
        else
            out->rotation = D_0023F034.skeleton->defaults[bone].rotation;
        if (track->channels & 2)
            LerpTranslation(out, &cursor->from.translation, &cursor->to.translation, t);
        else
            out->translation = D_0023F034.skeleton->defaults[bone].translation;
        if (track->channels & 4)
            LerpScale(out, &cursor->from.scale, &cursor->to.scale, t);
        else
            out->scale = D_0023F034.skeleton->defaults[bone].scale;
        D_0023F04C++;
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
            func_122D10(&out->rotation, a, b, t);
        } else {
            out->rotation = D_0023F034.skeleton->defaults[bone].rotation;
        }
        if (track->channels & 2) {
            Vec3 *a = &cursor->from.translation;
            Vec3 *b = &cursor->to.translation;

            ReadTranslation(&from, a);
            ReadTranslation(&to, b);
            LerpTranslation(out, a, b, t);
        } else {
            out->translation = D_0023F034.skeleton->defaults[bone].translation;
        }
        if (track->channels & 4) {
            Vec3 *a = &cursor->from.scale;
            Vec3 *b = &cursor->to.scale;

            ReadScale(&from, a);
            ReadScale(&to, b);
            LerpScale(out, a, b, t);
        } else {
            out->scale = D_0023F034.skeleton->defaults[bone].scale;
        }
        cursor->flags |= 1;
        D_0023F048.count++;
    }
}
