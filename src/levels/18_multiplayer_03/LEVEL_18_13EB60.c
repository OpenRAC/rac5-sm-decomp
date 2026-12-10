/* USA LEVEL_18.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_143270.c
   (LEVEL_16.REL 0x143270), placed at 0x13EB60..+112. Calls and data
   use this module's local addresses; the comments below describe the original. */
extern const float D_002E4CF0;

struct Obj {
    char pad[0x18];
    float a;
    float b;
};

struct Ctx {
    char pad[0x58];
    struct Obj *obj;
};

void func_143270(struct Ctx *c, float dt)
{
    struct Obj *o = c->obj;
    float p = o->a;
    float v = o->b;
    float t = (1.0f - p) * 500.0f - D_002E4CF0 * v;
    v = v + t * dt;
    o->b = v;
    p = p + v * dt;
    o->a = p;
    if (p < 0.1f) {
        o->a = 0.1f;
    }
}
