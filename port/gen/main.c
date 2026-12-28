/* Made by port/tools/translate.py from match/: change that, not this. */
#include "game.h"
#include "english.h"
#include "main.h"

/* 06004058 */
u32 main_check_soft_reset(void)
{
    if ((((s32)CDC_GetHirqReq()) & 32))
    {
        call_at((u32)r32u(0x0600026Cu), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    }
    if (r8u(0x0601C642u))
    {
        if (((r8u((u32)((u32)r32u(0x0601C63Cu))) == 2) && (!(r16u((u32)((u32)((u32)r32u(0x0601C63Cu) + 2u))) & 3840))))
        {
            w16s(0x060235CCu, (u32)1);
            if (r16s(0x06023540u))
            {
                call_at((u32)r32u(0x0600026Cu), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
            }
        }
    }
    return 0;
}

/* 060040CC */
u32 main_allow_soft_reset(u32 a0)
{
    s32 exits_ = 0;
    (exits_ = (s32)a0);
    w16s(0x06023540u, (u32)exits_);
    w16s(0x060235CCu, (u32)0);
    return 0;
}

/* 060040E8 */
u32 main_soft_reset_asked(void)
{
    return (u32)((s32)r16s(0x060235CCu));
    return 0;
}

/* 060040F8 */
u32 main_install_soft_reset(void)
{
    library(0x0601CB48u, (1), (u32)((u32)0));
    library(0x0601CB48u, (1), (u32)((u32)0x06004058u));
    return 0;
}

/* 06004120 */
u32 main_install_vblank(void)
{
    library(0x0601CB58u, (1), (u32)((u32)0));
    library(0x0601CB58u, (1), (u32)((u32)0x060087D8u));
    return 0;
}

/* 06004148 */
u32 main_show_loading_screen(u32 a0)
{
    const u32 fp = guest_sp -= 8u;
    s32 page_ = 0;
    u32 font_ = 0, map_ = 0, p_ = 0;
    s16 first_ = 0, i_ = 0;
    u32 t1, t2, t3;
    (page_ = (s32)a0);
    zero(fp + 0u, 6u);
    w16s((fp + 0u), (u32)0);
    w16s((fp + 2u), (u32)0);
    w16s((fp + 4u), (u32)0);
    (font_ = 0x25E00000u);
    (page_ = (page_ & 31));
    (font_ = ((u32)font_ + (u32)((s32)((u32)page_ * (u32)16384))));
    (first_ = (s16)((page_ & 1) ? 512 : 0));
    (map_ = ((u32)font_ + 8192u));
    (s32)library(0x0601CB68u, (1), (u32)((u32)0));
    library(0x0601D038u, (1), (u32)((u32)0));
    (s32)slDynamicFrame((u32)1);
    library(0x0601D0F0u, (2), (u32)((u32)((u32)font_ + 8176u)), (u32)((u32)0));
    library(0x0601D0FCu, (1), (u32)((u32)0));
    library(0x0601D10Eu, (0));
    slSynch();
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)font_), (u32)((u32)0), (u32)((u32)32768));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D5E8u, (4), (u32)((u32)map_), (u32)((u32)map_), (u32)((u32)map_), (u32)((u32)map_));
    library(0x0601D698u, (2), (u32)((u32)0), (u32)((u32)0));
    w16u((u32)((u32)0x060B8000u), (u32)first_);
    library(0x0601D6CCu, (4), (u32)((u32)0x060B8000u), (u32)((u32)0x060B8002u), (u32)((u32)3072), (u32)((u32)7));
    library(0x0601D6CCu, (4), (u32)((u32)0x06024C00u), (u32)((u32)0x060B8C00u), (u32)((u32)1024), (u32)((u32)7));
    library(0x0601D76Cu, (0));
    (p_ = 0x060B8C00u);
    for ((i_ = 0); (i_ < 512); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        (t3 = (u32)(t2 = (u32)p_, (p_ = ((u32)p_ + 2u)), (u32)t2), w16u(t3, (u32)((s32)((u32)r16u(t3) + (u32)first_))));
    }
    library(0x0601D6CCu, (4), (u32)((u32)0x06025000u), (u32)((u32)font_), (u32)((u32)4096), (u32)((u32)7));
    library(0x0601D6CCu, (4), (u32)((u32)0x06025FE0u), (u32)((u32)0x25F00000u), (u32)((u32)32), (u32)((u32)7));
    library(0x0601D6CCu, (4), (u32)((u32)0x060B8000u), (u32)((u32)map_), (u32)((u32)4096), (u32)((u32)7));
    library(0x0601D76Cu, (0));
    w16s(0x060FFD90u, (u32)0);
    w16s(0x060FFD92u, (u32)0);
    (s32)library(0x0601CB68u, (1), (u32)((u32)1));
    slSynch();
    library(0x0601D104u, (0));
    slSynch();
    guest_sp = fp + 8u;
    return 0;
}

/* 060042EC */
u32 main_file_error(u32 a0, u32 a1)
{
    u32 object_ = 0;
    s32 error_ = 0;
    (object_ = (u32)a0);
    (error_ = (s32)a1);
    if ((error_ == (-23)))
    {
        call_at((u32)r32u(0x0600026Cu), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    }
    return 0;
}

/* 0600431C */
u32 main_init_files(void)
{
    u32 t1, t2;
    w32s(0x060235F0u, (u32)1);
    w32u(0x060235F8u, (u32)0x06022090u);
    w32s(0x060235F4u, (u32)48);
    if ((((s32)GFS_Init((u32)4, (u32)0x06022520u, (u32)0x060235F0u)) < 0))
    {
        (t1 = (u32)0x0600430Cu, t2 = (u32)((s32)library(0x0601D796u, (2), (u32)((u32)9), (u32)((u32)3))), library(0x0601D7CCu, (2), (u32)((u32)((u32)t1)), (u32)((u32)((s32)t2))));
        return 0u;
    }
    GFS_SetErrFunc((u32)0x060042ECu, (u32)0);
    w32u(0x06023530u, (u32)0);
    w32s(0x060235ECu, (u32)0);
    w32s(0x060235D4u, (u32)0);
    w32s(0x0602353Cu, (u32)0);
    w16s(0x0602343Cu, (u32)w16s(0x06023616u, (u32)0));
    return 0;
}

/* 060043B8 */
u32 main_set_cd_buffer(u32 a0, u32 a1, u32 a2)
{
    u32 gfs_ = 0;
    s32 read_ = 0, trans_ = 0;
    (gfs_ = (u32)a0);
    (read_ = (s32)a1);
    (trans_ = (s32)a2);
    (s32)GFS_SetTmode((u32)gfs_, (u32)1);
    (s32)GFS_SetReadPara((u32)gfs_, (u32)(read_ / 2048));
    (s32)GFS_SetTransPara((u32)gfs_, (u32)(trans_ / 2048));
    return 0;
}

/* 06004420 */
u32 main_set_cd_buffer_dma(u32 a0, u32 a1, u32 a2)
{
    u32 gfs_ = 0;
    s32 read_ = 0, trans_ = 0;
    (gfs_ = (u32)a0);
    (read_ = (s32)a1);
    (trans_ = (s32)a2);
    (s32)GFS_SetTmode((u32)gfs_, (u32)3);
    (s32)GFS_SetReadPara((u32)gfs_, (u32)(read_ / 2048));
    (s32)GFS_SetTransPara((u32)gfs_, (u32)(trans_ / 2048));
    return 0;
}

/* 06004488 */
u32 main_open_file(u32 a0)
{
    u32 name_ = 0, gfs_ = 0;
    (name_ = (u32)a0);
    do
    {
        (gfs_ = (u32)GFS_Open((u32)((s32)GFS_NameToId((u32)name_))));
    }
    while ((((u32)gfs_) == ((u32)0)));
    (s32)GFS_SetGmode((u32)gfs_, (u32)0);
    return (u32)gfs_;
    return 0;
}

/* 060044D0 */
u32 main_close_file(u32 a0)
{
    const u32 fp = guest_sp -= 8u;
    u32 gfs_ = 0;
    (gfs_ = (u32)a0);
    if (gfs_)
    {
        while ((((s32)GFS_NwStop((u32)gfs_)) < 0))
        {
            ;
        }
        do
        {
            (s32)GFS_NwExecOne((u32)gfs_);
            GFS_NwGetStat((u32)gfs_, (u32)(fp + 0u), (u32)(fp + 4u));
        }
        while (r32s((fp + 0u)));
        GFS_Close((u32)gfs_);
    }
    { return guest_sp = fp + 8u, 0u; }
    guest_sp = fp + 8u;
    return 0;
}

/* 06004530 */
u32 main_load_file(u32 a0, u32 a1)
{
    u32 name_ = 0, to_ = 0;
    u32 t1, t2;
    (name_ = (u32)a0);
    (to_ = (u32)a1);
    while ((((s32)(t1 = (u32)((s32)GFS_NameToId((u32)name_)), t2 = (u32)to_, GFS_Load((u32)((s32)t1), (u32)0, (u32)((u32)t2), (u32)(-1)))) < 0))
    {
        ;
    }
    return 0;
}

/* 06004570 */
u32 main_read_section(u32 a0, u32 a1)
{
    u32 gfs_ = 0, s_ = 0;
    (gfs_ = (u32)a0);
    (s_ = (u32)a1);
    while ((((s32)GFS_Seek((u32)gfs_, (u32)r32s((u32)s_), (u32)0)) < 0))
    {
        ;
    }
    while ((((s32)GFS_Fread((u32)gfs_, (u32)r32s(((u32)s_ + 4u)), (u32)r32u(((u32)s_ + 8u)), (u32)((s32)((u32)r32s(((u32)s_ + 4u)) * (u32)2048)))) < 0))
    {
        ;
    }
    return (u32)0;
    return 0;
}

/* 060045C0 */
u32 main_read_next_section(u32 a0, u32 a1)
{
    u32 gfs_ = 0, s_ = 0;
    (gfs_ = (u32)a0);
    (s_ = (u32)a1);
    while ((((s32)GFS_Fread((u32)gfs_, (u32)r32s(((u32)s_ + 4u)), (u32)r32u(((u32)s_ + 8u)), (u32)((s32)((u32)r32s(((u32)s_ + 4u)) * (u32)2048)))) < 0))
    {
        ;
    }
    return (u32)0;
    return 0;
}

/* 06004600 */
u32 main_load_overlay(u32 a0, u32 a1)
{
    u32 name_ = 0, p_ = 0;
    s8 count_ = 0;
    s32 i_ = 0, n_ = 0, sectors_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12;
    (name_ = (u32)a0);
    (count_ = (s8)a1);
    while ((((u32)w32u(0x06023530u, (u32)((u32)main_open_file((u32)name_)))) == ((u32)0)))
    {
        slSynch();
    }
    main_set_cd_buffer((u32)r32u(0x06023530u), (u32)1048576, (u32)1048576);
    while ((((s32)GFS_Fread((u32)r32u(0x06023530u), (u32)1, (u32)0x060B8000u, (u32)((s32)((u32)2 * (u32)2048)))) < 0))
    {
        ;
    }
    (sectors_ = 0);
    (n_ = 0);
    (p_ = 0x060B8000u);
    while ((r32s((u32)p_) > 0))
    {
        (t3 = (u32)r32s((u32)(t2 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t2)), w32s((u32)((u32)0x06023640u + (u32)n_ * 16u), t3));
        (t6 = (u32)r32s((u32)(t5 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t5)), w32s(((u32)((u32)0x06023640u + (u32)n_ * 16u) + 4u), t6));
        (t9 = (u32)((u32)r32s((u32)(t8 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t8))), w32u(((u32)((u32)0x06023640u + (u32)n_ * 16u) + 8u), t9));
        (sectors_ = (s32)((u32)sectors_ + (u32)r32s(((u32)((u32)0x06023640u + (u32)n_ * 16u) + 4u))));
        (t10 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t10);
        (t11 = (u32)n_, (n_ = (s32)((u32)n_ + (u32)1)), (s32)t11);
    }
    if ((count_ >= 0))
    {
        while ((((s32)GFS_Seek((u32)r32u(0x06023530u), (u32)1, (u32)0)) < 0))
        {
            ;
        }
        while ((((s32)GFS_NwCdRead((u32)r32u(0x06023530u), (u32)((s32)((u32)sectors_ + (u32)1)))) < 0))
        {
            ;
        }
        if (((count_ != 0) && (n_ > count_)))
        {
            (n_ = (s32)count_);
        }
        for ((i_ = 0); (i_ < n_); (t12 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t12))
        {
            (s32)main_read_next_section((u32)r32u(0x06023530u), (u32)((u32)((u32)0x06023640u + (u32)i_ * 16u)));
            slSynch();
        }
        w32u(0x06023530u, (u32)((u32)main_close_file((u32)r32u(0x06023530u))));
        slSynch();
    }
    return 0;
}

/* 06004724 */
u32 main_read_section_again(u32 a0)
{
    u8 i_ = 0;
    (i_ = (u8)a0);
    if (r32u(0x06023530u))
    {
        (s32)main_read_section((u32)r32u(0x06023530u), (u32)((u32)((u32)0x06023640u + (u32)i_ * 16u)));
    }
    return 0;
}

/* 06004754 */
u32 main_section_load_start(u32 a0)
{
    u32 s_ = 0;
    (s_ = (u32)a0);
    if (((r16s(0x06023F3Au) || r16s(0x06023F12u)) || r16s(0x0602343Cu)))
    {
        return (u32)(-1);
    }
    if (r32u(0x06023530u))
    {
        w32u(0x06022514u, (u32)r32u(((u32)s_ + 8u)));
        w32s(0x06023568u, (u32)((s32)((u32)r32s(((u32)s_ + 4u)) * (u32)2048)));
        while ((((s32)GFS_Seek((u32)r32u(0x06023530u), (u32)r32s((u32)s_), (u32)0)) < 0))
        {
            ;
        }
        while ((((s32)GFS_NwCdRead((u32)r32u(0x06023530u), (u32)((s32)((u32)r32s(((u32)s_ + 4u)) + (u32)4)))) < 0))
        {
            ;
        }
        while ((s32)GFS_NwFread((u32)r32u(0x06023530u), (u32)8, 0x260BA000u, (u32)((s32)((u32)8 * (u32)2048))))
        {
            ;
        }
        w16s(0x0602343Cu, (u32)1);
    }
    return (u32)0;
    return 0;
}

/* 06004814 */
u32 main_section_load(u32 a0)
{
    s32 i_ = 0;
    (i_ = (s32)a0);
    return (u32)((s32)main_section_load_start((u32)((u32)((u32)0x06023640u + (u32)i_ * 16u))));
    return 0;
}

/* 06004838 */
u32 main_section_load_later(u32 a0)
{
    s32 i_ = 0;
    (i_ = (s32)a0);
    if (((r16s(0x06023616u) || r16s(0x06023F3Au)) || r16s(0x06023F12u)))
    {
        return (u32)(-1);
    }
    w16s(0x06023616u, (u32)((s32)((u32)i_ + (u32)1)));
    return (u32)0;
    return 0;
}

/* 06004874 */
u32 main_section_load_task(void)
{
    const u32 fp = guest_sp -= 8u;
    u32 t1, t2;
    if ((r32u(0x06023530u) && r16s(0x0602343Cu)))
    {
        (s32)GFS_NwExecOne((u32)r32u(0x06023530u));
        GFS_NwGetStat((u32)r32u(0x06023530u), (u32)(fp + 0u), (u32)(fp + 4u));
        if ((r32s((fp + 0u)) == 0))
        {
            w32s((fp + 0u), (u32)1);
            w32s((fp + 4u), (u32)r32s(0x06023568u));
        }
        if ((r32s((fp + 0u)) == 1))
        {
            w32s((fp + 0u), (u32)((s32)((u32)8 * (u32)2048)));
            if ((r32s((fp + 0u)) > r32s(0x06023568u)))
            {
                w32s((fp + 0u), (u32)r32s(0x06023568u));
            }
            if ((r32s((fp + 4u)) >= r32s((fp + 0u))))
            {
                library(0x0601D7E8u, (3), (u32)(0x260BA000u), (u32)((u32)r32u(0x06022514u)), (u32)((u32)r32s((fp + 0u))));
                (t1 = 0x06023568u, w32s(t1, (u32)((s32)((u32)r32s(t1) - (u32)r32s((fp + 0u))))));
                (t2 = 0x06022514u, w32u(t2, (u32)((u32)r32u(t2) + (u32)r32s((fp + 0u)))));
                if ((r32s(0x06023568u) > 0))
                {
                    while ((s32)GFS_NwFread((u32)r32u(0x06023530u), (u32)8, 0x260BA000u, (u32)((s32)((u32)8 * (u32)2048))))
                    {
                        ;
                    }
                }
                else
                {
                    (s32)GFS_NwStop((u32)r32u(0x06023530u));
                    w16s(0x0602343Cu, (u32)0);
                }
                library(0x0601D76Cu, (0));
            }
        }
    }
    if (((r16s(0x0602343Cu) == 0) && r16s(0x06023616u)))
    {
        if ((((s32)main_section_load_start((u32)((u32)((u32)0x06023630u + (u32)r16s(0x06023616u) * 16u)))) == 0))
        {
            w16s(0x06023616u, (u32)0);
        }
    }
    { const u32 result = (u32)((s32)r16s(0x0602343Cu)); guest_sp = fp + 8u; return result; }
    guest_sp = fp + 8u;
    return 0;
}

/* 06004988 */
u32 main_load_stage(void)
{
    const u32 fp = guest_sp -= 32u;
    s32 i_ = 0, sectors_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12;
    w32s((u32)((u32)(fp + 0u)), (u32)0);
    w32s((u32)((u32)(fp + 0u) + 4u), (u32)1);
    w32s((u32)((u32)(fp + 0u) + 8u), (u32)2);
    w32s((u32)((u32)(fp + 0u) + 12u), (u32)3);
    w32s((u32)((u32)(fp + 0u) + 16u), (u32)4);
    w32s((u32)((u32)(fp + 0u) + 20u), (u32)5);
    w32s((u32)((u32)(fp + 0u) + 24u), (u32)6);
    main_show_loading_screen((u32)31);
    while ((((u32)w32u(0x06023530u, (u32)((u32)main_open_file((u32)((u32)((u32)0x060219A0u + (u32)r16s(0x06022512u) * 16u)))))) == ((u32)0)))
    {
        slSynch();
    }
    main_set_cd_buffer((u32)r32u(0x06023530u), (u32)1048576, (u32)1048576);
    while ((((s32)GFS_Fread((u32)r32u(0x06023530u), (u32)1, (u32)0x060B8000u, (u32)((s32)((u32)2 * (u32)2048)))) < 0))
    {
        ;
    }
    (sectors_ = 0);
    (i_ = 0);
    (p_ = 0x060B8000u);
    while ((r32s((u32)p_) > 0))
    {
        (t3 = (u32)r32s((u32)(t2 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t2)), w32s((u32)((u32)0x06023640u + (u32)i_ * 16u), t3));
        (t6 = (u32)r32s((u32)(t5 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t5)), w32s(((u32)((u32)0x06023640u + (u32)i_ * 16u) + 4u), t6));
        (t9 = (u32)((u32)r32s((u32)(t8 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t8))), w32u(((u32)((u32)0x06023640u + (u32)i_ * 16u) + 8u), t9));
        (sectors_ = (s32)((u32)sectors_ + (u32)r32s(((u32)((u32)0x06023640u + (u32)i_ * 16u) + 4u))));
        (t10 = (u32)p_, (p_ = ((u32)p_ + 4u)), (u32)t10);
        (t11 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t11);
    }
    while ((((s32)GFS_Seek((u32)r32u(0x06023530u), (u32)1, (u32)0)) < 0))
    {
        ;
    }
    while ((((s32)GFS_NwCdRead((u32)r32u(0x06023530u), (u32)((s32)((u32)sectors_ + (u32)1)))) < 0))
    {
        ;
    }
    for ((i_ = 0); (i_ < 7); (t12 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t12))
    {
        (s32)main_read_next_section((u32)r32u(0x06023530u), (u32)((u32)((u32)0x06023640u + (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 4u)) * 16u)));
        slSynch();
    }
    (s32)GFS_NwStop((u32)r32u(0x06023530u));
    slSynch();
    w16s(0x0602343Cu, (u32)w16s(0x06023616u, (u32)0));
    guest_sp = fp + 32u;
    return 0;
}

/* 06004AE0 */
u32 main_close_stage(void)
{
    w32u(0x06023530u, (u32)((u32)main_close_file((u32)r32u(0x06023530u))));
    w16s(0x0602343Cu, (u32)w16s(0x06023616u, (u32)0));
    return 0;
}

/* 06004B30 */
u32 main_load_fonts(void)
{
    const u32 fp = guest_sp -= 64u;
    s32 i_ = 0;
    u32 t1;
    zero(fp + 0u, 64u);
    w8u(fp + 0u, 74u);
    w8u(fp + 1u, 80u);
    w8u(fp + 2u, 65u);
    w8u(fp + 3u, 84u);
    w8u(fp + 4u, 46u);
    w8u(fp + 5u, 66u);
    w8u(fp + 6u, 73u);
    w8u(fp + 7u, 78u);
    w32u((fp + 24u), 0x2C0000u);
    w32s((fp + 28u), (u32)262144);
    w8u(fp + 32u, 75u);
    w8u(fp + 33u, 65u);
    w8u(fp + 34u, 78u);
    w8u(fp + 35u, 74u);
    w8u(fp + 36u, 73u);
    w8u(fp + 37u, 46u);
    w8u(fp + 38u, 70u);
    w8u(fp + 39u, 79u);
    w8u(fp + 40u, 78u);
    w32u((fp + 56u), 0x200000u);
    w32s((fp + 60u), (u32)262144);
    for ((i_ = 0); (i_ < 2); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        main_load_file((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 32u)), (u32)r32u(((u32)((u32)(fp + 0u) + (u32)i_ * 32u) + 24u)));
    }
    guest_sp = fp + 64u;
    return 0;
}

/* 06004C34 */
u32 main_read_pad(void)
{
    w16u(0x06023600u, (u32)r16u(0x06021E70u));
    if ((r8u(0x0601C642u) && (r8u((u32)((u32)r32u(0x0601C63Cu))) == 2)))
    {
        w16u(0x06021E70u, (u32)r16u((u32)((u32)((u32)r32u(0x0601C63Cu) + 2u))));
    }
    else
    {
        w16u(0x06021E70u, (u32)65535);
    }
    w16u(0x060234FCu, (u32)(r16u(0x06021E70u) | (~r16u(0x06023600u))));
    w16u(0x060235CEu, (u32)r16u(0x06021E70u));
    w16u(0x06023536u, (u32)r16u(0x060234FCu));
    return 0;
}

/* 06004CA0 */
u32 main_random(void)
{
    s32 x_ = 0, r_ = 0;
    u32 t1;
    (x_ = (s32)((u32)((s32)((u32)r32s(0x06023564u) * (u32)1103515245)) + (u32)12345));
    w32s(0x06023564u, (u32)x_);
    (r_ = (s32)((u32)((u32)x_) >> 16));
    if ((((s16)x_) < 0))
    {
        (t1 = (u32)r_, (r_ = (s32)((u32)r_ + (u32)1)), (s32)t1);
    }
    return (u32)r_;
    return 0;
}

/* 06004CD0 */
u32 main_set_buttons(u32 a0)
{
    if (english)
        return english_set_buttons(a0);
    const u32 fp = guest_sp -= 80u;
    u16 layout_ = 0;
    u32 p_ = 0;
    (layout_ = (u16)a0);
    zero(fp + 0u, 64u);
    w16u((fp + 0u), (u32)16384);
    w16u((fp + 2u), (u32)32768);
    w16u((fp + 4u), (u32)8);
    w16u((fp + 6u), (u32)128);
    w16u((fp + 8u), (u32)8);
    w16u((fp + 10u), (u32)128);
    w16u((fp + 12u), (u32)16384);
    w16u((fp + 14u), (u32)32768);
    w16u((fp + 16u), (u32)16384);
    w16u((fp + 18u), (u32)32768);
    w16u((fp + 20u), (u32)8);
    w16u((fp + 22u), (u32)128);
    w16u((fp + 24u), (u32)16384);
    w16u((fp + 26u), (u32)32768);
    w16u((fp + 28u), (u32)8);
    w16u((fp + 30u), (u32)128);
    w16u((fp + 32u), (u32)8);
    w16u((fp + 34u), (u32)128);
    w16u((fp + 36u), (u32)16384);
    w16u((fp + 38u), (u32)32768);
    w16u((fp + 40u), (u32)16384);
    w16u((fp + 42u), (u32)32768);
    w16u((fp + 44u), (u32)8);
    w16u((fp + 46u), (u32)128);
    w16u((fp + 48u), (u32)8);
    w16u((fp + 50u), (u32)128);
    w16u((fp + 52u), (u32)16384);
    w16u((fp + 54u), (u32)32768);
    w16u((fp + 56u), (u32)8);
    w16u((fp + 58u), (u32)128);
    w16u((fp + 60u), (u32)16384);
    w16u((fp + 62u), (u32)32768);
    w16u((u32)((u32)(fp + 64u)), (u32)1024);
    w16u((u32)((u32)(fp + 64u) + 2u), (u32)256);
    w16u((u32)((u32)(fp + 64u) + 4u), (u32)512);
    w16u((u32)((u32)(fp + 64u) + 6u), (u32)64);
    w16u((u32)((u32)(fp + 64u) + 8u), (u32)32);
    w16u((u32)((u32)(fp + 64u) + 10u), (u32)16);
    w16u((u32)((u32)(fp + 64u) + 12u), (u32)4096);
    w16u((u32)((u32)(fp + 64u) + 14u), (u32)8192);
    (p_ = (u32)((u32)(fp + 0u) + (u32)(layout_ & 3) * 16u));
    w16u(0x06023430u, (u32)r16u((u32)p_));
    w16u(0x060235E8u, (u32)r16u(((u32)p_ + 2u)));
    w16u(0x0602363Au, (u32)r16u(((u32)p_ + 4u)));
    w16u(0x06023634u, (u32)r16u(((u32)p_ + 6u)));
    w16u(0x06023432u, (u32)r16u(((u32)p_ + 8u)));
    w16u(0x0602356Eu, (u32)r16u(((u32)p_ + 10u)));
    w16u(0x0602356Cu, (u32)r16u(((u32)p_ + 12u)));
    w16u(0x06023526u, (u32)r16u(((u32)p_ + 14u)));
    w16u(0x06023570u, (u32)r16u((u32)((u32)(fp + 64u))));
    w16u(0x0602343Au, (u32)r16u((u32)((u32)(fp + 64u) + 2u)));
    w16u(0x060235FEu, (u32)r16u((u32)((u32)(fp + 64u) + 4u)));
    w16u(0x06023446u, (u32)r16u((u32)((u32)(fp + 64u) + 6u)));
    w16u(0x06023636u, (u32)r16u((u32)((u32)(fp + 64u) + 8u)));
    w16u(0x06023448u, (u32)r16u((u32)((u32)(fp + 64u) + 10u)));
    w16u(0x060235FCu, (u32)w16u(0x06023534u, (u32)r16u((u32)((u32)(fp + 64u) + 12u))));
    w16u(0x06023630u, (u32)w16u(0x06023560u, (u32)r16u((u32)((u32)(fp + 64u) + 14u))));
    guest_sp = fp + 80u;
    return 0;
}

/* 06004E5C */
u32 main_run_overlay(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)
{
    const u32 fp = guest_sp -= 24u;
    u32 name_ = 0;
    u8 count_ = 0;
    s8 map_ = 0;
    s32 unused_ = 0;
    s16 page_ = 0;
    (name_ = (u32)a0);
    (count_ = (u8)a1);
    (map_ = (s8)a2);
    (unused_ = (s32)a3);
    (page_ = (s16)a4);
    w32s((u32)((u32)(fp + 0u)), (u32)(-255));
    w32s((u32)((u32)(fp + 0u) + 4u), (u32)(-255));
    w32s((u32)((u32)(fp + 0u) + 8u), (u32)(-255));
    w32s((u32)((u32)(fp + 12u)), (u32)0);
    w32s((u32)((u32)(fp + 12u) + 4u), (u32)0);
    w32s((u32)((u32)(fp + 12u) + 8u), (u32)0);
    library(0x0601D86Cu, (1), (u32)((u32)3));
    if ((page_ >= 0))
    {
        main_show_loading_screen((u32)page_);
    }
    (s32)main_sound_reset_requests();
    if ((map_ >= 0))
    {
        (s32)main_sound_set_map((u32)map_);
    }
    (s32)SND_SetTlVl((u32)15);
    main_load_overlay((u32)name_, (u32)count_);
    if ((map_ >= 0))
    {
        (s32)main_sound_mark_maps_loaded();
    }
    slSynch();
    main_allow_soft_reset((u32)0);
    call_at(0x06026000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    slSynch();
    library(0x0601D86Cu, (1), (u32)((u32)3));
    library(0x0601D10Eu, (0));
    slSynch();
    guest_sp = fp + 24u;
    return 0;
}

/* 06004F9C */
u32 main_reset_rankings(void)
{
    const u32 fp = guest_sp -= 120u;
    s32 i_ = 0;
    u32 t1;
    zero(fp + 0u, 120u);
    w32s((fp + 0u), (u32)5000);
    w8u((fp + 4u), (u32)0);
    w8u((fp + 5u), (u32)0);
    w8u(fp + 6u, 65u);
    w8u(fp + 7u, 90u);
    w8u(fp + 8u, 101u);
    w32s((fp + 12u), (u32)4500);
    w8u((fp + 16u), (u32)0);
    w8u((fp + 17u), (u32)1);
    w8u(fp + 18u, 65u);
    w8u(fp + 19u, 77u);
    w8u(fp + 20u, 73u);
    w32s((fp + 24u), (u32)4000);
    w8u((fp + 28u), (u32)0);
    w8u((fp + 29u), (u32)2);
    w8u(fp + 30u, 73u);
    w8u(fp + 31u, 78u);
    w8u(fp + 32u, 75u);
    w32s((fp + 36u), (u32)3500);
    w8u((fp + 40u), (u32)0);
    w8u((fp + 41u), (u32)3);
    w8u(fp + 42u, 79u);
    w8u(fp + 43u, 72u);
    w8u(fp + 44u, 75u);
    w32s((fp + 48u), (u32)3000);
    w8u((fp + 52u), (u32)0);
    w8u((fp + 53u), (u32)4);
    w8u(fp + 54u, 74u);
    w8u(fp + 55u, 85u);
    w8u(fp + 56u, 78u);
    w32s((fp + 60u), (u32)2500);
    w8u((fp + 64u), (u32)0);
    w8u((fp + 65u), (u32)5);
    w8u(fp + 66u, 76u);
    w8u(fp + 67u, 69u);
    w8u(fp + 68u, 79u);
    w32s((fp + 72u), (u32)2000);
    w8u((fp + 76u), (u32)0);
    w8u((fp + 77u), (u32)6);
    w8u(fp + 78u, 76u);
    w8u(fp + 79u, 73u);
    w8u(fp + 80u, 82u);
    w32s((fp + 84u), (u32)1500);
    w8u((fp + 88u), (u32)0);
    w8u((fp + 89u), (u32)0);
    w8u(fp + 90u, 77u);
    w8u(fp + 91u, 69u);
    w8u(fp + 92u, 84u);
    w32s((fp + 96u), (u32)1000);
    w8u((fp + 100u), (u32)0);
    w8u((fp + 101u), (u32)1);
    w8u(fp + 102u, 78u);
    w8u(fp + 103u, 73u);
    w8u(fp + 104u, 82u);
    w32s((fp + 108u), (u32)500);
    w8u((fp + 112u), (u32)0);
    w8u((fp + 113u), (u32)2);
    w8u(fp + 114u, 67u);
    w8u(fp + 115u, 79u);
    w8u(fp + 116u, 82u);
    for ((i_ = 0); (i_ < 10); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w32s((u32)((u32)0x06021FD0u + (u32)i_ * 12u), (u32)r32s((u32)((u32)(fp + 0u) + (u32)i_ * 12u)));
        w8u(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 4u), (u32)r8u(((u32)((u32)(fp + 0u) + (u32)i_ * 12u) + 4u)));
        w8u(((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 5u), (u32)r8u(((u32)((u32)(fp + 0u) + (u32)i_ * 12u) + 5u)));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u)), (u32)r8s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 12u) + 6u))));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 1u), (u32)r8s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 12u) + 6u) + 1u)));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 2u), (u32)r8s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 12u) + 6u) + 2u)));
        w8s((u32)((u32)((u32)((u32)0x06021FD0u + (u32)i_ * 12u) + 6u) + 3u), (u32)r8s((u32)((u32)((u32)((u32)(fp + 0u) + (u32)i_ * 12u) + 6u) + 3u)));
    }
    w16s(0x06023438u, (u32)(-1));
    guest_sp = fp + 120u;
    return 0;
}

/* 06005050 */
u32 main_main(void)
{
    const u32 fp = guest_sp -= 32u;
    s16 i_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3, t4, t5;
    zero(fp + 8u, 24u);
    w32s((fp + 8u), (u32)(-255));
    w32s((fp + 12u), (u32)(-255));
    w32s((fp + 16u), (u32)(-255));
    w32s((fp + 20u), (u32)0);
    w32s((fp + 24u), (u32)0);
    w32s((fp + 28u), (u32)0);
    for ((p_ = 0x06021E70u); (((u32)p_) < ((u32)0x06023AC8u)); (t1 = (u32)p_, (p_ = ((u32)p_ + 1u)), (u32)t1))
    {
        w8u((u32)p_, (u32)0);
    }
    for ((p_ = 0x06023AC8u); (((u32)p_) < ((u32)0x06024884u)); (t2 = (u32)p_, (p_ = ((u32)p_ + 1u)), (u32)t2))
    {
        w8u((u32)p_, (u32)0);
    }
    (p_ = 0x060FFC00u);
    for ((i_ = 0); (i_ < 1024); (t3 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t3))
    {
        w8u((u32)p_, (u32)0);
    }
    slInitSystem((u32)0, (u32)0x060B0000u, (u32)(-1));
    main_install_soft_reset();
    main_allow_soft_reset((u32)0);
    library(0x0601D878u, (1), (u32)((u32)1));
    main_init_files();
    library(0x0601D10Eu, (0));
    slSynch();
    library(0x0601D0F0u, (2), (u32)((u32)635699198), (u32)((u32)0));
    library(0x0601D4D4u, (2), (u32)((u32)0), (u32)((u32)0));
    library(0x0601D54Cu, (3), (u32)((u32)635830272), (u32)((u32)0), (u32)((u32)49152));
    library(0x0601D5DCu, (1), (u32)((u32)0));
    library(0x0601D5E8u, (4), (u32)((u32)635944960), (u32)((u32)635944960), (u32)((u32)635944960), (u32)((u32)635944960));
    library(0x0601E468u, (5), (u32)((u32)0x0601DD50u), (u32)((u32)635830272), (u32)((u32)128), (u32)((u32)0), (u32)((u32)32));
    w8u((u32)((u32)(fp + 0u)), (u32)0);
    w8u((u32)((u32)(fp + 0u) + 1u), (u32)0);
    library(0x0601D6CCu, (4), (u32)((u32)(fp + 0u)), (u32)((u32)635944960), (u32)((u32)16384), (u32)((u32)10));
    library(0x0601D76Cu, (0));
    (s32)library(0x0601CB68u, (1), (u32)((u32)1));
    w16u(0x06021E70u, (u32)w16u(0x060234FCu, (u32)w16u(0x06023600u, (u32)65535)));
    w16s(0x06022512u, (u32)0);
    w32u(0x06023544u, (u32)0);
    w16s(0x06023614u, (u32)0);
    w32s(0x060234F4u, (u32)w16s(0x06023542u, (u32)0));
    w16s(0x0602343Cu, (u32)w16s(0x06023616u, (u32)0));
    w16s(0x060235DCu, (u32)0);
    w16s(0x06023590u, (u32)1);
    w32u(0x06023564u, (u32)w32u(0x060234F8u, (u32)1103515245));
    w16s(0x06021FC4u, (u32)0);
    w16s(0x060235DCu, (u32)0);
    (s32)main_sound_start((u32)637689856);
    main_show_loading_screen((u32)0);
    main_load_fonts();
    main_install_vblank();
    (s32)main_voice_init();
    (s32)main_clear_color_fades();
    w16s(0x060234FEu, (u32)0);
    (s32)main_backup_init();
    slSynch();
    slSynch();
    w16s(0x060234FEu, (u32)((s32)main_find_saves()));
    (s32)main_set_current_save((u32)r16s(0x060234FEu));
    if ((r16s(0x060234FEu) < 0))
    {
        (i_ = 3);
        switch (r16s(0x060234FEu))
        {
            case (-1):
                (i_ = 2);
                break;
                ;
            case (-2):
                (i_ = 3);
                break;
                ;
            case (-3):
                (i_ = 0);
                break;
                ;
            case (-4):
                (i_ = 1);
                break;
                ;
        }
        w16s(0x06022518u, (u32)i_);
        main_run_overlay((u32)0x06005030u, (u32)0, (u32)0, (u32)0, (u32)(-1));
        w16s(0x060234FEu, (u32)0);
    }
    if ((s32)main_load_game())
    {
        w16s(0x06022518u, (u32)3);
        main_run_overlay((u32)0x06005030u, (u32)0, (u32)0, (u32)0, (u32)(-1));
    }
    w16s(0x06022518u, (u32)0);
    w16u(0x06023AC2u, (u32)0);
    w16s(0x06023524u, (u32)0);
    for (; ; )
    {
        w16s(0x06023550u, (u32)0);
        do
        {
            if (r16s(0x06023550u))
            {
                main_run_overlay((u32)0x06005038u, (u32)0, (u32)0, (u32)0, (u32)(-1));
                w16s(0x06023550u, (u32)0);
            }
            main_run_overlay((u32)0x06005044u, (u32)0, (u32)0, (u32)0, (u32)31);
        }
        while (r16s(0x06023550u));
        if ((r16s(0x06022518u) == (-1)))
        {
            main_play_game();
        }
        else
        {
            main_play_demo();
            (t4 = 0x06023AC2u, t5 = (u32)r16u(t4), w16u(t4, (u32)((s32)((u32)((u16)t5) + (u32)1))), (u16)t5);
            if ((r16u(0x06023AC2u) > 3))
            {
                w16u(0x06023AC2u, (u32)0);
            }
        }
    }
    guest_sp = fp + 32u;
    return 0;
}

/* 060053F8 */
u32 main_play_game(void)
{
    s16 i_ = 0, n_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    w16s(0x06022518u, (u32)0);
    for ((i_ = 0); (i_ < 8); (t1 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t1))
    {
        w8u((u32)((u32)0x06023528u + (u32)i_), (u32)0);
    }
    w16s(0x060234F0u, (u32)0);
    w16s(0x06022512u, (u32)0);
    w16s(0x06023522u, (u32)(-1));
    w16s(0x06021FC2u, (u32)w16s(0x06023520u, (u32)0));
    w32u(0x06023544u, (u32)w32u(0x060235E0u, (u32)0));
    w16s(0x0602343Eu, (u32)(-1));
    w16s(0x06023434u, (u32)0);
    w8u(0x06023AC4u, (u32)w8u(0x06023AC5u, (u32)w8u(0x06023AC7u, (u32)w8u(0x06023AC8u, (u32)0))));
    do
    {
        main_run_overlay((u32)0x060053D4u, (u32)0, (u32)0, (u32)1, (u32)31);
        if ((s16)main_soft_reset_asked())
        {
            break;
        }
        if ((r16s(0x06022518u) < 0))
        {
            return 0u;
        }
        if ((r16s(0x06023522u) < 0))
        {
            if ((((u16)r16s(0x0602343Eu)) <= 6))
            {
                w16s(0x06023434u, (u32)r16s((u32)((u32)0x06023420u + (u32)r16s(0x0602343Eu) * 2u)));
            }
            else
            {
                w16s(0x0602343Eu, (u32)(-1));
            }
        }
        if ((r16s(0x06021FC2u) == 0))
        {
            w16s(0x060235D0u, (u32)4096);
            w32u(0x06023544u, (u32)0);
        }
        w16s(0x060235E6u, (u32)w16s(0x06023436u, (u32)0));
        w16s(0x06021FC2u, (u32)w16s(0x06023520u, (u32)0));
        w16s(0x06023614u, (u32)0);
        w16s(0x06023522u, (u32)r16s(0x06022512u));
        (s32)main_sound_reset_requests();
        main_set_buttons((u32)r16u(0x060235E4u));
        w16u(0x06021FC0u, (u32)((s32)((u32)r16s(0x06023538u) << 14)));
        (i_ = r16s(0x060234F0u));
        if ((i_ > 2))
        {
            (i_ = (s16)((s32)((u32)i_ - (u32)3)));
        }
        if ((i_ > 2))
        {
            (i_ = (s16)((s32)((u32)i_ - (u32)3)));
        }
        (t2 = 0x06021FC0u, w16u(t2, (u32)((s32)((u32)r16u(t2) + (u32)((s32)((u32)((u16)i_) * (u32)6144))))));
        w16s(0x06023524u, (u32)0);
        w8u(0x060FFC12u, (u32)2);
        slInitSynch();
        main_install_vblank();
        main_install_soft_reset();
        slSynch();
        (s32)main_sound_set_map((u32)((s32)((u32)r16s(0x06022512u) + (u32)1)));
        main_load_stage();
        (s32)main_sound_mark_maps_loaded();
        main_allow_soft_reset((u32)0);
        call_at(0x06026000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        main_close_stage();
        if ((s16)main_soft_reset_asked())
        {
            break;
        }
        if ((((u32)r32u(0x06023544u)) > ((u32)r32u(0x060235E0u))))
        {
            w32u(0x060235E0u, (u32)r32u(0x06023544u));
        }
        w8u(0x060FFC12u, (u32)1);
        slSynch();
        main_install_vblank();
        main_install_soft_reset();
        slSynch();
        if (r16s(0x06021FC2u))
        {
            if ((r16s(0x06021FC2u) > 0))
            {
                (t3 = (u32)((u32)0x06023528u + (u32)r16s(0x06022512u)), t4 = (u32)r8u(t3), w8u(t3, (u32)((s32)((u32)((u8)t4) + (u32)1))), (u8)t4);
                (t5 = 0x060234F0u, t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6);
                if (r16s(0x060235DCu))
                {
                    (t7 = 0x06022512u, t8 = (u32)r16s(t7), w16s(t7, (u32)((s32)((u32)((s16)t8) + (u32)1))), (s16)t8);
                }
                if ((((u16)r16s(0x060234F0u)) > 6))
                {
                    w16s(0x06023522u, (u32)(-1));
                }
            }
            else
            {
                w16s(0x06023522u, (u32)(-1));
            }
        }
    }
    while ((r16s(0x06023522u) >= 0));
    if ((!((s16)main_soft_reset_asked())))
    {
        if ((((u16)r16s(0x060234F0u)) > 6))
        {
            if ((((u16)r16s(0x0602343Eu)) <= 6))
            {
                w8u((u32)((u32)0x06023608u + (u32)r16s(0x0602343Eu)), (u32)1);
                w16s((u32)((u32)0x06023420u + (u32)r16s(0x0602343Eu) * 2u), (u32)r16s(0x06023434u));
                (n_ = 0);
                for ((i_ = 0); (i_ < 7); (t9 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t9))
                {
                    if (r8u((u32)((u32)0x06023608u + (u32)i_)))
                    {
                        (t10 = (u32)n_, (n_ = (s16)((s32)((u32)n_ + (u32)1))), (s16)t10);
                    }
                }
                w16s(0x06023632u, (u32)n_);
            }
            else
            {
                w16s(0x0602343Eu, (u32)(-1));
            }
            main_run_overlay((u32)0x060053E4u, (u32)0, (u32)0, (u32)1, (u32)(-1));
        }
        if ((!((s16)main_soft_reset_asked())))
        {
            main_run_overlay((u32)0x060053ECu, (u32)0, (u32)0, (u32)1, (u32)(-1));
        }
    }
    w16s(0x06022518u, (u32)0);
    return 0;
}

/* 06005788 */
u32 main_play_demo(void)
{
    u32 a_ = 0, b_ = 0;
    u8 c_ = 0;
    w16s(0x06022518u, (u32)0);
    if ((r16u(0x06023AC2u) == 0))
    {
        w16s(0x06023550u, (u32)0);
        main_run_overlay((u32)0x06005038u, (u32)0, (u32)0, (u32)0, (u32)(-1));
    }
    else
    {
        w16s(0x06022512u, (u32)((s32)((u32)r16u(0x06023AC2u) - (u32)1)));
        w16u(0x06021FC0u, (u32)16384);
        w16s(0x060235D0u, (u32)4096);
        w32u(0x06023544u, (u32)w32u(0x060235E0u, (u32)0));
        w16s(0x060235E6u, (u32)w16s(0x06023436u, (u32)0));
        w16s(0x06021FC2u, (u32)w16s(0x06023520u, (u32)0));
        w16s(0x06023614u, (u32)0);
        (s32)main_sound_reset_requests();
        main_set_buttons((u32)0);
        w8u(0x060FFC12u, (u32)2);
        slInitSynch();
        main_install_vblank();
        main_install_soft_reset();
        slSynch();
        (a_ = r32u(0x060FFF3Cu));
        (b_ = r32u(0x06023564u));
        w32u(0x060FFF3Cu, (u32)w32u(0x06023564u, (u32)1103515245));
        (c_ = r8u((u32)((u32)0x06023608u)));
        if (r16s(0x06022512u))
        {
            w16s(0x0602343Eu, (u32)r16s(0x06022512u));
            w16s(0x06023434u, (u32)16384);
        }
        else
        {
            w16s(0x0602343Eu, (u32)(-1));
            w8u((u32)((u32)0x06023608u), (u32)0);
        }
        w16s(0x06023524u, (u32)1);
        (s32)main_sound_set_map((u32)((s32)((u32)r16s(0x06022512u) + (u32)1)));
        main_load_stage();
        (s32)main_sound_mark_maps_loaded();
        main_allow_soft_reset((u32)0);
        call_at(0x06026000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        main_close_stage();
        w8u(0x060FFC12u, (u32)1);
        slInitSynch();
        main_install_vblank();
        main_install_soft_reset();
        slSynch();
        w32u(0x060FFF3Cu, (u32)a_);
        w32u(0x06023564u, (u32)b_);
        w8u((u32)((u32)0x06023608u), (u32)c_);
        w16s(0x0602343Eu, (u32)(-1));
        w16s(0x06023524u, (u32)1);
        if (((!((s16)main_soft_reset_asked())) && (r16s(0x06022518u) >= 0)))
        {
            w32u(0x06023544u, (u32)w32u(0x060235E0u, (u32)0));
            main_run_overlay((u32)0x060053ECu, (u32)0, (u32)0, (u32)1, (u32)8);
        }
    }
    return 0;
}

/* 0600597C */
u32 main_send_palettes(void)
{
    s32 i_ = 0, start_ = 0, size_ = 0;
    u32 t1;
    (i_ = 0);
    (start_ = 0);
    (size_ = 0);
    for (; (i_ < 16); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if (r8u((u32)((u32)0x06023620u + (u32)i_)))
        {
            if ((size_ == 0))
            {
                (start_ = (s32)((u32)i_ * (u32)256));
            }
            (size_ = (s32)((u32)size_ + (u32)256));
            w8u((u32)((u32)0x06023620u + (u32)i_), (u32)0);
        }
        else
        {
            if (size_)
            {
                (s32)slTransferEntry((u32)((u32)0x060B6000u + (u32)start_), (u32)((u32)0x25F00000u + (u32)start_), (u32)size_);
                (size_ = 0);
            }
        }
    }
    if (size_)
    {
        (s32)slTransferEntry((u32)((u32)0x060B6000u + (u32)start_), (u32)((u32)0x25F00000u + (u32)start_), (u32)size_);
    }
    return 0;
}

/* 06005A04 */
u32 main_clear_color_fade(u32 a0)
{
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6;
    (i_ = (s32)a0);
    w16u((u32)((u32)0x06021E80u + (u32)i_ * 20u), (u32)0);
    (t1 = (u32)w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u), (u32)0), w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 2u), t1));
    (t2 = (u32)w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u), (u32)0), w16s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 4u), t2));
    (t5 = (u32)(t4 = (u32)(t3 = (u32)w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 14u), (u32)0), w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u), t3)), w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u), t4)), w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u), t5));
    (t6 = (u32)w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 18u), (u32)0), w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 16u), t6));
    return 0;
}

/* 06005A60 */
u32 main_clear_color_fades(void)
{
    s32 i_ = 0;
    u32 t1;
    w16u(0x0602344Au, (u32)8);
    for ((i_ = 0); (i_ < 16); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        main_clear_color_fade((u32)i_);
    }
    return 0;
}

/* 06005A98 */
u32 main_clear_color_offset_fades(void)
{
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7;
    for ((i_ = 0); (i_ < 2); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (t2 = (u32)w16u(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 2u), (u32)0), w16u((u32)((u32)0x06022050u + (u32)i_ * 20u), t2));
        (t3 = (u32)w16u(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 6u), (u32)0), w16s(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 4u), t3));
        (t5 = (u32)(t4 = (u32)w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u) + 4u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u) + 2u), t4)), w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u)), t5));
        (t7 = (u32)(t6 = (u32)w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 14u) + 4u), (u32)0), w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 14u) + 2u), t6)), w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 14u)), t7));
    }
    return 0;
}

/* 06005AFC */
u32 main_new_color_fade(u32 a0)
{
    s32 kind_ = 0, i_ = 0;
    u32 t1, t2, t3, t4, t5;
    (kind_ = (s32)a0);
    for ((i_ = 0); (i_ < 16); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if ((r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)) == 0))
        {
            main_clear_color_fade((u32)i_);
            (t4 = (u32)(t2 = 0x0602344Au, w16u(t2, (u32)((s32)((u32)r16u(t2) + (u32)1)))), w16u((u32)((u32)0x06021E80u + (u32)i_ * 20u), t4));
            (t5 = (u32)w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u), (u32)kind_), w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 2u), t5));
            return (u32)i_;
        }
    }
    return (u32)(-1);
    return 0;
}

/* 06005B74 */
u32 main_mark_palette_changed(u32 a0, u32 a1)
{
    u16 at_ = 0, i_ = 0;
    s32 size_ = 0;
    u32 t1, t2;
    (at_ = (u16)a0);
    (size_ = (s32)a1);
    (i_ = (u16)(((s32)((u32)at_ - (u32)8192)) >> 8));
    if ((i_ > 15))
    {
        return 0u;
    }
    w8u((u32)((u32)0x06023620u + (u32)(t1 = (u32)i_, (i_ = (u16)((s32)((u32)i_ + (u32)1))), (u16)t1)), (u32)1);
    if ((i_ > 15))
    {
        return 0u;
    }
    do
    {
        (size_ = (s32)((u32)size_ - (u32)128));
        if ((size_ <= 0))
        {
            return 0u;
        }
        w8u((u32)((u32)0x06023620u + (u32)(t2 = (u32)i_, (i_ = (u16)((s32)((u32)i_ + (u32)1))), (u16)t2)), (u32)1);
    }
    while ((i_ <= 15));
    return 0;
}

/* 06005BCC */
u32 main_stop_color_fade(u32 a0)
{
    u16 id_ = 0;
    s32 i_ = 0;
    u32 t1;
    (id_ = (u16)a0);
    for ((i_ = 0); (i_ < 16); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if ((r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)) == id_))
        {
            w16u((u32)((u32)0x06021E80u + (u32)i_ * 20u), (u32)0);
            return 0u;
        }
    }
    return 0;
}

/* 06005C04 */
u32 main_find_color_fade(u32 a0)
{
    u16 id_ = 0;
    s8 i_ = 0;
    u32 t1;
    (id_ = (u16)a0);
    for ((i_ = 0); (i_ < 16); (t1 = (u32)i_, (i_ = (s8)((s32)((u32)i_ + (u32)1))), (s8)t1))
    {
        if ((r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)) == id_))
        {
            break;
        }
    }
    if ((i_ > 15))
    {
        (i_ = (-1));
    }
    return (u32)((s32)i_);
    return 0;
}

/* 06005C40 */
u32 main_start_color_fade(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s32 kind_ = 0, from_ = 0, to_ = 0, count_ = 0, value_ = 0, speed_ = 0, id_ = 0, i_ = 0;
    u32 src_ = 0, dst_ = 0;
    u32 t1, t2;
    (kind_ = (s32)a0);
    (from_ = (s32)a1);
    (to_ = (s32)a2);
    (count_ = (s32)a3);
    (value_ = (s32)a4);
    (speed_ = (s32)a5);
    (id_ = 0);
    (from_ = (((s32)((u32)from_ * (u32)2)) & 16383));
    (to_ = (((s32)((u32)to_ * (u32)2)) & 16383));
    if ((from_ & 8192))
    {
        (src_ = ((u32)0x060B6000u + (u32)(from_ & 4095)));
    }
    else
    {
        (src_ = ((u32)0x060B4000u + (u32)from_));
    }
    if ((to_ & 8192))
    {
        (dst_ = ((u32)0x060B6000u + (u32)(to_ & 4095)));
    }
    else
    {
        (dst_ = ((u32)0x060B4000u + (u32)to_));
    }
    switch (kind_)
    {
        case 0:
            w16u((u32)((u32)dst_), (u32)value_);
            library(0x0601D6CCu, (4), (u32)((u32)dst_), (u32)((u32)dst_), (u32)((u32)((s32)((u32)count_ * (u32)2))), (u32)((u32)10));
            (id_ = 1);
            main_mark_palette_changed((u32)to_, (u32)count_);
            break;
            ;
        case 1:
            library(0x0601D6CCu, (4), (u32)((u32)src_), (u32)((u32)dst_), (u32)((u32)((s32)((u32)count_ * (u32)2))), (u32)((u32)7));
            (id_ = 1);
            main_mark_palette_changed((u32)to_, (u32)count_);
            break;
            ;
        case 2:
            ;
        case 3:
            ;
        case 4:
            (i_ = (s32)main_new_color_fade((u32)kind_));
            if ((i_ >= 0))
            {
                if ((kind_ == 4))
                {
                    w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u), (u32)2);
                }
                w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u), (u32)from_);
                w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u), (u32)to_);
                w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u), (u32)count_);
                w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 14u), (u32)value_);
                if ((speed_ == 0))
                {
                    (speed_ = 8);
                }
                w16s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 4u), (u32)speed_);
                (id_ = (s32)r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)));
            }
            break;
            ;
        case 5:
            (i_ = (s32)main_new_color_fade((u32)kind_));
            if ((i_ >= 0))
            {
                w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u), (u32)((s32)((u32)count_ - (u32)1)));
                if ((speed_ == 0))
                {
                    (speed_ = 8);
                }
                if ((speed_ > 0))
                {
                    (t1 = ((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 16u), t2 = (u32)r16u(t1), w16u(t1, (u32)((s32)((u32)((u16)t2) + (u32)1))), (u16)t2);
                    w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u), (u32)((s32)((u32)from_ + (u32)((s32)((u32)((s32)((u32)count_ - (u32)2)) * (u32)2)))));
                    w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u), (u32)((s32)((u32)from_ + (u32)((s32)((u32)((s32)((u32)count_ - (u32)1)) * (u32)2)))));
                }
                else
                {
                    (speed_ = (s32)(0u - (u32)speed_));
                    w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u), (u32)((s32)((u32)from_ + (u32)2)));
                    w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u), (u32)from_);
                }
                w16s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 4u), (u32)speed_);
                (id_ = (s32)r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)));
            }
            break;
            ;
    }
    library(0x0601D76Cu, (0));
    return (u32)((u16)id_);
    return 0;
}

/* 06005E0C */
u32 main_start_masked_color_fade(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)
{
    s32 a_ = 0, b_ = 0, c_ = 0, d_ = 0, e_ = 0, last_ = 0;
    u16 id_ = 0;
    s8 i_ = 0;
    (a_ = (s32)a0);
    (b_ = (s32)a1);
    (c_ = (s32)a2);
    (d_ = (s32)a3);
    (e_ = (s32)a4);
    (last_ = (s32)a5);
    (id_ = (u16)((u16)main_start_color_fade((u32)4, (u32)a_, (u32)b_, (u32)c_, (u32)d_, (u32)e_)));
    if (id_)
    {
        (i_ = (s8)((s32)main_find_color_fade((u32)id_)));
        w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 18u), (u32)last_);
    }
    return (u32)((u16)id_);
    return 0;
}

/* 06005E64 */
u32 main_start_color_offset_fade(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)
{
    s32 which_ = 0;
    u16 screens_ = 0, before_ = 0;
    s16 step_ = 0;
    u32 from_ = 0, to_ = 0;
    (which_ = (s32)a0);
    (screens_ = (u16)a1);
    (step_ = (s16)a2);
    (from_ = (u32)a3);
    (to_ = (u32)a4);
    (which_ = (which_ & 1));
    w16u((u32)((u32)0x06022050u + (u32)which_ * 20u), (u32)1);
    w16s(((u32)((u32)0x06022050u + (u32)which_ * 20u) + 4u), (u32)step_);
    w16u(((u32)((u32)0x06022050u + (u32)which_ * 20u) + 6u), (u32)0);
    w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)which_ * 20u) + 8u)), (u32)r32s((u32)((u32)from_)));
    w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)which_ * 20u) + 8u) + 2u), (u32)r32s((u32)((u32)from_ + 4u)));
    w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)which_ * 20u) + 8u) + 4u), (u32)r32s((u32)((u32)from_ + 8u)));
    w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)which_ * 20u) + 14u)), (u32)r32s((u32)((u32)to_)));
    w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)which_ * 20u) + 14u) + 2u), (u32)r32s((u32)((u32)to_ + 4u)));
    w16s((u32)((u32)((u32)((u32)0x06022050u + (u32)which_ * 20u) + 14u) + 4u), (u32)r32s((u32)((u32)to_ + 8u)));
    if ((which_ == 0))
    {
        library(0x0601E514u, (1), (u32)((u32)screens_));
        library(0x0601E524u, (3), (u32)((u32)r32s((u32)((u32)from_))), (u32)((u32)r32s((u32)((u32)from_ + 4u))), (u32)((u32)r32s((u32)((u32)from_ + 8u))));
    }
    else
    {
        library(0x0601E534u, (1), (u32)((u32)screens_));
        library(0x0601E544u, (3), (u32)((u32)r32s((u32)((u32)from_))), (u32)((u32)r32s((u32)((u32)from_ + 4u))), (u32)((u32)r32s((u32)((u32)from_ + 8u))));
    }
    (before_ = r16u(((u32)((u32)0x06022050u + (u32)which_ * 20u) + 2u)));
    w16u(((u32)((u32)0x06022050u + (u32)which_ * 20u) + 2u), (u32)screens_);
    (which_ = (((s32)((u32)which_ + (u32)1)) & 1));
    if (r16u((u32)((u32)0x06022050u + (u32)which_ * 20u)))
    {
        (screens_ = (u16)(screens_ | r16u(((u32)((u32)0x06022050u + (u32)which_ * 20u) + 2u))));
    }
    (screens_ = (u16)(~screens_));
    library(0x0601E554u, (1), (u32)((u32)(before_ & screens_)));
    return (u32)0;
    return 0;
}

/* 06005F88 */
u32 main_mix_colors(u32 a0, u32 a1, u32 a2)
{
    u16 from_ = 0, to_ = 0;
    s16 part_ = 0;
    s32 color_ = 0;
    (from_ = (u16)a0);
    (to_ = (u16)a1);
    (part_ = (s16)a2);
    (color_ = 0);
    (color_ = (color_ | (((s32)main_mix((u32)(from_ & 31), (u32)(to_ & 31), (u32)part_)) & 7936)));
    (color_ = (color_ | (((s32)main_mix((u32)(from_ & 992), (u32)(to_ & 992), (u32)part_)) & 253952)));
    (color_ = (color_ | (((s32)main_mix((u32)(from_ & 31744), (u32)(to_ & 31744), (u32)part_)) & 8126464)));
    return (u32)((s32)((u32)((u32)color_) >> 8));
    return 0;
}

/* 06005FEC */
u32 main_color_fade_task(void)
{
    const u32 fp = guest_sp -= 16u;
    s32 i_ = 0, n_ = 0, count_ = 0, id_ = 0;
    s16 bits_ = 0;
    u32 from_ = 0, to_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
    u32 t21, t22, t23, t24, t25, t26, t27, t28, t29, t30;
    u32 t31, t32, t33, t34;
    for ((i_ = 0); (i_ < 16); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        if ((r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)) == 0))
        {
            continue;
        }
        if ((r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u)) & 8192))
        {
            (from_ = (u32)(((u32)(r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u)) & 4095)) + ((u32)((u32)0x060B6000u))));
        }
        else
        {
            (from_ = (u32)(((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 8u))) + ((u32)((u32)0x060B4000u))));
        }
        if ((r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u)) & 8192))
        {
            (to_ = (u32)(((u32)(r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u)) & 4095)) + ((u32)((u32)0x060B6000u))));
        }
        else
        {
            (to_ = (u32)(((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u))) + ((u32)((u32)0x060B4000u))));
        }
        switch (r8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u)))
        {
            case 2:
                ;
            case 3:
                (n_ = (r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u)) & 4088));
                (t2 = ((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u), w16u(t2, (u32)((s32)((u32)r16u(t2) + (u32)r16s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 4u))))));
                if (((r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u)) & 4088) == n_))
                {
                    break;
                }
                (id_ = (s32)r16u((u32)((u32)0x06021E80u + (u32)i_ * 20u)));
                (n_ = (s32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u)));
                if ((n_ > 255))
                {
                    (n_ = 256);
                    (id_ = 0);
                    w16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u), (u32)0);
                }
                (count_ = (s32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u)));
                main_mark_palette_changed((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u)), (u32)count_);
                if ((r8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u)) == 2))
                {
                    if ((id_ == 0))
                    {
                        w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u), (u32)3);
                    }
                    (n_ = (s32)((u32)256 - (u32)n_));
                }
                else
                {
                    if ((id_ == 0))
                    {
                        w8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 3u), (u32)2);
                    }
                }
                if (r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 18u)))
                {
                    (bits_ = (s16)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 18u)));
                    while ((count_ > 0))
                    {
                        if ((bits_ < 0))
                        {
                            (t9 = (u32)((s32)(t6 = (u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 14u)), t7 = (u32)r16u((u32)(t5 = (u32)from_, (from_ = ((u32)from_ + 2u)), (u32)t5)), t8 = (u32)n_, main_mix_colors((u32)((u16)t6), (u32)((u16)t7), (u32)((s32)t8)))), w16u((u32)(t3 = (u32)to_, (to_ = ((u32)to_ + 2u)), (u32)t3), t9));
                            (bits_ = (s16)(((s32)((u32)bits_ << 1)) | 1));
                        }
                        else
                        {
                            (t10 = (u32)to_, (to_ = ((u32)to_ + 2u)), (u32)t10);
                            (t11 = (u32)from_, (from_ = ((u32)from_ + 2u)), (u32)t11);
                            (bits_ = (s16)((s32)((u32)bits_ << 1)));
                        }
                        (t12 = (u32)count_, (count_ = (s32)((u32)count_ - (u32)1)), (s32)t12);
                    }
                }
                else
                {
                    while ((count_ > 0))
                    {
                        (t19 = (u32)((s32)(t16 = (u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 14u)), t17 = (u32)r16u((u32)(t15 = (u32)from_, (from_ = ((u32)from_ + 2u)), (u32)t15)), t18 = (u32)n_, main_mix_colors((u32)((u16)t16), (u32)((u16)t17), (u32)((s32)t18)))), w16u((u32)(t13 = (u32)to_, (to_ = ((u32)to_ + 2u)), (u32)t13), t19));
                        (t20 = (u32)count_, (count_ = (s32)((u32)count_ - (u32)1)), (s32)t20);
                    }
                }
                if ((r8s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 2u)) != 4))
                {
                    w16u((u32)((u32)0x06021E80u + (u32)i_ * 20u), (u32)id_);
                }
                break;
                ;
            case 5:
                (t21 = ((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u), w16u(t21, (u32)((s32)((u32)r16u(t21) + (u32)r16s(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 4u))))));
                if ((r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u)) & 4088))
                {
                    (t22 = ((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 6u), w16u(t22, (u32)(r16u(t22) & 7)));
                    (count_ = (s32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u)));
                    (n_ = (s32)r16u((u32)to_));
                    if (r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 16u)))
                    {
                        while ((count_ > 0))
                        {
                            (t26 = (u32)r16u((u32)(t25 = (u32)from_, (from_ = ((u32)from_ - 2u)), (u32)t25)), w16u((u32)(t23 = (u32)to_, (to_ = ((u32)to_ - 2u)), (u32)t23), t26));
                            (t27 = (u32)count_, (count_ = (s32)((u32)count_ - (u32)1)), (s32)t27);
                        }
                        main_mark_palette_changed((u32)((s32)((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u)) - (u32)((s32)((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u)) << 1)))), (u32)((s32)((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u)) + (u32)1)));
                    }
                    else
                    {
                        while ((count_ > 0))
                        {
                            (t31 = (u32)r16u((u32)(t30 = (u32)from_, (from_ = ((u32)from_ + 2u)), (u32)t30)), w16u((u32)(t28 = (u32)to_, (to_ = ((u32)to_ + 2u)), (u32)t28), t31));
                            (t32 = (u32)count_, (count_ = (s32)((u32)count_ - (u32)1)), (s32)t32);
                        }
                        main_mark_palette_changed((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 10u)), (u32)((s32)((u32)r16u(((u32)((u32)0x06021E80u + (u32)i_ * 20u) + 12u)) + (u32)1)));
                    }
                    w16u((u32)to_, (u32)n_);
                }
                break;
                ;
        }
    }
    for ((i_ = 0); (i_ < 2); (t33 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t33))
    {
        if (r16u((u32)((u32)0x06022050u + (u32)i_ * 20u)))
        {
            (t34 = ((u32)((u32)0x06022050u + (u32)i_ * 20u) + 6u), w16u(t34, (u32)((s32)((u32)r16u(t34) + (u32)r16s(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 4u))))));
            if ((r16u(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 6u)) > 255))
            {
                w16u(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 6u), (u32)256);
                w16u((u32)((u32)0x06022050u + (u32)i_ * 20u), (u32)0);
            }
            (n_ = (s32)r16u(((u32)((u32)0x06022050u + (u32)i_ * 20u) + 6u)));
            (count_ = (s32)((u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 14u))) - (u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u)))));
            w32s((u32)((u32)(fp + 0u)), (u32)((s32)((u32)(((s32)((u32)count_ * (u32)n_)) >> 8) + (u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u))))));
            (count_ = (s32)((u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 14u) + 2u)) - (u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u) + 2u))));
            w32s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)((u32)(((s32)((u32)count_ * (u32)n_)) >> 8) + (u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u) + 2u)))));
            (count_ = (s32)((u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 14u) + 4u)) - (u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u) + 4u))));
            w32s((u32)((u32)(fp + 0u) + 8u), (u32)((s32)((u32)(((s32)((u32)count_ * (u32)n_)) >> 8) + (u32)r16s((u32)((u32)((u32)((u32)0x06022050u + (u32)i_ * 20u) + 8u) + 4u)))));
            if ((i_ == 0))
            {
                library(0x0601E524u, (3), (u32)((u32)r32s((u32)((u32)(fp + 0u)))), (u32)((u32)r32s((u32)((u32)(fp + 0u) + 4u))), (u32)((u32)r32s((u32)((u32)(fp + 0u) + 8u))));
            }
            else
            {
                library(0x0601E544u, (3), (u32)((u32)r32s((u32)((u32)(fp + 0u)))), (u32)((u32)r32s((u32)((u32)(fp + 0u) + 4u))), (u32)((u32)r32s((u32)((u32)(fp + 0u) + 8u))));
            }
        }
    }
    guest_sp = fp + 16u;
    return 0;
}

/* 060063C0 */
u32 main_sound_reset_requests(void)
{
    s32 i_ = 0;
    u32 t1, t2;
    for ((i_ = 0); (i_ < 8); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w16s((u32)((u32)0x06023580u + (u32)i_ * 2u), (u32)(-1));
    }
    for ((i_ = 0); (i_ < 4); (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2))
    {
        w16s((u32)((u32)0x06023500u + (u32)i_ * 8u), (u32)(-1));
        w16s((u32)((u32)0x06023450u + (u32)i_ * 20u), (u32)(-1));
        w16s((u32)((u32)0x06023450u + (u32)((s32)((u32)i_ + (u32)4)) * 20u), (u32)(-1));
        w8u(((u32)((u32)0x06023450u + (u32)i_ * 20u) + 7u), (u32)0);
        w8u(((u32)((u32)0x06023450u + (u32)((s32)((u32)i_ + (u32)4)) * 20u) + 7u), (u32)0);
    }
    w16s(0x06023440u, (u32)w16s(0x06023442u, (u32)w16s(0x06023444u, (u32)0)));
    w16s(0x0602363Cu, (u32)w16s(0x06022082u, (u32)(-1)));
    w16s(0x06023638u, (u32)0);
    w16s(0x06023612u, (u32)w16s(0x060235DEu, (u32)0));
    w16s(0x06022510u, (u32)0);
    w16s(0x06022078u, (u32)0);
    w16s(0x06023592u, (u32)w16s(0x06023AC0u, (u32)0));
    return 0;
}

/* 06006494 */
u32 main_sound_try_all_off(u32 a0)
{
    u8 map_ = 0;
    (map_ = (u8)a0);
    return (u32)((u8)((u8)SND_OffAllSound()));
    return 0;
}

/* 060064AC */
u32 main_sound_try_dsp_stop(u32 a0)
{
    u8 map_ = 0;
    (map_ = (u8)a0);
    return (u32)((u8)((u8)SND_StopDsp()));
    return 0;
}

/* 060064C4 */
u32 main_sound_try_change_map(u32 a0)
{
    u8 map_ = 0;
    (map_ = (u8)a0);
    w16s(0x06022080u, (u32)map_);
    return (u32)((u8)((u8)SND_ChgMap((u32)map_)));
    return 0;
}

/* 060064E8 */
u32 main_sound_set_map(u32 a0)
{
    u8 map_ = 0;
    (map_ = (u8)a0);
    while ((((u8)main_sound_try_all_off((u32)map_)) == 1))
    {
        slSynch();
    }
    do
    {
        slSynch();
    }
    while ((((u8)main_sound_try_dsp_stop((u32)map_)) == 1));
    do
    {
        slSynch();
    }
    while ((((u8)main_sound_try_change_map((u32)map_)) == 1));
    return 0;
}

/* 06006550 */
u32 main_sound_mark_maps_loaded(void)
{
    u8 i_ = 0;
    u32 p_ = 0;
    u32 t1, t2, t3;
    (p_ = 0x25A00500u);
    for ((i_ = 0u); (i_ < 8); (t1 = (u32)i_, (i_ = (u8)((s32)((u32)i_ + (u32)1))), (u8)t1))
    {
        (t2 = ((u32)p_ + 4u), w8u(t2, (u32)(r8u(t2) | 128)));
        (t3 = (u32)p_, (p_ = ((u32)p_ + 8u)), (u32)t3);
    }
    return 0;
}

/* 06006594 */
u32 main_sound_start(u32 a0)
{
    const u32 fp = guest_sp -= 16u;
    u32 boot_ = 0;
    (boot_ = (u32)a0);
    w32u((fp + 0u), (u32)boot_);
    w16u((fp + 4u), (u32)26610);
    w32u((fp + 8u), (u32)((u32)boot_ + 47104u));
    w16u((fp + 12u), (u32)512);
    SND_Init((u32)(fp + 0u));
    (s32)SND_SetTlVl((u32)15);
    main_sound_set_map((u32)0);
    library(0x0601D7E8u, (3), (u32)((u32)((u32)boot_ + 45056u)), (u32)(0x25A0B000u), (u32)((u32)2048));
    library(0x0601D7E8u, (3), (u32)((u32)((u32)boot_ + 49152u)), (u32)(0x25A14040u), (u32)((u32)196608));
    library(0x0601D76Cu, (0));
    main_sound_mark_maps_loaded();
    main_sound_reset_requests();
    guest_sp = fp + 16u;
    return 0;
}

/* 06006640 */
u32 main_music_pause(void)
{
    if ((r16s(0x060235DEu) == 0))
    {
        (u8)SND_PauseSeq((u32)0);
    }
    return 0;
}

/* 06006664 */
u32 main_music_continue(void)
{
    if ((r16s(0x060235DEu) == 0))
    {
        (u8)SND_ContSeq((u32)0);
    }
    return 0;
}

/* 06006688 */
u32 main_music_play(u32 a0)
{
    u8 x_ = 0;
    (x_ = (u8)a0);
    w16s(0x0602363Cu, (u32)x_);
    return 0;
}

/* 0600669C */
u32 main_music_play_after(u32 a0)
{
    u8 x_ = 0;
    (x_ = (u8)a0);
    w16s(0x06022082u, (u32)x_);
    return 0;
}

/* 060066B0 */
u32 main_music_fade_out(u32 a0)
{
    s16 step_ = 0;
    (step_ = (s16)a0);
    if ((r16s(0x06023638u) == 0))
    {
        if ((step_ == 0))
        {
            (step_ = 1);
        }
        w16s(0x06023638u, (u32)((s32)(0u - (u32)step_)));
    }
    return 0;
}

/* 060066D4 */
u32 main_music_fade_to(u32 a0, u32 a1)
{
    u8 x_ = 0;
    s16 step_ = 0;
    (x_ = (u8)a0);
    (step_ = (s16)a1);
    main_music_fade_out((u32)step_);
    main_music_play((u32)x_);
    return 0;
}

/* 06006700 */
u32 main_music_fade_to_after(u32 a0, u32 a1)
{
    u8 x_ = 0;
    s16 step_ = 0;
    (x_ = (u8)a0);
    (step_ = (s16)a1);
    main_music_fade_out((u32)step_);
    main_music_play_after((u32)x_);
    return 0;
}

/* 0600672C */
u32 main_sound_change_map_start(u32 a0, u32 a1)
{
    u8 x_ = 0;
    s16 step_ = 0;
    s32 done_ = 0;
    (x_ = (u8)a0);
    (step_ = (s16)a1);
    (done_ = 0);
    if ((r16s(0x060235DEu) == 0))
    {
        main_music_fade_out((u32)step_);
        w16s(0x060235DEu, (u32)(-3));
        w16s(0x06023612u, (u32)x_);
        (done_ = 1);
    }
    return (u32)done_;
    return 0;
}

/* 0600676C */
u32 main_sound_change_map_end(void)
{
    if ((r16s(0x060235DEu) > 0))
    {
        main_sound_mark_maps_loaded();
        w16s(0x06023612u, (u32)w16s(0x060235DEu, (u32)0));
    }
    return 0;
}

/* 060067A0 */
u32 main_sound_request(u32 a0, u32 a1, u32 a2, u32 a3)
{
    u16 first_ = 0, level_ = 0, id_ = 0;
    u8 volume_ = 0;
    u32 k_ = 0;
    u32 t1, t2;
    (first_ = (u16)a0);
    (level_ = (u16)a1);
    (id_ = (u16)a2);
    (volume_ = (u8)a3);
    (k_ = (u32)r8u((u32)((u32)((u32)((u32)0x06021A10u + (u32)id_ * 2u)) + 1u)));
    if (((t1 = (u32)((u16)r16s((u32)((u32)0x06023450u + (u32)(k_ = (((u32)k_) + ((u32)first_))) * 20u))), t2 = (u32)level_, (((u16)t1) >= ((u16)t2))) && (id_ <= 31)))
    {
        w16s((u32)((u32)0x06023450u + (u32)k_ * 20u), (u32)level_);
        w16s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 2u), (u32)id_);
        w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 4u), (u32)((s32)((u32)(r8u((u32)((u32)((u32)((u32)0x06021A10u + (u32)id_ * 2u)))) >> 3) + (u32)30)));
        w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 5u), (u32)volume_);
        w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 6u), (u32)0);
        return (u32)((s16)k_);
    }
    return (u32)(-1);
    return 0;
}

/* 06006824 */
u32 main_sound_play(u32 a0)
{
    u16 id_ = 0;
    u8 volume_ = 0;
    s16 level_ = 0, k_ = 0;
    (id_ = (u16)a0);
    (volume_ = 0x78u);
    (level_ = (s16)((s32)((u32)((s32)((u32)r8u((u32)((u32)((u32)((u32)0x06021A10u + (u32)id_ * 2u)))) << 8)) + (u32)((s32)((u32)((s32)((u32)127 - (u32)volume_)) * (u32)2)))));
    (k_ = (s16)((s16)main_sound_request((u32)0, (u32)level_, (u32)id_, (u32)volume_)));
    if ((k_ >= 0))
    {
        w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 7u), (u32)0);
    }
    return 0;
}

/* 06006870 */
u32 main_sound_play_2(u32 a0)
{
    u16 id_ = 0;
    u8 volume_ = 0;
    s16 level_ = 0, k_ = 0;
    (id_ = (u16)a0);
    (volume_ = 0x78u);
    (level_ = (s16)((s32)((u32)((s32)((u32)r8u((u32)((u32)((u32)((u32)0x06021A10u + (u32)id_ * 2u)))) << 8)) + (u32)((s32)((u32)((s32)((u32)127 - (u32)volume_)) * (u32)2)))));
    (k_ = (s16)((s16)main_sound_request((u32)4, (u32)level_, (u32)id_, (u32)volume_)));
    if ((k_ >= 0))
    {
        w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 7u), (u32)0);
    }
    return 0;
}

/* 060068BC */
u32 main_sound_volume_at(u32 a0)
{
    const u32 fp = guest_sp -= 8u;
    u32 p_ = 0;
    s16 a_ = 0;
    s32 far_ = 0, sum_ = 0, volume_ = 0;
    (p_ = (u32)a0);
    w16s((u32)((u32)(fp + 0u)), (u32)((s32)game_abs((u32)((s32)((u32)r16s(0x06023440u) - (u32)r16s((u32)p_))))));
    w16s((u32)((u32)(fp + 0u) + 2u), (u32)((s32)game_abs((u32)((s32)((u32)r16s(0x06023442u) - (u32)((s16)(r32s(((u32)p_ + 4u)) >> 16)))))));
    w16s((u32)((u32)(fp + 0u) + 4u), (u32)((s32)game_abs((u32)((s32)((u32)r16s(0x06023444u) - (u32)((s16)(r32s(((u32)p_ + 8u)) >> 16)))))));
    (a_ = (s16)((r16s((u32)((u32)(fp + 0u))) >= r16s((u32)((u32)(fp + 0u) + 2u))) ? r16s((u32)((u32)(fp + 0u))) : r16s((u32)((u32)(fp + 0u) + 2u))));
    (far_ = (s32)a_);
    if ((far_ < r16s((u32)((u32)(fp + 0u) + 4u))))
    {
        (far_ = (s32)r16s((u32)((u32)(fp + 0u) + 4u)));
    }
    (sum_ = (s32)((u32)((s32)((u32)((s32)((u32)r16s((u32)((u32)(fp + 0u))) * (u32)r16s((u32)((u32)(fp + 0u))))) + (u32)((s32)((u32)r16s((u32)((u32)(fp + 0u) + 2u)) * (u32)r16s((u32)((u32)(fp + 0u) + 2u)))))) + (u32)((s32)((u32)r16s((u32)((u32)(fp + 0u) + 4u)) * (u32)r16s((u32)((u32)(fp + 0u) + 4u))))));
    (volume_ = 0);
    if (((sum_ <= 12845055) && (far_ <= 4095)))
    {
        (volume_ = (s32)((u32)120 - (u32)((s16)((u32)library(0x0601E564u, (1), (u32)((u32)sum_)) >> 5))));
    }
    { const u32 result = (u32)volume_; guest_sp = fp + 8u; return result; }
    guest_sp = fp + 8u;
    return 0;
}

/* 06006980 */
u32 main_sound_play_at(u32 a0, u32 a1)
{
    u16 id_ = 0;
    u32 p_ = 0;
    s16 volume_ = 0, level_ = 0, k_ = 0;
    (id_ = (u16)a0);
    (p_ = (u32)a1);
    if ((r16s(0x06022510u) == 0))
    {
        (volume_ = (s16)((s32)main_sound_volume_at((u32)p_)));
        (level_ = (s16)((s32)((u32)((s32)((u32)r8u((u32)((u32)((u32)((u32)0x06021A10u + (u32)id_ * 2u)))) << 8)) + (u32)((s32)((u32)((s32)((u32)127 - (u32)volume_)) * (u32)2)))));
        (k_ = (s16)((s16)main_sound_request((u32)0, (u32)level_, (u32)id_, (u32)volume_)));
        if ((k_ >= 0))
        {
            w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 7u), (u32)1);
            w32s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 8u), (u32)r32s((u32)((u32)p_)));
            w32s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 12u), (u32)r32s(((u32)p_ + 4u)));
            w32s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 16u), (u32)r32s(((u32)p_ + 8u)));
        }
    }
    return 0;
}

/* 06006A04 */
u32 main_sound_play_at_2(u32 a0, u32 a1)
{
    u16 id_ = 0;
    u32 p_ = 0;
    s16 volume_ = 0, level_ = 0, k_ = 0;
    (id_ = (u16)a0);
    (p_ = (u32)a1);
    if ((r16s(0x06022510u) == 0))
    {
        (volume_ = (s16)((s32)main_sound_volume_at((u32)p_)));
        (level_ = (s16)((s32)((u32)((s32)((u32)r8u((u32)((u32)((u32)((u32)0x06021A10u + (u32)id_ * 2u)))) << 8)) + (u32)((s32)((u32)((s32)((u32)127 - (u32)volume_)) * (u32)2)))));
        (k_ = (s16)((s16)main_sound_request((u32)4, (u32)level_, (u32)id_, (u32)volume_)));
        if ((k_ >= 0))
        {
            w8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 7u), (u32)1);
            w32s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 8u), (u32)r32s((u32)((u32)p_)));
            w32s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 12u), (u32)r32s(((u32)p_ + 4u)));
            w32s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 16u), (u32)r32s(((u32)p_ + 8u)));
        }
    }
    return 0;
}

/* 06006A88 */
u32 main_sound_pan_at(u32 a0)
{
    const u32 fp = guest_sp -= 8u;
    u32 place_ = 0;
    s32 x_ = 0;
    (place_ = (u32)a0);
    if (r16u(0x06023610u))
    {
        (s32)library(0x0601E59Cu, (2), (u32)((u32)place_), (u32)((u32)(fp + 0u)));
        (x_ = (s32)((u32)(r32s((u32)((u32)(fp + 0u))) >> 2) + (u32)64));
        if ((x_ < 0))
        {
            (x_ = 0);
        }
        if ((x_ > 127))
        {
            (x_ = 127);
        }
    }
    else
    {
        (x_ = 128);
    }
    { const u32 result = (u32)((u8)x_); guest_sp = fp + 8u; return result; }
    guest_sp = fp + 8u;
    return 0;
}

/* 06006AD4 */
u32 main_sound_send(u32 a0, u32 a1)
{
    const u32 fp = guest_sp -= 8u;
    u8 channel_ = 0, mono_ = 0;
    (channel_ = (u8)a0);
    copy(fp + 0u, a1, 8u);
    (mono_ = (u8)(r8u((fp + 6u)) & 128));
    (s32)SND_SetSeqVl((u32)channel_, (u32)r8u((fp + 5u)), (u32)0);
    (s32)SND_StartSeq((u32)channel_, (u32)(r16s((fp + 2u)) >> 8), (u32)r16s((fp + 2u)), (u32)r8u((fp + 4u)));
    (s32)SND_SetSeqPan((u32)channel_, (u32)mono_, (u32)(r8u((fp + 6u)) & 127));
    guest_sp = fp + 8u;
    return 0;
}

/* 06006B5C */
u32 main_sound_task(void)
{
    const u32 fp = guest_sp -= 24u;
    s16 i_ = 0, n_ = 0, k_ = 0, c_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12;
    if ((r16s(0x060235DCu) == 0))
    {
        if ((r16s(0x06023638u) != 0))
        {
            if ((r16s(0x06023638u) < 0))
            {
                w16s(0x06023638u, (u32)((s32)(0u - (u32)r16s(0x06023638u))));
                (s32)SND_SetSeqVl((u32)0, (u32)0, (u32)(((s32)((u32)r16s(0x06023638u) * (u32)3)) >> 3));
            }
            else
            {
                (t1 = 0x06023638u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) - (u32)1))), (s16)t2);
                if ((r16s(0x06023638u) == 0))
                {
                    (s32)SND_StopSeq((u32)0);
                }
            }
            w16s(0x06022510u, (u32)16);
        }
        else
        {
            if ((r16s(0x060235DEu) != 0))
            {
                if ((r16s(0x060235DEu) < 0))
                {
                    if ((r16s(0x060235DEu) < (-2)))
                    {
                        if ((!((u8)main_sound_try_all_off((u32)r8u(0x06023613u)))))
                        {
                            w16s(0x060235DEu, (u32)(-2));
                        }
                    }
                    else
                    {
                        if ((r16s(0x060235DEu) < (-1)))
                        {
                            if ((!((u8)main_sound_try_dsp_stop((u32)r8u(0x06023613u)))))
                            {
                                w16s(0x060235DEu, (u32)(-1));
                            }
                        }
                        else
                        {
                            if ((!((u8)main_sound_try_change_map((u32)r8u(0x06023613u)))))
                            {
                                w16s(0x060235DEu, (u32)1);
                            }
                        }
                    }
                }
                w16s(0x06022510u, (u32)16);
            }
            else
            {
                (n_ = r16s(0x06022082u));
                if ((r16s(0x0602363Cu) >= 0))
                {
                    (n_ = r16s(0x0602363Cu));
                }
                if ((n_ >= 0))
                {
                    w16s(0x06023AC0u, (u32)r16s(0x06023592u));
                    w16s(0x06023592u, (u32)n_);
                    (s32)SND_SetSeqVl((u32)0, (u32)127, (u32)0);
                    (s32)SND_StartSeq((u32)0, (u32)1, (u32)n_, (u32)0);
                    w16s(0x06022510u, (u32)96);
                }
                w16s(0x0602363Cu, (u32)w16s(0x06022082u, (u32)(-1)));
            }
        }
    }
    else
    {
        w16s(0x06023612u, (u32)w16s(0x060235DEu, (u32)0));
    }
    (s32)slPushMatrix();
    for ((i_ = 0); (i_ < 2); (t3 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t3))
    {
        (k_ = (s16)i_);
        if ((((u16)r16s((u32)((u32)0x06023450u + (u32)i_ * 20u))) > ((u16)r16s((u32)((u32)0x06023450u + (u32)((s32)((u32)i_ + (u32)4)) * 20u)))))
        {
            (k_ = (s16)((s32)((u32)i_ + (u32)4)));
        }
        if ((((u16)r16s((u32)((u32)0x06023500u + (u32)i_ * 8u))) > ((u16)r16s((u32)((u32)0x06023450u + (u32)k_ * 20u)))))
        {
            w16s((u32)((u32)0x06023500u + (u32)i_ * 8u), (u32)r16s((u32)((u32)0x06023450u + (u32)k_ * 20u)));
            w16s(((u32)((u32)0x06023500u + (u32)i_ * 8u) + 2u), (u32)r16s(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 2u)));
            w8u(((u32)((u32)0x06023500u + (u32)i_ * 8u) + 4u), (u32)r8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 4u)));
            w8u(((u32)((u32)0x06023500u + (u32)i_ * 8u) + 5u), (u32)r8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 5u)));
            if (r8u(((u32)((u32)0x06023450u + (u32)k_ * 20u) + 7u)))
            {
                (t4 = (u32)((u8)main_sound_pan_at((u32)((u32)((u32)0x06023450u + (u32)k_ * 20u) + 8u))), w8u(((u32)((u32)0x06023500u + (u32)i_ * 8u) + 6u), t4));
            }
            else
            {
                w8u(((u32)((u32)0x06023500u + (u32)i_ * 8u) + 6u), (u32)128);
            }
        }
        (t5 = (u32)w16s((u32)((u32)0x06023450u + (u32)((s32)((u32)i_ + (u32)4)) * 20u), (u32)(-1)), w16s((u32)((u32)0x06023450u + (u32)i_ * 20u), t5));
    }
    (s32)slPopMatrix();
    for ((i_ = 6); (i_ < 8); (t6 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t6))
    {
        SND_GetSeqStat((u32)(fp + 16u), (u32)i_);
        if (((r16u((u32)((u32)(fp + 16u))) == 0) && (r16s((u32)((u32)0x06023580u + (u32)i_ * 2u)) & 255)))
        {
            w16s((u32)((u32)0x06023580u + (u32)i_ * 2u), (u32)(-1));
        }
        (c_ = (s16)(r16s((u32)((u32)0x06023580u + (u32)i_ * 2u)) & 255));
        if ((c_ <= 254))
        {
            (t7 = (u32)c_, (c_ = (s16)((s32)((u32)c_ + (u32)1))), (s16)t7);
        }
        w16s((u32)((u32)0x06023580u + (u32)i_ * 2u), (u32)(c_ | (r16s((u32)((u32)0x06023580u + (u32)i_ * 2u)) & 65280)));
    }
    for ((i_ = 0); (i_ < 2); (t8 = (u32)i_, (i_ = (s16)((s32)((u32)i_ + (u32)1))), (s16)t8))
    {
        if (((((s32)((u32)r16s(0x06022078u) + (u32)i_)) & 1) == 0))
        {
            (k_ = (s16)((s32)((u32)i_ + (u32)6)));
            if ((r16s((u32)((u32)0x06023500u + (u32)i_ * 8u)) >= 0))
            {
                if ((((u16)r16s((u32)((u32)0x06023580u + (u32)k_ * 2u))) > ((u16)(r16s((u32)((u32)0x06023500u + (u32)i_ * 8u)) & 65280))))
                {
                    if ((r8u(0x25A004E0u) == 0))
                    {
                        if ((r16s(0x060235DEu) == 0))
                        {
                            main_sound_send((u32)k_, (u32)((u32)((u32)0x06023500u + (u32)i_ * 8u)));
                        }
                        w16s((u32)((u32)0x06023580u + (u32)k_ * 2u), (u32)(r16s((u32)((u32)0x06023500u + (u32)i_ * 8u)) & 65280));
                        w16s((u32)((u32)0x06023500u + (u32)i_ * 8u), (u32)(-1));
                    }
                }
                else
                {
                    w16s((u32)((u32)0x06023500u + (u32)i_ * 8u), (u32)(-1));
                }
            }
        }
    }
    (t9 = 0x06022078u, t10 = (u32)r16s(t9), w16s(t9, (u32)((s32)((u32)((s16)t10) + (u32)1))), (s16)t10);
    if ((r16s(0x06022510u) > 0))
    {
        (t11 = 0x06022510u, t12 = (u32)r16s(t11), w16s(t11, (u32)((s32)((u32)((s16)t12) - (u32)1))), (s16)t12);
    }
    else
    {
        w16s(0x06022510u, (u32)0);
    }
    guest_sp = fp + 24u;
    return 0;
}

/* 06006F04 */
u32 main_voice_init(void)
{
    (s32)PCM_Init();
    w32u(0x06023F34u, (u32)0);
    w32s(0x06023F04u, (u32)0);
    w32u(0x06023F20u, (u32)0x06023B60u);
    w32u(0x06023F24u, 0x260BA000u);
    w32s(0x06023F28u, (u32)24576);
    w32u(0x06023F2Cu, 0x25A7E000u);
    w32s(0x06023F30u, (u32)8192);
    PCM_SetErrFunc((u32)0x06006FECu, (u32)0);
    w16s(0x06023F3Au, (u32)w16s(0x06023F38u, (u32)w16s(0x06023F16u, (u32)0)));
    w16s(0x06023F18u, (u32)w16s(0x06023F12u, (u32)w16s(0x06023F14u, (u32)0)));
    w16s(0x06023B34u, (u32)w32s(0x06023F00u, (u32)w32s(0x06023F08u, (u32)w32s(0x06023B30u, (u32)0))));
    w32s(0x06023F3Cu, (u32)0);
    return 0;
}

/* 06006FC4 */
u32 main_voice_pcm_task(void)
{
    if (r32u(0x06023F34u))
    {
        PCM_Task((u32)r32u(0x06023F34u));
    }
    return 0;
}

/* 06006FEC */
u32 main_voice_pcm_error(void)
{
    return 0;
}

/* 06006FF8 */
u32 main_voice_pcm_stop(u32 a0)
{
    u32 movie_ = 0;
    s32 state_ = 0;
    (movie_ = (u32)a0);
    if (movie_)
    {
        PCM_Stop((u32)movie_);
        do
        {
            PCM_Task((u32)movie_);
            (state_ = (s32)PCM_GetPlayStatus((u32)movie_));
        }
        while (((state_ != (-1)) && (state_ != 5)));
        PCM_DestroyMemHandle((u32)movie_);
        (movie_ = 0u);
    }
    w32s(0x06023F08u, (u32)w32s(0x06023B30u, (u32)w32s(0x06023F3Cu, (u32)0)));
    return (u32)movie_;
    return 0;
}

/* 06007068 */
u32 main_voice_open(u32 a0)
{
    u32 name_ = 0, from_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14;
    (name_ = (u32)a0);
    do
    {
        w32s(0x060235ECu, (u32)((s32)main_open_file((u32)name_)));
    }
    while ((!r32s(0x060235ECu)));
    (s32)main_set_cd_buffer_dma((u32)r32s(0x060235ECu), (u32)16777216, (u32)16777216);
    do
    {
    }
    while ((((s32)GFS_Fread((u32)r32s(0x060235ECu), (u32)1, (u32)0x060B8000u, (u32)4096)) < 0));
    (from_ = 0x060B8000u);
    w16u(0x06023F10u, (u32)0);
    while ((r32s((u32)from_) > 0))
    {
        (t3 = (u32)r32s((u32)(t2 = (u32)from_, (from_ = ((u32)from_ + 4u)), (u32)t2)), w32s((u32)((u32)0x06023F40u + (u32)r16u(0x06023F10u) * 16u), t3));
        (t6 = (u32)r32s((u32)(t5 = (u32)from_, (from_ = ((u32)from_ + 4u)), (u32)t5)), w32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F10u) * 16u) + 4u), t6));
        (t9 = (u32)r32s((u32)(t8 = (u32)from_, (from_ = ((u32)from_ + 4u)), (u32)t8)), w32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F10u) * 16u) + 8u), t9));
        (t12 = (u32)r32s((u32)(t11 = (u32)from_, (from_ = ((u32)from_ + 4u)), (u32)t11)), w32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F10u) * 16u) + 12u), t12));
        (t13 = 0x06023F10u, t14 = (u32)r16u(t13), w16u(t13, (u32)((s32)((u32)((u16)t14) + (u32)1))), (u16)t14);
    }
    w16s(0x06023F3Au, (u32)w16u(0x06023F38u, (u32)w16s(0x06023F16u, (u32)0)));
    w16u((u32)((u32)0x06023F18u), (u32)w16s(0x06023F12u, (u32)w16s(0x06023F14u, (u32)0)));
    w16u(0x06023B34u, (u32)w32s(0x06023F00u, (u32)w32s(0x06023F08u, (u32)w32s(0x06023B30u, (u32)0))));
    w32s(0x06023F3Cu, (u32)0);
    return (u32)((s16)r16u(0x06023F10u));
    return 0;
}

/* 0600716C */
u32 main_voice_close(void)
{
    w32s(0x06023F34u, (u32)((s32)main_voice_pcm_stop((u32)r32s(0x06023F34u))));
    w32s(0x06023F34u, (u32)0);
    w16s(0x06023F3Au, (u32)w16u(0x06023F38u, (u32)w16s(0x06023F16u, (u32)w16u((u32)((u32)0x06023F18u), (u32)w16s(0x06023F12u, (u32)0)))));
    w16u(0x06023B34u, (u32)w32s(0x06023F00u, (u32)w32s(0x06023F08u, (u32)w32s(0x06023B30u, (u32)0))));
    w32s(0x06023F3Cu, (u32)0);
    w32s(0x060235ECu, (u32)((s32)main_close_file((u32)r32s(0x060235ECu))));
    return 0;
}

/* 060071FC */
u32 main_voice_task(void)
{
    const u32 fp = guest_sp -= 8u;
    u32 to_ = 0;
    s32 time_ = 0, done_ = 0, size_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
    u32 t21, t22, t23, t24, t25, t26;
    w32s(0x06023F3Cu, (u32)0);
    if ((r16s(0x06023F3Au) && r32s(0x060235ECu)))
    {
        switch (r16s(0x06023F14u))
        {
            case 0:
                if (r32u((u32)((u32)0x06023F34u)))
                {
                    PCM_Stop((u32)r32u((u32)((u32)0x06023F34u)));
                }
                (s32)GFS_NwStop((u32)r32s(0x060235ECu));
                (s32)GFS_NwExecOne((u32)r32s(0x060235ECu));
                (t1 = 0x06023F14u, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
                break;
                ;
            case 1:
                if (r32u((u32)((u32)0x06023F34u)))
                {
                    break;
                }
                if ((r16s(0x06023F3Au) < 0))
                {
                    w16s(0x06023F14u, (u32)0);
                    w16s(0x06023F3Au, (u32)0);
                    { return guest_sp = fp + 8u, 0u; }
                }
                (t3 = 0x06023F14u, t4 = (u32)r16s(t3), w16s(t3, (u32)((s32)((u32)((s16)t4) + (u32)1))), (s16)t4);
                ;
            case 2:
                GFS_NwGetStat((u32)r32s(0x060235ECu), (u32)(fp + 0u), (u32)(fp + 4u));
                if (r32s((fp + 0u)))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                w16s(0x06023F16u, (u32)1);
                w16u(0x06023B34u, (u32)0);
                w32u((u32)((u32)0x06023F00u), (u32)0);
                w32s(0x06023F08u, (u32)r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 12u)));
                w32s(0x06023B30u, (u32)(r32s(0x06023F08u) / 367));
                (t5 = 0x06023F14u, t6 = (u32)r16s(t5), w16s(t5, (u32)((s32)((u32)((s16)t6) + (u32)1))), (s16)t6);
                ;
            case 3:
                if ((((s32)GFS_Seek((u32)r32s(0x060235ECu), (u32)r32s((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u)), (u32)0)) < 0))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                (t7 = 0x06023F14u, t8 = (u32)r16s(t7), w16s(t7, (u32)((s32)((u32)((s16)t8) + (u32)1))), (s16)t8);
                ;
            case 4:
                if ((((s32)GFS_NwCdRead((u32)r32s(0x060235ECu), (u32)r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 4u)))) < 0))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                (t9 = 0x06023F14u, t10 = (u32)r16s(t9), w16s(t9, (u32)((s32)((u32)((s16)t10) + (u32)1))), (s16)t10);
                ;
            case 5:
                (size_ = r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 8u)));
                if ((size_ < 8192))
                {
                    (size_ = 8192);
                }
                if ((((s32)GFS_NwFread((u32)r32s(0x060235ECu), (u32)4, (u32)638296064, (u32)size_)) < 0))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                (t11 = 0x06023F14u, t12 = (u32)r16s(t11), w16s(t11, (u32)((s32)((u32)((s16)t12) + (u32)1))), (s16)t12);
                { return guest_sp = fp + 8u, 0u; }
                ;
            case 6:
                (s32)GFS_NwExecOne((u32)r32s(0x060235ECu));
                GFS_NwGetStat((u32)r32s(0x060235ECu), (u32)(fp + 0u), (u32)(fp + 4u));
                (done_ = 0);
                if ((r32s((fp + 0u)) == 1))
                {
                    if ((r32s((fp + 4u)) >= r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 8u))))
                    {
                        w32u((u32)((u32)0x06023F00u), (u32)r32s((fp + 4u)));
                        (s32)GFS_NwStop((u32)r32s(0x060235ECu));
                        (s32)GFS_NwExecOne((u32)r32s(0x060235ECu));
                        w16s(0x06023F16u, (u32)0);
                        (t13 = 0x06023F14u, t14 = (u32)r16s(t13), w16s(t13, (u32)((s32)((u32)((s16)t14) + (u32)1))), (s16)t14);
                        (done_ = 1);
                    }
                    else
                    {
                        if ((r32s((fp + 4u)) >= 8192))
                        {
                            w32u((u32)((u32)0x06023F00u), (u32)8192);
                            (t15 = 0x06023F14u, t16 = (u32)r16s(t15), w16s(t15, (u32)((s32)((u32)((s16)t16) + (u32)1))), (s16)t16);
                            (t17 = (u32)done_, (done_ = (s32)((u32)done_ + (u32)1)), (s32)t17);
                        }
                    }
                }
                else
                {
                    if ((!r32s((fp + 0u))))
                    {
                        w32u((u32)((u32)0x06023F00u), (u32)r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 8u)));
                        (s32)GFS_NwStop((u32)r32s(0x060235ECu));
                        (s32)GFS_NwExecOne((u32)r32s(0x060235ECu));
                        w16s(0x06023F16u, (u32)0);
                        (t18 = 0x06023F14u, t19 = (u32)r16s(t18), w16s(t18, (u32)((s32)((u32)((s16)t19) + (u32)1))), (s16)t19);
                        (t20 = (u32)done_, (done_ = (s32)((u32)done_ + (u32)1)), (s32)t20);
                    }
                }
                if ((!done_))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                ;
            case 7:
                if (((t21 = 0x06023F18u, w16s(t21, (u32)((s32)((u32)r16s(t21) - (u32)r8s(0x060FFC12u))))) > 0))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                w32s((u32)((u32)0x06023F20u + 12u), (u32)r32s((u32)((u32)0x06021A50u + (u32)r16s(0x06022080u) * 8u)));
                w32s((u32)((u32)0x06023F20u + 16u), (u32)r32s(((u32)((u32)0x06021A50u + (u32)r16s(0x06022080u) * 8u) + 4u)));
                w32u((u32)((u32)0x06023F34u), (u32)((u32)PCM_CreateMemHandle((u32)0x06023F20u)));
                PCM_NotifyWriteSize((u32)r32u((u32)((u32)0x06023F34u)), (u32)r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 8u)));
                PCM_SetVolume((u32)r32u((u32)((u32)0x06023F34u)), (u32)6);
                PCM_Start((u32)r32u((u32)((u32)0x06023F34u)));
                (t22 = 0x06023F14u, t23 = (u32)r16s(t22), w16s(t22, (u32)((s32)((u32)((s16)t23) + (u32)1))), (s16)t23);
                ;
            case 8:
                main_voice_pcm_task();
                w32s((fp + 0u), (u32)((s32)PCM_GetPlayStatus((u32)r32u((u32)((u32)0x06023F34u)))));
                if (((r32s((fp + 0u)) != 2) && (r32s((fp + 0u)) != 4)))
                {
                    { return guest_sp = fp + 8u, 0u; }
                }
                w16s(0x06023F12u, (u32)1);
                w16s(0x06023F18u, (u32)0);
                w16u(0x06023B34u, (u32)2);
                w16s(0x06023F3Au, (u32)0);
                w16s(0x06023F14u, (u32)0);
                { return guest_sp = fp + 8u, 0u; }
                ;
        }
    }
    if ((!r16s(0x06023F3Au)))
    {
        (time_ = 0);
        if (r32u((u32)((u32)0x06023F34u)))
        {
            (time_ = (s32)PCM_GetTime((u32)r32u((u32)((u32)0x06023F34u))));
        }
        w32s(0x06023F3Cu, (u32)time_);
        if (((r32s(0x060235ECu) && r16s(0x06023F16u)) && (r16s(0x06023F12u) > 0)))
        {
            w32s((fp + 4u), (u32)((time_ >> 12) % 6));
            if (((r16u(0x06023B34u) % 6) != r32s((fp + 4u))))
            {
                if ((((u32)r32u((u32)((u32)0x06023F00u))) < ((u32)r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 8u)))))
                {
                    (size_ = (s32)(((u32)((s32)((u32)r32s(((u32)((u32)0x06023F40u + (u32)r16u(0x06023F38u) * 16u) + 4u)) * (u32)2048))) - ((u32)r32u((u32)((u32)0x06023F00u)))));
                    if ((size_ > 4096))
                    {
                        (size_ = 4096);
                    }
                    (to_ = (0x260BA000u + (u32)((s32)((u32)(r16u(0x06023B34u) % 6) * (u32)4096))));
                    (size_ = (s32)GFS_Fread((u32)r32s(0x060235ECu), (u32)2, (u32)to_, (u32)size_));
                    if ((size_ >= 0))
                    {
                        (t24 = (u32)((u32)0x06023F00u), w32u(t24, (u32)(((u32)r32u(t24)) + ((u32)size_))));
                        (t25 = 0x06023B34u, t26 = (u32)r16u(t25), w16u(t25, (u32)((s32)((u32)((u16)t26) + (u32)1))), (u16)t26);
                    }
                }
                else
                {
                    (s32)GFS_NwStop((u32)r32s(0x060235ECu));
                    w16s(0x06023F16u, (u32)0);
                }
            }
        }
    }
    if ((r16s(0x06023F12u) > 0))
    {
        main_voice_pcm_task();
    }
    if (r32u((u32)((u32)0x06023F34u)))
    {
        w32s((fp + 0u), (u32)((s32)PCM_GetPlayStatus((u32)r32u((u32)((u32)0x06023F34u)))));
        if (((r32s((fp + 0u)) != 2) && (r32s((fp + 0u)) != 4)))
        {
            if (r16s(0x06023F16u))
            {
                if (r32s(0x060235ECu))
                {
                    (s32)GFS_NwStop((u32)r32s(0x060235ECu));
                    (s32)GFS_NwExecOne((u32)r32s(0x060235ECu));
                }
                w16s(0x06023F16u, (u32)0);
            }
            main_voice_pcm_task();
            PCM_DestroyMemHandle((u32)r32u((u32)((u32)0x06023F34u)));
            w32u((u32)((u32)0x06023F34u), (u32)0);
            w32s(0x06023F08u, (u32)w32s(0x06023B30u, (u32)(time_ = 0)));
            w32s(0x06023F3Cu, (u32)0);
            w16s(0x06023F12u, (u32)0);
        }
    }
    if (r16s(0x06023F3Au))
    {
        w32s(0x06023B30u, (u32)60);
    }
    else
    {
        w32s(0x06023B30u, (u32)(((s32)((u32)r32s(0x06023F08u) - (u32)time_)) / 367));
    }
    guest_sp = fp + 8u;
    return 0;
}

/* 0600777C */
u32 main_voice_play(u32 a0, u32 a1)
{
    u16 number_ = 0;
    s16 frames_to_wait_ = 0;
    (number_ = (u16)a0);
    (frames_to_wait_ = (s16)a1);
    if ((((number_ < r16u(0x06023F10u)) && (!r16s(0x06023616u))) && (!r16s(0x0602343Cu))))
    {
        w16s((u32)((u32)0x06023F38u), (u32)number_);
        w16s(0x06023F3Au, (u32)1);
        w16s(0x06023F14u, (u32)0);
        w16s(0x06023F18u, (u32)frames_to_wait_);
    }
    return 0;
}

/* 060077D8 */
u32 main_voice_stop(void)
{
    w16s((u32)((u32)0x06023F38u), (u32)0);
    w16s(0x06023F3Au, (u32)(-1));
    w16s(0x06023F18u, (u32)0);
    w16s(0x06023F14u, (u32)0);
    return 0;
}

/* 06007804 */
u32 main_voice_status(void)
{
    s32 result_ = 0;
    (result_ = 0);
    if (((r16s(0x06023F12u) > 0) && (r32s(0x06023B30u) > 0)))
    {
        (result_ = 1);
    }
    if (r16s(0x06023F3Au))
    {
        (result_ = (-1));
    }
    return (u32)result_;
    return 0;
}

/* 06007838 */
u32 main_voice_frames_left(void)
{
    return (u32)r32s(0x06023B30u);
    return 0;
}

/* 06007848 */
u32 main_voice_frames_played(void)
{
    s32 voice_samples_played_now_ = 0;
    (voice_samples_played_now_ = 600);
    if (r16s(0x06023F3Au))
    {
        (voice_samples_played_now_ = 0);
    }
    else
    {
        if (r16s(0x06023F12u))
        {
            (voice_samples_played_now_ = (r32s(0x06023F3Cu) / 367));
        }
    }
    return (u32)voice_samples_played_now_;
    return 0;
}

/* 060078B8 */
u32 main_cd_music_play(u32 a0)
{
    const u32 fp = guest_sp -= 32u;
    s32 which_ = 0;
    (which_ = (s32)a0);
    library(0x06014DA4u, (3), (u32)((u32)(fp + 0u)), (u32)((u32)0x06007898u), (u32)((u32)32));
    main_cd_music_stop();
    if (r16u(0x06023610u))
    {
        (s32)SND_SetCdDaPan((u32)(-15), (u32)15);
        (s32)SND_SetCdDaLev((u32)6, (u32)6);
    }
    else
    {
        (s32)SND_SetCdDaPan((u32)0, (u32)0);
        (s32)SND_SetCdDaLev((u32)5, (u32)5);
    }
    w32s(0x0602353Cu, (u32)((s32)main_open_file((u32)((u32)(fp + 0u) + (u32)((s32)((u32)((s32)((u32)which_ * (u32)4)) * (u32)4))))));
    (s32)GFS_NwFread((u32)r32s(0x0602353Cu), (u32)65536, (u32)0x060B8000u, (u32)134217728);
    guest_sp = fp + 32u;
    return 0;
}

/* 0600795C */
u32 main_cd_music_task(void)
{
    s32 most_ = 0, level_ = 0;
    u32 t1, t2;
    if ((r16s(0x06023F0Eu) >= 0))
    {
        (t1 = 0x06023F0Cu, t2 = (u32)r16s(t1), w16s(t1, (u32)((s32)((u32)((s16)t2) + (u32)1))), (s16)t2);
        if ((r16s(0x06023F0Cu) > r16s(0x06023F0Eu)))
        {
            w16s(0x06023F0Cu, (u32)r16s(0x06023F0Eu));
        }
        (most_ = (r16u(0x06023610u) ? 393216 : 327680));
        (level_ = (s32)slDivFX((u32)((s32)((u32)r16s(0x06023F0Eu) << 16)), (u32)((s32)((u32)((s32)((u32)r16s(0x06023F0Eu) - (u32)r16s(0x06023F0Cu))) << 16))));
        (level_ = (s32)((s16)(((s32)slMulFX((u32)most_, (u32)level_)) >> 16)));
        (s32)SND_SetCdDaLev((u32)level_, (u32)level_);
        if ((r16s(0x06023F0Cu) == r16s(0x06023F0Eu)))
        {
            w16s(0x06023F0Eu, (u32)(-1));
        }
    }
    if (r32s(0x0602353Cu))
    {
        (s32)GFS_NwExecOne((u32)r32s(0x0602353Cu));
    }
    return 0;
}

/* 06007A0C */
u32 main_cd_music_fade_out(u32 a0)
{
    s16 frames_ = 0;
    (frames_ = (s16)a0);
    w16s(0x06023F0Eu, (u32)frames_);
    w16s(0x06023F0Cu, (u32)0);
    return 0;
}

/* 06007A28 */
u32 main_cd_music_stop(void)
{
    w16s(0x06023F0Eu, (u32)(-1));
    w16s(0x06023F0Cu, (u32)0);
    if (r32s(0x0602353Cu))
    {
        (s32)main_close_file((u32)r32s(0x0602353Cu));
    }
    w32s(0x0602353Cu, (u32)0);
    return 0;
}

/* 06007A68 */
u32 main_backup_init(void)
{
    (s32)slRequestCommand((u32)12, (u32)0);
    call_at((u32)r32u((u32)((u32)0x06000358u)), (u32)0x060AC000u, (u32)0x060AA000u, (u32)0x06024740u, 0u, 0u, 0u, 0u, 0u);
    (s32)slRequestCommand((u32)11, (u32)0);
    (s32)slRequestCommand((u32)13, (u32)0);
    return 0;
}

/* 06007AB0 */
u32 main_set_current_save(u32 a0)
{
    s16 number_ = 0;
    u32 p_ = 0;
    s32 i_ = 0, save_files_now_ = 0;
    u32 t1;
    (number_ = (s16)a0);
    (i_ = 0);
    (save_files_now_ = (s32)((u32)0x06024750u));
    for (; (i_ <= 3); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (p_ = (u32)((s32)((u32)((s32)((u32)((s32)((u32)i_ * (u32)8)) + (u32)save_files_now_)) + (u32)6)));
        w16s((u32)p_, (u32)0);
        if ((i_ == number_))
        {
            w16s((u32)p_, (u32)1);
        }
    }
    return 0;
}

/* 06007AE4 */
u32 main_reset_save(void)
{
    s32 i_ = 0;
    u32 t1, t2;
    (s32)main_reset_rankings();
    for ((i_ = 0); (i_ <= 6); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        w8u((u32)((u32)((u32)0x06023608u) + (u32)i_), (u32)0);
        w16s((u32)((u32)0x06023420u + (u32)i_ * 2u), (u32)0);
    }
    for ((i_ = 0); (i_ <= 21); (t2 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t2))
    {
        w16s((u32)((u32)0x060235A0u + (u32)i_ * 2u), (u32)0);
    }
    w16s(0x06023632u, (u32)0);
    w16u(0x060235E4u, (u32)0);
    w16s(0x06023538u, (u32)1);
    w16u(0x06023610u, (u32)0);
    if ((((u8)((s32)slGetSoundOutput())) == 1))
    {
        w16u(0x06023610u, (u32)1);
    }
    return 0;
}

/* 06007B74 */
u32 main_save_pack(u32 a0)
{
    u32 save_ = 0, to_ = 0, from_ = 0;
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    (save_ = (u32)a0);
    (to_ = (u32)save_);
    (from_ = (u32)0x06021FD0u);
    for ((i_ = 0); (((u32)((u32)i_)) <= ((u32)119)); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (t5 = (u32)r8s((u32)(t4 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t4)), w8s((u32)(t2 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t2), t5));
    }
    for ((i_ = 0); (i_ <= 7); (t6 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t6))
    {
        w8s((u32)((u32)((u32)save_ + 120u) + (u32)i_), (u32)r8s((u32)((u32)0x06023608u + (u32)i_)));
    }
    for ((i_ = 0); (i_ <= 7); (t7 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t7))
    {
        w16s((u32)((u32)((u32)save_ + 128u) + (u32)i_ * 2u), (u32)r16s((u32)((u32)0x06023420u + (u32)i_ * 2u)));
    }
    for ((i_ = 0); (i_ <= 21); (t8 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t8))
    {
        w8s((u32)((u32)((u32)save_ + 144u) + (u32)i_), (u32)r16s((u32)((u32)0x060235A0u + (u32)i_ * 2u)));
    }
    w8u(((u32)save_ + 168u), (u32)r16s(0x06023632u));
    w8u(((u32)save_ + 169u), (u32)r16s(0x06023538u));
    w8u(((u32)save_ + 170u), (u32)r16u(0x06023610u));
    w8u(((u32)save_ + 171u), (u32)r16u(0x060235E4u));
    return (u32)176;
    return 0;
}

/* 06007C38 */
u32 main_save_unpack(u32 a0)
{
    u32 save_ = 0, from_ = 0, to_ = 0;
    s32 i_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8;
    (save_ = (u32)a0);
    (from_ = (u32)save_);
    (to_ = (u32)0x06021FD0u);
    for ((i_ = 0); (((u32)((u32)i_)) <= ((u32)119)); (t1 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t1))
    {
        (t5 = (u32)r8s((u32)(t4 = (u32)from_, (from_ = ((u32)from_ + 1u)), (u32)t4)), w8s((u32)(t2 = (u32)to_, (to_ = ((u32)to_ + 1u)), (u32)t2), t5));
    }
    for ((i_ = 0); (i_ <= 7); (t6 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t6))
    {
        w8s((u32)((u32)0x06023608u + (u32)i_), (u32)r8s((u32)((u32)((u32)save_ + 120u) + (u32)i_)));
    }
    for ((i_ = 0); (i_ <= 7); (t7 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t7))
    {
        w16s((u32)((u32)0x06023420u + (u32)i_ * 2u), (u32)r16s((u32)((u32)((u32)save_ + 128u) + (u32)i_ * 2u)));
    }
    for ((i_ = 0); (i_ <= 21); (t8 = (u32)i_, (i_ = (s32)((u32)i_ + (u32)1)), (s32)t8))
    {
        w16s((u32)((u32)0x060235A0u + (u32)i_ * 2u), (u32)r8s((u32)((u32)((u32)save_ + 144u) + (u32)i_)));
    }
    w16s(0x06023632u, (u32)r8u(((u32)save_ + 168u)));
    w16s(0x06023538u, (u32)r8u(((u32)save_ + 169u)));
    w16u(0x06023610u, (u32)r8u(((u32)save_ + 170u)));
    w16u(0x060235E4u, (u32)r8u(((u32)save_ + 171u)));
    return 0;
}

/* 06007D00 */
u32 main_find_saves(void)
{
    const u32 fp = guest_sp -= 168u;
    s32 size_ = 0, used_ = 0, unused_ = 0, device_ = 0, partition_ = 0, count_ = 0;
    u32 data_ = 0;
    s16 save_ = 0, found_ = 0, bad_ = 0, good_ = 0;
    u32 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    u32 t11, t12, t13;
    main_reset_save();
    (bad_ = 0);
    (size_ = 176);
    for ((device_ = 0); (device_ < 2); (t1 = (u32)device_, (device_ = (s32)((u32)device_ + (u32)1)), (s32)t1))
    {
        if ((((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)12))))), (u32)device_, (u32)size_, (u32)(fp + 0u), 0u, 0u, 0u, 0u, 0u)) == 2))
        {
            (t2 = (u32)bad_, (bad_ = (s16)((s32)((u32)bad_ + (u32)1))), (s16)t2);
            break;
        }
    }
    if (bad_)
    {
        if ((!device_))
        {
            { const u32 result = (u32)(-3); guest_sp = fp + 168u; return result; }
        }
        { const u32 result = (u32)(-4); guest_sp = fp + 168u; return result; }
    }
    (unused_ = (used_ = (-1)));
    for (((save_ = 0), (size_ = 176)); (save_ < 4); (t3 = (u32)save_, (save_ = (s16)((s32)((u32)save_ + (u32)1))), (s16)t3))
    {
        (found_ = 0);
        (data_ = 0x060B8000u);
        w16s((u32)((u32)0x06024750u + (u32)save_ * 8u), (u32)(-1));
        for ((device_ = 0); (device_ < 2); (t4 = (u32)device_, (device_ = (s32)((u32)device_ + (u32)1)), (s32)t4))
        {
            for ((partition_ = 0); (partition_ < r16u(((u32)((u32)0x06024740u + (u32)device_ * 4u) + 2u))); (t5 = (u32)partition_, (partition_ = (s32)((u32)partition_ + (u32)1)), (s32)t5))
            {
                if ((!((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)4))))), (u32)device_, (u32)((u16)partition_), 0u, 0u, 0u, 0u, 0u, 0u))))
                {
                    if ((((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)28))))), (u32)device_, (u32)((u32)((u32)0x06021AA0u + (u32)save_ * 12u)), (u32)4, (u32)(fp + 24u), 0u, 0u, 0u, 0u)) > 0))
                    {
                        (good_ = 0);
                        if ((((u32)r32u(((u32)((u32)(fp + 24u)) + 28u))) == ((u32)size_)))
                        {
                            if ((!((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)20))))), (u32)device_, (u32)((u32)((u32)0x06021AA0u + (u32)save_ * 12u)), (u32)data_, 0u, 0u, 0u, 0u, 0u))))
                            {
                                if ((r32s(((u32)data_ + 172u)) == 1431520512))
                                {
                                    (good_ = 1);
                                    if ((used_ < 0))
                                    {
                                        (used_ = (s32)save_);
                                    }
                                }
                                if ((r32s(((u32)data_ + 172u)) == 1313822035))
                                {
                                    (good_ = 1);
                                    if ((unused_ < 0))
                                    {
                                        (unused_ = (s32)save_);
                                    }
                                }
                            }
                        }
                        if (good_)
                        {
                            w16s(((u32)((u32)0x06024750u + (u32)save_ * 8u) + 2u), (u32)device_);
                            w16u(((u32)((u32)0x06024750u + (u32)save_ * 8u) + 4u), (u32)partition_);
                            w16s((u32)((u32)0x06024750u + (u32)save_ * 8u), (u32)0);
                            (t6 = (u32)found_, (found_ = (s16)((s32)((u32)found_ + (u32)1))), (s16)t6);
                            break;
                        }
                        else
                        {
                            (s32)slRequestCommand((u32)12, (u32)0);
                            if ((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)24))))), (u32)device_, (u32)((u32)((u32)0x06021AA0u + (u32)save_ * 12u)), 0u, 0u, 0u, 0u, 0u, 0u))
                            {
                                w16s(((u32)((u32)0x06024750u + (u32)save_ * 8u) + 2u), (u32)device_);
                                w16u(((u32)((u32)0x06024750u + (u32)save_ * 8u) + 4u), (u32)partition_);
                                w16s((u32)((u32)0x06024750u + (u32)save_ * 8u), (u32)(-2));
                            }
                            (s32)slRequestCommand((u32)11, (u32)0);
                        }
                    }
                }
            }
            if (found_)
            {
                break;
            }
        }
    }
    if ((used_ < 0))
    {
        if ((unused_ < 0))
        {
            (unused_ = 0);
        }
        (used_ = unused_);
    }
    for ((save_ = 0); (save_ < 4); (t7 = (u32)save_, (save_ = (s16)((s32)((u32)save_ + (u32)1))), (s16)t7))
    {
        (found_ = 0);
        if ((r16s((u32)((u32)0x06024750u + (u32)save_ * 8u)) == (-1)))
        {
            for ((device_ = 0); (device_ < 2); (t8 = (u32)device_, (device_ = (s32)((u32)device_ + (u32)1)), (s32)t8))
            {
                for ((partition_ = 0); (partition_ < r16u(((u32)((u32)0x06024740u + (u32)device_ * 4u) + 2u))); (t9 = (u32)partition_, (partition_ = (s32)((u32)partition_ + (u32)1)), (s32)t9))
                {
                    if ((!((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)4))))), (u32)device_, (u32)((u16)partition_), 0u, 0u, 0u, 0u, 0u, 0u))))
                    {
                        (count_ = (s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)12))))), (u32)device_, (u32)size_, (u32)(fp + 0u), 0u, 0u, 0u, 0u, 0u));
                        if (((!count_) && r32s((u32)((u32)(fp + 0u) + 20u))))
                        {
                            w16s(((u32)((u32)0x06024750u + (u32)save_ * 8u) + 2u), (u32)device_);
                            w16u(((u32)((u32)0x06024750u + (u32)save_ * 8u) + 4u), (u32)partition_);
                            w16s((u32)((u32)0x06024750u + (u32)save_ * 8u), (u32)1);
                            (t10 = (u32)found_, (found_ = (s16)((s32)((u32)found_ + (u32)1))), (s16)t10);
                            break;
                        }
                    }
                }
                if (found_)
                {
                    break;
                }
            }
        }
    }
    (bad_ = 0);
    (count_ = 4);
    for ((save_ = 0); (save_ < 4); (t11 = (u32)save_, (save_ = (s16)((s32)((u32)save_ + (u32)1))), (s16)t11))
    {
        if ((r16s((u32)((u32)0x06024750u + (u32)save_ * 8u)) < 0))
        {
            (t12 = (u32)count_, (count_ = (s32)((u32)count_ - (u32)1)), (s32)t12);
        }
        if ((r16s((u32)((u32)0x06024750u + (u32)save_ * 8u)) == (-2)))
        {
            (t13 = (u32)bad_, (bad_ = (s16)((s32)((u32)bad_ - (u32)1))), (s16)t13);
        }
    }
    if ((count_ > 0))
    {
        { const u32 result = (u32)used_; guest_sp = fp + 168u; return result; }
    }
    if ((bad_ < 0))
    {
        { const u32 result = (u32)(-2); guest_sp = fp + 168u; return result; }
    }
    { const u32 result = (u32)(-1); guest_sp = fp + 168u; return result; }
    guest_sp = fp + 168u;
    return 0;
}

/* 06008158 */
u32 main_save_write_file(u32 a0, u32 a1, u32 a2, u32 a3)
{
    const u32 fp = guest_sp -= 8u;
    s32 device_ = 0, result_ = 0;
    u32 file_ = 0, data_ = 0, time_ = 0;
    u8 how_ = 0;
    u32 t1;
    (device_ = (s32)a0);
    (file_ = (u32)a1);
    (data_ = (u32)a2);
    (how_ = (u8)a3);
    if ((!r32u(((u32)file_ + 24u))))
    {
        (time_ = ((u32)r32u(0x0601C634u) + 4u));
        w8u((fp + 0u), (u32)((s32)((u32)((s32)library(0x0601E73Cu, (1), (u32)((u32)r16u((u32)time_)))) + (u32)68)));
        w8u((fp + 1u), (u32)(r8u(((u32)time_ + 2u)) & 15));
        w8u((fp + 5u), (u32)(r8u(((u32)time_ + 2u)) >> 4));
        w8u((fp + 2u), (u32)((s32)library(0x0601E73Cu, (1), (u32)((u32)r8u(((u32)time_ + 3u))))));
        w8u((fp + 3u), (u32)((s32)library(0x0601E73Cu, (1), (u32)((u32)r8u(((u32)time_ + 4u))))));
        w8u((fp + 4u), (u32)((s32)library(0x0601E73Cu, (1), (u32)((u32)r8u(((u32)time_ + 5u))))));
        (t1 = (u32)((s32)call_at((u32)((u32)r32s((u32)((u32)((s32)((u32)r32s(0x06000354u) + (u32)40))))), (u32)(fp + 0u), 0u, 0u, 0u, 0u, 0u, 0u, 0u)), w32u(((u32)file_ + 24u), t1));
    }
    slRequestCommand((u32)12, (u32)0);
    (result_ = (s32)call_at((u32)((u32)r32s((u32)((u32)((s32)((u32)r32s(0x06000354u) + (u32)16))))), (u32)device_, (u32)file_, (u32)data_, (u32)how_, 0u, 0u, 0u, 0u));
    slRequestCommand((u32)11, (u32)0);
    { const u32 result = (u32)result_; guest_sp = fp + 8u; return result; }
    guest_sp = fp + 8u;
    return 0;
}

/* 06008238 */
u32 main_save_game(void)
{
    const u32 fp = guest_sp -= 64u;
    s32 size_ = 0, result_ = 0;
    if ((r16s((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u)) < 0))
    {
        { const u32 result = (u32)0; guest_sp = fp + 64u; return result; }
    }
    (size_ = (s32)main_save_pack((u32)0x060B8000u));
    w32s(0x060B80ACu, (u32)1313822035);
    if (r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 6u)))
    {
        w32s(0x060B80ACu, (u32)1431520512);
    }
    library(0x06014E40u, (3), (u32)((u32)(fp + 24u)), (u32)((u32)((u32)((u32)0x06021AA0u + (u32)r16s(0x060234FEu) * 12u))), (u32)((u32)11));
    library(0x06014E40u, (3), (u32)((u32)(fp + 36u)), (u32)((u32)0x0600822Cu), (u32)((u32)10));
    w8u((fp + 47u), (u32)1);
    w32u((fp + 52u), (u32)size_);
    w32u((fp + 48u), (u32)0);
    (s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)4))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 2u)), (u32)r16u(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 4u)), 0u, 0u, 0u, 0u, 0u, 0u);
    (result_ = (s32)main_save_write_file((u32)r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 2u)), (u32)(fp + 24u), (u32)0x060B8000u, (u32)0));
    if ((!result_))
    {
        (result_ = (s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)32))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 2u)), (u32)((u32)((u32)0x06021AA0u + (u32)r16s(0x060234FEu) * 12u)), (u32)0x060B8000u, 0u, 0u, 0u, 0u, 0u));
        if ((!result_))
        {
            w16s((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u), (u32)0);
        }
    }
    { const u32 result = (u32)((s16)result_); guest_sp = fp + 64u; return result; }
    guest_sp = fp + 64u;
    return 0;
}

/* 06008374 */
u32 main_load_game(void)
{
    const u32 fp = guest_sp -= 144u;
    s32 result_ = 0;
    u32 save_ = 0;
    if (r16s((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u)))
    {
        { const u32 result = (u32)0; guest_sp = fp + 144u; return result; }
    }
    (result_ = (-1));
    (s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)4))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 2u)), (u32)r16u(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 4u)), 0u, 0u, 0u, 0u, 0u, 0u);
    if ((((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)28))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 2u)), (u32)((u32)((u32)0x06021AA0u + (u32)r16s(0x060234FEu) * 12u)), (u32)4, (u32)(fp + 0u), 0u, 0u, 0u, 0u)) > 0))
    {
        if ((((u32)r32u(((u32)((u32)(fp + 0u)) + 28u))) == ((u32)176)))
        {
            if ((!((s32)call_at((u32)((u32)r32s((u32)((u32)(((u32)r32u(0x06000354u)) + ((u32)20))))), (u32)r16s(((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u) + 2u)), (u32)((u32)((u32)0x06021AA0u + (u32)r16s(0x060234FEu) * 12u)), 0x60B8000u, 0u, 0u, 0u, 0u, 0u))))
            {
                if (((r32s(0x060B80ACu) == 1431520512) || (r32s(0x060B80ACu) == 1313822035)))
                {
                    (result_ = 0);
                    main_save_unpack(0x60B8000u);
                }
            }
        }
        if (result_)
        {
            w16s((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u), (u32)(-2));
        }
    }
    else
    {
        w16s((u32)((u32)0x06024750u + (u32)r16s(0x060234FEu) * 8u), (u32)1);
        (result_ = 0);
    }
    { const u32 result = (u32)((s16)result_); guest_sp = fp + 144u; return result; }
    guest_sp = fp + 144u;
    return 0;
}

/* 07C00000 */
u32 main_mix(u32 a0, u32 a1, u32 a2)
{
    s32 from_ = 0, to_ = 0, part_ = 0;
    (from_ = (s32)a0);
    (to_ = (s32)a1);
    (part_ = (s32)a2);
    return (u32)((s32)((u32)((s32)((u32)((s32)((u32)to_ - (u32)from_)) * (u32)part_)) + (u32)((s32)((u32)from_ << 8))));
    return 0;
}
