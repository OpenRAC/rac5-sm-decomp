/* USA LEVEL_19.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_118580.c
   (LEVEL_16.REL 0x118580), placed at 0x118F28..+136. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_16:0x118580 -- finds a record by key, replaces it with the last record and shrinks the count. */
typedef struct {
    unsigned int key;
    int w4;
    int w8;
    int wC;
    int w10;
} Rec;

extern int D_002E0240;
extern Rec D_002E0060[];

void func_118580(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_002E0240; i++) {
        if (D_002E0060[i].key == key) {
            D_002E0240 = D_002E0240 - 1;
            D_002E0060[i] = D_002E0060[D_002E0240];
            return;
        }
    }
}
