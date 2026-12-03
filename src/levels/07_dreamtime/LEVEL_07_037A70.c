/* LEVEL_07:0x037A70 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct A {
    char pad[0x14];
    float scale;
} A;

extern A *D_002088FC;
extern A *D_00208900;
extern A *D_00208904;
extern A *D_0020890C;
extern A *D_00208910;
extern A *D_00208914;
extern A *D_00208918;
extern A *D_00208920[3];
extern A *D_0020892C;

extern struct GDE_Sound *func_12D068(unsigned hash);

void func_037A70(void)
{
    if (!D_002088FC)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0x1298E61B);
            D_002088FC = (A *)resolved_sound;
        }
    if (!D_00208900)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0xF4F95945);
            D_00208900 = (A *)resolved_sound;
        }
    if (!D_00208904)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0x090979AC);
            D_00208904 = (A *)resolved_sound;
        }
    if (!D_0020890C)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0xF5F63C3D);
            D_0020890C = (A *)resolved_sound;
        }
    if (!D_00208910)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0x5B9C5FD5);
            D_00208910 = (A *)resolved_sound;
        }
    if (!D_00208914)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0x4DABDBB6);
            D_00208914 = (A *)resolved_sound;
        }
    if (!D_00208918)
        {
            struct GDE_Sound *resolved_sound = func_12D068(0xB84BF700);
            D_00208918 = (A *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_12D068(0xC8DA3575);
        D_00208920[0] = (A *)resolved_sound;
    }
    if (D_00208920[0])
        D_00208920[0]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x23ED8E76);
        D_00208920[1] = (A *)resolved_sound;
    }
    if (D_00208920[1])
        D_00208920[1]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_12D068(0xCC2FE548);
        D_00208920[2] = (A *)resolved_sound;
    }
    if (D_00208920[2])
        D_00208920[2]->scale *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x8569B635);
        D_0020892C = (A *)resolved_sound;
    }
    if (D_0020892C)
        D_0020892C->scale *= 0.7f;
}
