/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include "error.h"
#include "main.h"

/* 06026000 */
u32 error_error_main(void)
{
    error_error_loop();
    return 0;
}

/* 06026018 */
u32 error_error_main_2(void)
{
    error_error_loop();
    return 0;
}

/* 06026030 */
u32 error_kanji_place(u32 a0, u32 a1)
{
    u32 to_ = 0, to2_ = 0;
    u32 t1, t2, t3;
    (to_ = (u32)a0);
    (to2_ = (u32)a1);
    if ((r32s((u32)to_) <= 159))
    {
        if ((r32s((u32)to2_) <= 158))
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)225)));
        }
        else
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)224)));
        }
    }
    else
    {
        if ((r32s((u32)to2_) <= 158))
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)353)));
        }
        else
        {
            w32s((u32)to_, (u32)((s32)((u32)((s32)((u32)r32s((u32)to_) * (u32)2)) - (u32)352)));
        }
    }
    if ((r32s((u32)to2_) <= 126))
    {
        (t1 = (u32)to2_, w32s(t1, (u32)((s32)((u32)r32s(t1) - (u32)31))));
    }
    else
    {
        if ((r32s((u32)to2_) <= 158))
        {
            (t2 = (u32)to2_, w32s(t2, (u32)((s32)((u32)r32s(t2) - (u32)32))));
        }
        else
        {
            (t3 = (u32)to2_, w32s(t3, (u32)((s32)((u32)r32s(t3) - (u32)126))));
        }
    }
    return 0;
}

/* 060260A0 */
u32 error_draw_kanji(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 8u;
    u32 character_ = 0, to_ = 0, line_ = 0, p_ = 0, code_ = 0;
    s32 x_ = 0, y_ = 0, mask_ = 0, pixel_ = 0;
    u8 high_ = 0, low_ = 0;
    u32 t1, t2, t3, t4, t5;
    (character_ = (u32)a0);
    (to_ = (u32)a1);
    (high_ = r8u((u32)(t2 = (u32)character_, (character_ = ((u32)character_ + 1u)), (u32)t2)));
    (low_ = r8u((u32)character_));
    (code_ = (u32)(((s32)((u32)high_ << 8)) | low_));
    w32s((fp + 0u), (u32)((u32)code_ >> 8));
    w32s((fp + 4u), (u32)(((u32)code_) - ((u32)((s32)((u32)r32s((fp + 0u)) << 8)))));
    error_kanji_place((u32)(fp + 0u), (u32)(fp + 4u));
    (line_ = (u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)((s32)((u32)r32s((fp + 0u)) - (u32)33)) * (u32)94)) + (u32)((s32)((u32)r32s((fp + 4u)) - (u32)33)))) * (u32)32)) + (u32)2097152)));
    for ((y_ = 0); (y_ <= 15); (t3 = (u32)y_, (y_ = (s32)((u32)y_ + (u32)1)), (s32)t3))
    {
        (mask_ = 32768);
        for ((x_ = 0); (x_ <= 15); (t4 = (u32)x_, (x_ = (s32)((u32)x_ + (u32)1)), (s32)t4))
        {
            (p_ = ((u32)((u32)((u32)((u32)to_ + (u32)((x_ % 8) >> 1)) + (u32)((s32)((u32)(x_ & 65528) * (u32)4))) + (u32)((s32)((u32)(y_ % 8) * (u32)4))) + (u32)((s32)((u32)(y_ & 65528) * (u32)8))));
            if ((r16u((u32)line_) & mask_))
            {
                if ((!((x_ % 8) & 1)))
                {
                    (pixel_ = 16);
                }
                else
                {
                    w8s((u32)p_, (u32)(pixel_ | 1));
                }
            }
            else
            {
                if ((!((x_ % 8) & 1)))
                {
                    (pixel_ = 0);
                }
                else
                {
                    w8s((u32)p_, (u32)pixel_);
                }
            }
            (mask_ = (mask_ >> 1));
        }
        (t5 = (u32)line_, (line_ = ((u32)line_ + 2u)), (u32)t5);
    }
    guest_sp = fp + 8u;
    return 0;
}

/* 060261D0 */
u32 error_draw_kanji_text(u32 a0, u32 a1)
{
    u32 to_ = 0;
    s32 value_ = 0, result_ = 0;
    u32 t1;
    (to_ = (u32)a0);
    (value_ = (s32)a1);
    (result_ = 0);
    while (r8u((u32)to_))
    {
        error_draw_kanji((u32)to_, (u32)value_);
        (value_ = (s32)((u32)value_ + (u32)128));
        (to_ = ((u32)to_ + 2u));
        (t1 = (u32)result_, (result_ = (s32)((u32)result_ + (u32)1)), (s32)t1);
    }
    return (u32)result_;
    return 0;
}

/* 06026220 */
u32 error_put_kanji(u32 a0, u32 a1)
{
    u16 number_ = 0, value_ = 0;
    u32 where_ = 0;
    (number_ = (u16)a0);
    (where_ = (u32)a1);
    (value_ = (u16)((s32)((u32)number_ * (u32)4)));
    w16s((u32)where_, (u32)value_);
    w16s((u32)((u32)where_ + 2u), (u32)((s32)((u32)value_ + (u32)1)));
    w16s((u32)((u32)where_ + 128u), (u32)((s32)((u32)value_ + (u32)2)));
    w16s((u32)((u32)where_ + 130u), (u32)((s32)((u32)value_ + (u32)3)));
    return 0;
}

/* 0602624C */
u32 error_init_error_screen(void)
{
    u32 colors_ = 0, map_ = 0;
    s16 i_ = 0, character_ = 0, x_ = 0, y_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    library(0x0601D10Eu, (0));
    slSynch();
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)0x25E00000u), (u32)((u32)0), (u32)((u32)49152));
    library(0x0601D5E8u, (4), (u32)((u32)635494400), (u32)((u32)635494400), (u32)((u32)635494400), (u32)((u32)635494400));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D4E0u, (2), (u32)((u32)16), (u32)((u32)0));
    library(0x0601D530u, (3), (u32)((u32)635568128), (u32)((u32)256), (u32)((u32)49152));
    library(0x06026BA0u, (4), (u32)((u32)635691008), (u32)((u32)635691008), (u32)((u32)635691008), (u32)((u32)635691008));
    library(0x06026C54u, (1), (u32)((u32)0));
    w16s(0x060FFCE2u, (u32)0);
    w16s(0x060FFD90u, (u32)w16s(0x060FFD92u, (u32)0));
    w16s(0x060FFDACu, (u32)0);
    w16s(0x060FFDD0u, (u32)0);
    w32s(0x060FFD30u, (u32)w32s(0x060FFD34u, (u32)w32s(0x060FFD40u, (u32)w32s(0x060FFD44u, (u32)0))));
    w16s(0x060FFD50u, (u32)w16s(0x060FFD52u, (u32)w16s(0x060FFD54u, (u32)w16s(0x060FFD56u, (u32)0))));
    library(0x0601D0FCu, (1), (u32)((u32)2));
    library(0x0601E524u, (3), (u32)((u32)(-64)), (u32)((u32)(-64)), (u32)((u32)(-64)));
    library(0x06026C60u, (1), (u32)((u32)0));
    library(0x06026C68u, (2), (u32)((u32)1), (u32)((u32)5));
    library(0x06026C68u, (2), (u32)((u32)0), (u32)((u32)4));
    (colors_ = 0x25E0DFE0u);
    for ((i_ = 0); (i_ <= 31); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        w8s((u32)(t2 = (u32)colors_, (colors_ = ((u32)colors_ + 1u)), (u32)t2), (u32)0);
    }
    (map_ = 0x25E0E000u);
    for ((i_ = 0); (i_ <= 4095); (t3 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t3))
    {
        w16u((u32)(t4 = (u32)map_, (map_ = ((u32)map_ + 2u)), (u32)t4), (u32)1791);
    }
    (map_ = (u32)0x25F00000u);
    w16u((u32)(t5 = (u32)map_, (map_ = ((u32)map_ + 2u)), (u32)t5), (u32)0);
    w16u((u32)(t6 = (u32)map_, (map_ = ((u32)map_ + 2u)), (u32)t6), (u32)65535);
    (character_ = 0);
    w16s(0x06026CA0u, (u32)((s32)error_draw_kanji_text((u32)r32s((u32)((u32)0x06026C80u + (u32)r16s(0x06022518u) * 4u)), (u32)0x25E00000u)));
    (x_ = 0);
    (y_ = 0);
    for ((i_ = 0); (i_ < r16s(0x06026CA0u)); (t7 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t7))
    {
        (t9 = (u32)((u16)(t8 = (u32)character_, (character_ = (s16)((s32)((u32)character_ + (u32)1))), (s16)t8)), t10 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)((u16)((s32)((u32)x_ + (u32)4)))), (u32)((u32)((u16)((s32)((u32)y_ + (u32)4)))))), error_put_kanji((u32)((u16)t9), (u32)((s32)t10)));
        (x_ = (s16)((s32)((u32)x_ + (u32)2)));
        if ((x_ > 31))
        {
            (x_ = 0);
            (y_ = (s16)((s32)((u32)y_ + (u32)2)));
        }
    }
    library(0x0601D0F0u, (2), (u32)((u32)635961342), (u32)((u32)32768));
    (s32)library(0x0601CB68u, (1), (u32)((u32)1835011));
    slSynch();
    library(0x0601D104u, (0));
    return 0;
}

/* 060264BC */
u32 error_error_loop(void)
{
    s32 last_ = 0, answer_ = 0;
    u16 pad_ = 0, pressed_ = 0;
    (last_ = 0);
    w8s(0x060FFC12u, (u32)1);
    (s32)main_allow_soft_reset((u32)1);
    error_init_error_screen();
    switch (r16s(0x06022518u))
    {
        case 0:
            ;
        case 1:
            for (; ; )
            {
                slSynch();
            }
            break;
            ;
        case 2:
            (answer_ = 0);
            do
            {
                slSynch();
                if ((r8u(0x0601C642u) && (r8u((u32)((u32)r32s(0x0601C63Cu))) == 2)))
                {
                    (pad_ = r16u((u32)((u32)((s32)((u32)r32s(0x0601C63Cu) + (u32)2)))));
                }
                else
                {
                    (pad_ = 0xFFFFu);
                }
                (pressed_ = (u16)((~last_) | pad_));
                if (((~pressed_) & 1024))
                {
                    (answer_ = 1);
                }
                if (((~pressed_) & 256))
                {
                    (answer_ = (-1));
                }
                (last_ = (s32)pad_);
            }
            while ((!answer_));
            if ((answer_ < 0))
            {
                call_at((u32)r32u((u32)((u32)0x0600026Cu)), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
            }
            break;
            ;
        case 3:
            (answer_ = 0);
            do
            {
                slSynch();
                (pad_ = r16u((u32)((u32)((s32)((u32)r32s(0x0601C63Cu) + (u32)2)))));
                (pressed_ = (u16)((~last_) | pad_));
                if (((~pressed_) & 256))
                {
                    (answer_ = 1);
                }
                (last_ = (s32)pad_);
            }
            while ((!answer_));
            break;
            ;
    }
    (s32)main_allow_soft_reset((u32)0);
    return 0;
}
