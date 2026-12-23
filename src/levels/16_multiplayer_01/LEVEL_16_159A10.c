/* RAC5 role
 * Symbol: func_159A10
 * Name: AdvanceTeamObjectives
 * Kind: descriptive
 * Subsystem: Multiplayer / Objectives
 * Confidence: high
 * Behavior: Advances the objective list of a team. When the test of the
 *   current objective succeeds, a new lead is announced to both players with
 *   another text for each team and stored. After the last objective it ends an
 *   object, stores the winner and shows both players who won, only once. The
 *   shown objective follows one step at a time, and the marker is moved to its
 *   position with its width and kind.
 * Evidence: The update of LevelMP01Controller calls it with one of two lists
 *   of 0xEC bytes. func_0A7F48 shows a hint text, func_115350 returns a team
 *   name, func_112CE8 returns a player and func_164190 places the marker. What
 *   the single objectives are is defined by the callbacks in the list.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x159A10; one complete USA placement
 */

/* LEVEL_16.REL:0x159A10 */
typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef int (*StepTest)(Object *object, int team);

typedef struct {
    Object *object;
    Vec3 position;
    float width;
    int kind;
    StepTest done;
} Step;

typedef struct {
    Step steps[8];
    unsigned int current;
    unsigned int last;
    unsigned int shown;
} StepList;

struct Object {
    char pad00[0x64];
    int flags;
};

typedef struct {
    char pad00[0xF4];
    int number;
    char padF8[4];
    int team;
} Player;

extern Object *D_001BDC1C;
extern int D_001BDC20;
extern unsigned int D_001BDC24;
extern int D_001BDC28;
extern Vec2 D_001BDC38;
extern unsigned char D_001BDC44;
extern char D_001D4E10[];
extern char D_001D4E20[];
extern char D_001D4E30[];
extern char D_002E5278[];

extern int sprintf(char *out, const char *format, ...);
extern void func_06F940(Object *object, int notify);
extern void func_0A7F48(int index, int previous, int id);
extern void func_0A7FD0(int index, char *name, int flag, int value);
extern char *func_10F330(int id);
extern void *func_112CE8(int index);
extern char *func_115350(int index);
extern void func_115560(int value);
extern void func_164190(Object *object, Vec3 *base, Vec2 *size, int kind, int mask);

#define SHOW_HINT(index, previous, id) do { func_0A7F48((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 68 of 162 words differ */

#define SHOW_TEAM(index, id, team) \
    { \
        char *format = func_10F330(id); \
        sprintf(D_002E5278, format, func_115350(team)); \
        func_0A7FD0((index), D_002E5278, 0, 0x5A); \
    }

void func_159A10(StepList *list, int team, Object *marker)
{
    Step *step = &list->steps[list->current];

    if (step->done != 0 && step->done(step->object, team)) {
        if (list->current > D_001BDC24) {
            if (team != D_001BDC28) {
                int i;

                for (i = 0; i < 2; i++) {
                    if (team != 0) {
                        SHOW_HINT(i, D_001D4E10, 0x66F);
                    } else {
                        SHOW_HINT(i, D_001D4E20, 0x66E);
                    }
                }
                D_001BDC28 = team;
                func_115560(team);
            }
            D_001BDC24 = list->current;
        }
        if (list->current == list->last) {
            if (!D_001BDC44) {
                unsigned int j;

                if (D_001BDC1C != 0) {
                    func_06F940(D_001BDC1C, 1);
                    D_001BDC1C = 0;
                }
                D_001BDC20 = team;
                for (j = 0; j < 2; j++) {
                    Player *player = (Player *)func_112CE8(j);

                    if (player->team == D_001BDC20) {
                        SHOW_HINT(player->number - 1, D_001D4E30, 0x23A);
                    } else {
                        SHOW_TEAM(player->number - 1, 0x23B, D_001BDC20);
                    }
                }
                D_001BDC44 = 1;
            }
            return;
        }
        list->shown = list->current = list->current + 1;
    }
    if (list->shown != list->current) {
        Step *next = &list->steps[list->shown];

        if (next->done != 0 && next->done(next->object, team)) {
            list->shown++;
        }
    }
    step = &list->steps[list->shown];
    if (marker != 0) {
        D_001BDC38.x = step->width;
        func_164190(marker, &step->position, &D_001BDC38, step->kind, 1 << team);
        marker->flags &= ~0x10;
    }
}
