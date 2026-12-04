#define FRAME_GUARD_WORD D_001B4C24
#define FRAME_FIRST_GUARD_BYTE D_001B4C30
#define FRAME_SECOND_GUARD_BYTE D_001B4C31
#define FRAME_TIMED_UPDATE func_113880
#define FRAME_UPDATE_SECOND func_114F00
#define FRAME_UPDATE_THIRD func_116288
#define FRAME_UPDATE_FOURTH func_1167A0
#define FRAME_UPDATE_FIFTH func_116C00
#define FRAME_UPDATE_SIXTH func_118428
#define FRAME_UPDATE_SEVENTH func_118CA0
#include "multiplayer_frame.h" /* sha256: a5d8ffff7419e8f42ea83d6f33e5fae80c750b970a9c2da2496ab1ce95eb8b71 */

void func_1134D0(float delta_time)
{
    multiplayer_update_frame(delta_time);
}
