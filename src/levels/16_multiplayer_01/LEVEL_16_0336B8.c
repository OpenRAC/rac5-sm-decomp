/* LEVEL_16:0x0336B8 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_001A2134;
extern A *D_001A2138;
extern A *D_001A213C;
extern A *D_001A2144;
extern A *D_001A2148;
extern A *D_001A214C;
extern A *D_001A2150;
extern A *D_001A2158[3];
extern A *D_001A2164;

extern struct GDE_Sound *func_106E98(unsigned hash);

void func_0336B8(void)
{
    if (!D_001A2134)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0x1298E61B);
            D_001A2134 = (A *)resolved_sound;
        }
    if (!D_001A2138)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0xF4F95945);
            D_001A2138 = (A *)resolved_sound;
        }
    if (!D_001A213C)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0x090979AC);
            D_001A213C = (A *)resolved_sound;
        }
    if (!D_001A2144)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0xF5F63C3D);
            D_001A2144 = (A *)resolved_sound;
        }
    if (!D_001A2148)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0x5B9C5FD5);
            D_001A2148 = (A *)resolved_sound;
        }
    if (!D_001A214C)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0x4DABDBB6);
            D_001A214C = (A *)resolved_sound;
        }
    if (!D_001A2150)
        {
            struct GDE_Sound *resolved_sound = func_106E98(0xB84BF700);
            D_001A2150 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_106E98(0xC8DA3575);
        D_001A2158[0] = (A *)resolved_sound;
    }
    if (D_001A2158[0])
        D_001A2158[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x23ED8E76);
        D_001A2158[1] = (A *)resolved_sound;
    }
    if (D_001A2158[1])
        D_001A2158[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_106E98(0xCC2FE548);
        D_001A2158[2] = (A *)resolved_sound;
    }
    if (D_001A2158[2])
        D_001A2158[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x8569B635);
        D_001A2164 = (A *)resolved_sound;
    }
    if (D_001A2164)
        D_001A2164->scale *= 0.7f;
}
