/* RAC5 role
 * Symbol: func_167098
 * Name: HandleLinkedCharacterHit
 * Kind: inferred
 * Subsystem: Multiplayer / Damage
 * Confidence: medium
 * Behavior: Handles a hit on an object that stands for a character. A hit
 *   from class 0x93AC39D8 needs a free line between both characters, and a hit
 *   from a character weapon must be allowed against the target. The hit is
 *   passed on to the character. Returns 0 when it is rejected or there is no
 *   character, 1 without a source, 2 when the character survives or was
 *   already down, and 3 when it goes down, after recording who caused it.
 * Evidence: func_023E18 tests the line between two raised points,
 *   func_036BE8 tests a range of character states, func_036BF8 compares teams,
 *   and func_115DA8 and func_116028 update the match records. That the value
 *   at 0x96C is health is inferred from the test for zero after the hit.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x167098; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x167098 */
typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    unsigned short flags_0C;
} Collision;

typedef struct {
    char pad_00[0x10];
    Vec4 up_10;
    char pad_20[0x10];
    Vec4 pos_30;
    char pad_40[0x92C];
    float health_96C;
    char pad_970[0xFD0 - 0x970];
    Collision collision_FD0;
} Character;

typedef struct {
    Character *character_00;
} Link;

typedef struct {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x17];
    unsigned char kind_3F;
} Class;

struct Object {
    char pad_00[0x40];
    Class *class_40;
    char pad_44[0x14];
    Link *link_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern void func_023E18(float *from, float *to);
extern int func_036BE8(Character *character);
extern int func_1673D0(Object *o);
extern int func_036BF8(Character *character, Object *source);
extern void func_035D28(Character *target, float damage, int event, int element, const Vec4 *point, const Vec4 *normal, Object *source);
extern void func_167360(Object *o, int element);
extern void func_115DA8(Character *attacker, Character *target, Object *source, int c);
extern void func_116028(Character *character);

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void AddScaled3(float *d, const float *s, float k)
{
    d[0] = d[0] + s[0] * k;
    d[1] = d[1] + s[1] * k;
    d[2] = d[2] + s[2] * k;
}

int func_167098(Object *o, int event, int element, float damage, const Vec4 *point, const Vec4 *normal, Object *source)
{
    Link *link;
    Character *shooter;
    Collision *collision;
    int down;
    int byCharacter;
    unsigned char visible;
    Vec4 from;
    Vec4 to;

    link = o->link_58;
    if (link->character_00 != 0) {
        if (source == 0) {
            return 1;
        }
        if (source->class_40->id_24 == 0x93AC39D8) {
            shooter = source->link_58->character_00;
            collision = &shooter->collision_FD0;
            Copy3(&from.x, &shooter->pos_30.x);
            AddScaled3(&from.x, &shooter->up_10.x, 0.6f);
            Copy3(&to.x, &link->character_00->pos_30.x);
            AddScaled3(&to.x, &link->character_00->up_10.x, 0.6f);
            collision->flags_0C |= 8;
            visible = ((int (*)(float *from, float *to))func_023E18)(&from.x, &to.x);
            collision->flags_0C &= ~8;
            if (visible == 0) {
                return 0;
            }
        }
        down = 0;
        if (func_036BE8(link->character_00) != 0 || (o->flags_64 & 8)) {
            down = 1;
        }
        byCharacter = 0;
        if (source->class_40->kind_3F == 11 || source->class_40->kind_3F == 13 || func_1673D0(source) != 0) {
            byCharacter = 1;
        }
        if (byCharacter != 0 && source->link_58->character_00 != 0) {
            if (func_036BF8(link->character_00, source) == 0) {
                return 0;
            }
        }
        func_035D28(link->character_00, damage, event, element, point, normal, source);
        if (byCharacter != 0) {
            func_167360(o, element);
        }
        if (down != 0) {
            return 2;
        }
        if (link->character_00->health_96C != 0.0f) {
            return 2;
        }
        if (byCharacter != 0 && source->link_58->character_00 != 0) {
            func_115DA8(source->link_58->character_00, link->character_00, source, 0);
        } else if (source != o) {
            ((void (*)(Character *character, int unused))func_116028)(link->character_00, 0);
        }
        o->flags_64 |= 8;
        return 3;
    }
    return 0;
}
