extern const float D_002E4A60;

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
    float t = (1.0f - p) * 500.0f - D_002E4A60 * v;
    v = v + t * dt;
    o->b = v;
    p = p + v * dt;
    o->a = p;
    if (p < 0.1f) {
        o->a = 0.1f;
    }
}
