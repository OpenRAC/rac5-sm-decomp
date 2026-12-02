/* USA Medical Outpost, Mirror event callback at 0x18E720 (176 bytes).
 * Default pinned GNU EE links 184 bytes, with 32 differing words from +0x30.
 * Adding -mno-check-zero-division reproduces the complete body and its rand
 * import. The divisor is the constant two.
 * The class dispatcher supplies six integer-class arguments and a float.
 * Mirror uses only the object and returns the original event result.
 * The registration producer fills the two sound pointers. An active
 * voice skips the sound lookup.
 */
typedef struct Voice Voice;

typedef struct Sound {
    unsigned char pad00[0x14];
    float ratio[4];
} Sound;

typedef struct {
    unsigned char pad00[4];
    unsigned char flag;
} Owner;

typedef struct {
    unsigned char pad00[0x18];
    Voice *voice;
} State;

typedef struct Obj {
    unsigned char pad00[0x54];
    Owner *owner;
    State *state;
} Obj;

extern Sound *D_0038E4A0[];
extern int rand(void);
extern void func_07E070(Obj *obj, int sound, Voice **handle, int loop, int c4,
                         int b1, unsigned char priority, int b0,
                         float f0, float f1, float f2, float f3);

int func_18E720(Obj *obj, int event, int hit_class, float *position,
                void *contact, void *source, float damage)
{
    State *state = obj->state;
    Sound *sound;
    int count;
    Voice **slot;

    obj->owner->flag = 1;
    if (state->voice == 0) {
        count = 2;
        sound = D_0038E4A0[rand() % count];
        slot = &state->voice;
        if (sound != 0)
            func_07E070(obj, (int)sound, slot, 0, 0, 0, 0, 1,
                        sound->ratio[0], sound->ratio[1], sound->ratio[2], sound->ratio[3]);
    }
    return 2;
}
