/* USA LEVEL_01:0x065028. Consumes a pending effect state and updates the actor animation.
   Pinned build: 372/372 code bytes, 11 different words from +0x6c, and the table matches.
   Revisit the three coordinate stores, the scale lifetime and the order of the state-6 clears. */
typedef struct AnimationObject AnimationObject;

typedef struct {
    unsigned char unknown_00[0x20];
    float x;
    unsigned char unknown_24[4];
    float z;
    unsigned char unknown_2c[0xdc];
    unsigned short state;
    unsigned char unknown_10a[0x262];
    unsigned int animation;
    unsigned char unknown_370[0x22c];
    AnimationObject *animation_object;
} Actor;

typedef struct {
    unsigned char unknown_00[0x2c];
    float x;
    float height;
    float z;
    float vertical_speed;
    float scale;
    float target_height;
    unsigned int pending;
} Effect;

extern Effect D_2391B0;
extern void func_07CB58(AnimationObject *object, float blend, unsigned int index);
extern void func_07CD28(AnimationObject *object, unsigned int index, float blend, int restart, int enable, float offset);

void func_065028(void *record)
{
    Actor *actor = record;

    if (D_2391B0.pending == 0)
        return;

    switch (D_2391B0.pending) {
    case 2:
        actor->animation = 0x32;
        func_07CB58(actor->animation_object, 0.0f, 0x32);
        D_2391B0.x = D_2391B0.scale * actor->x;
        D_2391B0.height = D_2391B0.target_height;
        D_2391B0.z = D_2391B0.scale * actor->z;
        break;
    case 3:
        break;
    case 4:
        actor->animation = 0x33;
        func_07CD28(actor->animation_object, 0x33, 0.1f, 0, 1, 0.0f);
        break;
    case 5:
        actor->animation = 0x34;
        func_07CD28(actor->animation_object, 0x34, 0.1f, 0, 1, 0.0f);
        break;
    case 6:
        D_2391B0.vertical_speed = 0.0f;
        D_2391B0.height = 0.0f;
        actor->animation = 0x35;
        func_07CD28(actor->animation_object, 0x35, 0.1f, 0, 1, 0.0f);
        break;
    case 7:
        actor->animation = 0x36;
        func_07CD28(actor->animation_object, 0x36, 0.1f, 0, 1, 0.0f);
        break;
    }

    actor->state = (unsigned short)D_2391B0.pending;
    D_2391B0.pending = 0;
}
