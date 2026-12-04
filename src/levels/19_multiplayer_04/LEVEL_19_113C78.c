#define FRAME_GUARD_WORD D_1B5DA4
#define FRAME_FIRST_GUARD_BYTE D_1B5DB0
#define FRAME_SECOND_GUARD_BYTE D_1B5DB1
#define FRAME_TIMED_UPDATE func_114028
#define FRAME_UPDATE_SECOND func_1156A8
#define FRAME_UPDATE_THIRD func_116A00
#define FRAME_UPDATE_FOURTH func_116F18
#define FRAME_UPDATE_FIFTH func_117360
#define FRAME_UPDATE_SIXTH func_118DD0
#define FRAME_UPDATE_SEVENTH func_119610
#include "multiplayer_frame.h" /* sha256: a5d8ffff7419e8f42ea83d6f33e5fae80c750b970a9c2da2496ab1ce95eb8b71 */

void func_113C78(float delta_time)
{
    multiplayer_update_frame(delta_time);
}
