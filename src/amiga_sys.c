#ifdef __AMIGA__

#include "amigabasic.h"
#include "gfx.h"

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/icon.h>
#include <dos/dos.h>
#include <dos/dosextens.h>
#include <exec/memory.h>
#include <workbench/startup.h>
#include <workbench/workbench.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* AmigaDOS version and stack cookies */
const char amigabasic_ver_cookie[]   = "$VER: AmigaBasic " AB_VERSION " (" AB_DATE ") Amiga 68060 RTG/AGA";
const char amigabasic_stack_cookie[] = "$STACK:262144";
unsigned long __stack = 262144;

static BPTR orig_dir_lock = 0;
static int orig_dir_saved = 0;

void ab_sys_init(void)
{
    if (!orig_dir_saved && DOSBase) {
        BPTR lock = CurrentDir(0);
        if (lock) {
            orig_dir_lock = DupLock(lock);
            CurrentDir(lock);
            orig_dir_saved = 1;
        }
    }
}

void ab_sys_shutdown(void)
{
    if (orig_dir_saved && DOSBase && orig_dir_lock) {
        BPTR prev = CurrentDir(orig_dir_lock);
        if (prev) UnLock(prev);
        orig_dir_lock = 0;
        orig_dir_saved = 0;
    }
}

int ab_sys_check_ctrl_c(void)
{
    return (SetSignal(0L, SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C) != 0;
}

void ab_sys_sleep_ms(uint32_t ms)
{
    LONG ticks = (LONG)((ms + 19U) / 20U);
    if (ticks <= 0) ticks = 1;
    while (ticks > 0) {
        LONG slice = ticks > 5 ? 5 : ticks;
        Delay(slice);
        ticks -= slice;
        if (ab_sys_check_ctrl_c()) break;
    }
}

int ab_sys_shell(const char *cmd)
{
    if (!cmd || !DOSBase) return -1;
    return Execute((CONST_STRPTR)cmd, 0, 0) ? 0 : (int)IoErr();
}

int ab_sys_getcwd(char *buf, size_t cap)
{
    if (!buf || cap == 0) return -1;
    if (DOSBase) {
        BPTR lock = CurrentDir(0);
        if (lock) {
            BOOL ok = NameFromLock(lock, (STRPTR)buf, (LONG)cap);
            CurrentDir(lock);
            if (ok) return 0;
        }
    }
    buf[0] = '\0';
    return 0;
}

int ab_sys_chdir(const char *path)
{
    BPTR lock, old_lock;
    if (!path || !DOSBase) return -1;
    lock = Lock((CONST_STRPTR)path, ACCESS_READ);
    if (!lock) return -1;
    old_lock = CurrentDir(lock);
    if (old_lock && old_lock != orig_dir_lock) {
        UnLock(old_lock);
    }
    return 0;
}

int ab_sys_list_dir(const char *path,
                    void (*cb)(void *ctx, const char *name, int is_dir, uint32_t size),
                    void *ctx)
{
    BPTR lock;
    struct FileInfoBlock *fib;
    if (!DOSBase || !cb) return -1;
    lock = Lock((CONST_STRPTR)(path && *path ? path : ""), ACCESS_READ);
    if (!lock) return -1;
    fib = (struct FileInfoBlock *)AllocDosObject(DOS_FIB, NULL);
    if (!fib) {
        UnLock(lock);
        return -1;
    }
    if (Examine(lock, fib)) {
        if (fib->fib_DirEntryType > 0) {
            while (ExNext(lock, fib)) {
                cb(ctx, (const char *)fib->fib_FileName,
                   fib->fib_DirEntryType > 0 ? 1 : 0,
                   (uint32_t)fib->fib_Size);
            }
        } else {
            cb(ctx, (const char *)fib->fib_FileName, 0, (uint32_t)fib->fib_Size);
        }
    }
    FreeDosObject(DOS_FIB, fib);
    UnLock(lock);
    return 0;
}

int ab_sys_file_exists(const char *path)
{
    BPTR lock;
    if (!path || !*path || !DOSBase) return 0;
    lock = Lock((CONST_STRPTR)path, ACCESS_READ);
    if (lock) {
        UnLock(lock);
        return 1;
    }
    return 0;
}

uint32_t ab_sys_free_mem(void)
{
    return (uint32_t)AvailMem(MEMF_ANY);
}

double ab_sys_timer(void)
{
    struct DateStamp ds;
    if (!DOSBase) return 0.0;
    DateStamp(&ds);
    return (double)ds.ds_Minute * 60.0 + (double)ds.ds_Tick / 50.0;
}

static int is_leap_year(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

void ab_sys_date_str(char *buf, size_t cap)
{
    struct DateStamp ds;
    int days, year = 1978, month = 1, mday;
    static const int mdays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if (!buf || cap == 0) return;
    if (!DOSBase) {
        snprintf(buf, cap, "01-01-1978");
        return;
    }
    DateStamp(&ds);
    days = (int)ds.ds_Days;
    while (days >= (is_leap_year(year) ? 366 : 365)) {
        days -= is_leap_year(year) ? 366 : 365;
        year++;
    }
    while (month <= 12) {
        int dim = mdays[month - 1];
        if (month == 2 && is_leap_year(year)) dim = 29;
        if (days < dim) break;
        days -= dim;
        month++;
    }
    mday = days + 1;
    snprintf(buf, cap, "%02d-%02d-%04d", month, mday, year);
}

void ab_sys_time_str(char *buf, size_t cap)
{
    struct DateStamp ds;
    int h, m, s;
    if (!buf || cap == 0) return;
    if (!DOSBase) {
        snprintf(buf, cap, "00:00:00");
        return;
    }
    DateStamp(&ds);
    h = (int)(ds.ds_Minute / 60);
    m = (int)(ds.ds_Minute % 60);
    s = (int)(ds.ds_Tick / 50);
    if (s > 59) s = 59;
    snprintf(buf, cap, "%02d:%02d:%02d", h, m, s);
}

uintptr_t ab_sys_register_ptr(void *p)
{
    return (uintptr_t)p;
}

uint8_t ab_sys_peek8(uintptr_t addr)
{
    if (addr == 0) return 0;
    return *(volatile uint8_t *)addr;
}

uint16_t ab_sys_peek16(uintptr_t addr)
{
    if (addr == 0) return 0;
    return *(volatile uint16_t *)addr;
}

uint32_t ab_sys_peek32(uintptr_t addr)
{
    if (addr == 0) return 0;
    return *(volatile uint32_t *)addr;
}

void ab_sys_poke8(uintptr_t addr, uint8_t val)
{
    if (addr == 0) return;
    *(volatile uint8_t *)addr = val;
}

void ab_sys_poke16(uintptr_t addr, uint16_t val)
{
    if (addr == 0) return;
    *(volatile uint16_t *)addr = val;
}

void ab_sys_poke32(uintptr_t addr, uint32_t val)
{
    if (addr == 0) return;
    *(volatile uint32_t *)addr = val;
}

uintptr_t ab_sys_open_library(const char *name)
{
    struct Library *lib;
    if (!name || !*name) return 0;
    lib = OpenLibrary((CONST_STRPTR)name, 0);
    return (uintptr_t)lib;
}

void ab_sys_close_library(uintptr_t handle)
{
    if (handle) CloseLibrary((struct Library *)handle);
}

/* Safe non-blocking stubs avoiding hangs when Paula audio/narrator is absent (e.g. vamos) */
void ab_sys_beep(void)
{
}

void ab_sys_sound(int freq, int dur_ticks, int vol, int voice)
{
    (void)freq; (void)dur_ticks; (void)vol; (void)voice;
}

void ab_sys_say(const char *phonemes)
{
    (void)phonemes;
}

/* Workbench startup: parse WBStartup tooltypes WITHOUT calling ReplyMsg! */
int ab_sys_parse_workbench(void *wbstartup, AbRunOptions *opts)
{
    struct WBStartup *wbs = (struct WBStartup *)wbstartup;
    struct Library *IconBase;
    static char wb_proj_buf[512];
    if (!wbs || !opts) return 0;

    opts->mode_ide = 1;
    IconBase = OpenLibrary((CONST_STRPTR)"icon.library", 36);
    if (IconBase) {
        struct WBArg *arg = &wbs->sm_ArgList[0];
        BPTR old_dir = 0;
        struct DiskObject *dobj;
        if (wbs->sm_NumArgs > 1 && wbs->sm_ArgList[1].wa_Name) {
            arg = &wbs->sm_ArgList[1];
            snprintf(wb_proj_buf, sizeof(wb_proj_buf), "%s", (const char *)arg->wa_Name);
            opts->program_path = wb_proj_buf;
        }
        if (arg->wa_Lock) old_dir = CurrentDir(arg->wa_Lock);
        dobj = GetDiskObject((CONST_STRPTR)(arg->wa_Name ? arg->wa_Name : (STRPTR)"AmigaBasic"));
        if (dobj && dobj->do_ToolTypes) {
            STRPTR val;
            val = FindToolType((STRPTR *)dobj->do_ToolTypes, (STRPTR)"DISPLAY");
            if (val) {
                if (MatchToolValue(val, (STRPTR)"RTG")) opts->display_mode = GFX_DISPLAY_RTG;
                else if (MatchToolValue(val, (STRPTR)"AGA")) opts->display_mode = GFX_DISPLAY_AGA;
                else opts->display_mode = GFX_DISPLAY_AUTO;
            }
            val = FindToolType((STRPTR *)dobj->do_ToolTypes, (STRPTR)"WIDTH");
            if (val) opts->req_width = atoi((const char *)val);
            val = FindToolType((STRPTR *)dobj->do_ToolTypes, (STRPTR)"HEIGHT");
            if (val) opts->req_height = atoi((const char *)val);
            val = FindToolType((STRPTR *)dobj->do_ToolTypes, (STRPTR)"DEPTH");
            if (val) opts->req_depth = atoi((const char *)val);
            val = FindToolType((STRPTR *)dobj->do_ToolTypes, (STRPTR)"AUTORUN");
            if (val && MatchToolValue(val, (STRPTR)"YES")) {
                opts->autorun = 1;
                opts->mode_ide = 0;
            }
            FreeDiskObject(dobj);
        }
        if (arg->wa_Lock) CurrentDir(old_dir);
        CloseLibrary(IconBase);
    }
    return 1;
}

void ab_sys_enable_raw_cli(int enable)
{
    if (DOSBase) {
        BPTR in = Input();
        if (in) SetMode(in, enable ? 1 : 0);
    }
}

#endif /* __AMIGA__ */
