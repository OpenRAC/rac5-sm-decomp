/* RAC5 role
 * Symbol: func_0380B8
 * Name: BounceThrownObject
 * Kind: descriptive
 * Subsystem: Physics / Thrown objects
 * Confidence: medium
 * Behavior: Lets a thrown object bounce off a surface. On the first contact
 *   it reduces the two horizontal speed values to 4 percent, reports the
 *   contact and plays the bounce sound. When the new position lies behind the
 *   surface it is mirrored back to the front. Marks the contact as handled.
 *   The old position and the rest flag in the last two arguments are not read.
 * Evidence: func_038250 receives the object, the hit point and the normal,
 *   func_0872A0 starts a positional sound with the values of D_0024A5E0, and
 *   the position is moved by twice its distance from the hit point. The caller
 *   moves the object along its speed and passes the hit it found.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0380B8; one complete USA placement
 */

/* LEVEL_02.REL:0x0380B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct GDE_Sound GDE_Sound;
typedef struct Obj Obj;
typedef struct Voice Voice;

struct GDE_Sound {
    char reserved[0x14];
    float volume_ratio, pitch_ratio, distance_ratio, falloff_ratio;
};

typedef struct {
    char reserved[0x38];
    float response_x;
    char reserved_3c[4];
    float response_z;
    char reserved_44[0xC];
    unsigned char updated;
} Contact;

extern GDE_Sound *D_0024A5E0;

extern void func_038250(void *unused, void *origin, Vec3 *axis);
extern void func_0872A0(Obj *obj, GDE_Sound *preset, Voice **handle, int loop,
                        int sound_flags, int positional_flags,
                        unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio,
                        float distance_ratio, float falloff_ratio);

void func_0380B8(Obj *obj, Contact *contact, Vec3 *axis, Vec3 *pivot, Vec3 *pos, Vec3 *from, int rest)
{
    Vec3 diff;
    GDE_Sound *preset;

    if (contact->updated == 0) {
        contact->response_x *= 0.04f;
        contact->response_z *= 0.04f;
        func_038250(obj, pivot, axis);
        preset = D_0024A5E0;
        if (preset != 0) {
            func_0872A0(obj, preset, 0, 0, 0, 0, 0, 1,
                        preset->volume_ratio, preset->pitch_ratio,
                        preset->distance_ratio, preset->falloff_ratio);
        }
    }

    diff.x = pos->x - pivot->x;
    diff.y = pos->y - pivot->y;
    diff.z = pos->z - pivot->z;
    if (diff.x * axis->x + diff.y * axis->y + diff.z * axis->z < 0.0f) {
        pos->x += diff.x * -2.0f;
        pos->y += diff.y * -2.0f;
        pos->z += diff.z * -2.0f;
    }
    contact->updated = 1;
}
