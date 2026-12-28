/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include <stdio.h>

u32 missing_slCheckOnScreen(void) { static int said; if (!said++) printf("not in the port yet: slCheckOnScreen\n"); return 0; }  /* stage1, stage2, stage3, stage4, stage5, stage6, stage7 */
u32 missing_slDispSprite(void) { static int said; if (!said++) printf("not in the port yet: slDispSprite\n"); return 0; }  /* ending, ranking, select, stage1, stage2, stage3, stage4, stage5, stage6, stage7, title */
u32 missing_slPutSprite(void) { static int said; if (!said++) printf("not in the port yet: slPutSprite\n"); return 0; }  /* ending, ranking, select, stage1, stage2, stage3, stage4, stage5, stage6, stage7, title */
