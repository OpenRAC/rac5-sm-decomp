/* LEVEL_17:0x033000 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_00195734;
extern A *D_00195738;
extern A *D_0019573C;
extern A *D_00195744;
extern A *D_00195748;
extern A *D_0019574C;
extern A *D_00195750;
extern A *D_00195758[3];
extern A *D_00195764;

extern struct GDE_Sound *func_106410(unsigned hash);

void func_033000(void)
{
    if (!D_00195734)
        {
            struct GDE_Sound *resolved_sound = func_106410(0x1298E61B);
            D_00195734 = (A *)resolved_sound;
        }
    if (!D_00195738)
        {
            struct GDE_Sound *resolved_sound = func_106410(0xF4F95945);
            D_00195738 = (A *)resolved_sound;
        }
    if (!D_0019573C)
        {
            struct GDE_Sound *resolved_sound = func_106410(0x090979AC);
            D_0019573C = (A *)resolved_sound;
        }
    if (!D_00195744)
        {
            struct GDE_Sound *resolved_sound = func_106410(0xF5F63C3D);
            D_00195744 = (A *)resolved_sound;
        }
    if (!D_00195748)
        {
            struct GDE_Sound *resolved_sound = func_106410(0x5B9C5FD5);
            D_00195748 = (A *)resolved_sound;
        }
    if (!D_0019574C)
        {
            struct GDE_Sound *resolved_sound = func_106410(0x4DABDBB6);
            D_0019574C = (A *)resolved_sound;
        }
    if (!D_00195750)
        {
            struct GDE_Sound *resolved_sound = func_106410(0xB84BF700);
            D_00195750 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_106410(0xC8DA3575);
        D_00195758[0] = (A *)resolved_sound;
    }
    if (D_00195758[0])
        D_00195758[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_106410(0x23ED8E76);
        D_00195758[1] = (A *)resolved_sound;
    }
    if (D_00195758[1])
        D_00195758[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_106410(0xCC2FE548);
        D_00195758[2] = (A *)resolved_sound;
    }
    if (D_00195758[2])
        D_00195758[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_106410(0x8569B635);
        D_00195764 = (A *)resolved_sound;
    }
    if (D_00195764)
        D_00195764->scale *= 0.7f;
}
