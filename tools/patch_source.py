from pathlib import Path
p = Path(__file__).resolve().parents[1] / 'src' / 'tishka_stretch_control.c'
s = p.read_text()

# Add window/input constants.
s = s.replace('#define WM_MOUSEWHEEL 0x020AU\n#define VK_F1 0x70', '''#define WM_MOUSEWHEEL 0x020AU
#define WM_ACTIVATEAPP 0x001CU
#define WM_KILLFOCUS 0x0008U
#define WM_CAPTURECHANGED 0x0215U
#define WM_SYSCOMMAND 0x0112U
#define SC_MINIMIZE 0xF020U
#define VK_LBUTTON 0x01
#define VK_F1 0x70''')
s = s.replace('#define SW_SHOW 5', '#define SW_SHOW 5\n#define SW_MINIMIZE 6')

# Add API function pointer typedefs.
s = s.replace('typedef int (STDMETHODCALLTYPE *FontDrawTextWFn)(void *, void *, LPCWSTR, int, RECT *, DWORD, DWORD);', '''typedef int (STDMETHODCALLTYPE *FontDrawTextWFn)(void *, void *, LPCWSTR, int, RECT *, DWORD, DWORD);
typedef BOOL (WINAPI *SetCursorPosFn)(int, int);
typedef BOOL (WINAPI *ClipCursorFn)(const RECT *);
typedef int (WINAPI *ShowCursorFn)(BOOL);
typedef BOOL (WINAPI *GetCursorPosFn)(POINT *);
typedef BOOL (WINAPI *ScreenToClientFn)(HWND, POINT *);
typedef BOOL (WINAPI *GetClipCursorFn)(RECT *);
typedef HWND (WINAPI *GetForegroundWindowFn)(void);
typedef BOOL (WINAPI *ShowWindowFn)(HWND, int);
typedef HWND (WINAPI *SetCaptureFn)(HWND);
typedef BOOL (WINAPI *ReleaseCaptureFn)(void);''')

# Add imports.
s = s.replace('__declspec(dllimport) void *WINAPI SetCursor(void *);', '''__declspec(dllimport) void *WINAPI SetCursor(void *);
__declspec(dllimport) BOOL WINAPI GetCursorPos(POINT *);
__declspec(dllimport) BOOL WINAPI ScreenToClient(HWND, POINT *);
__declspec(dllimport) BOOL WINAPI GetClipCursor(RECT *);
__declspec(dllimport) BOOL WINAPI ClipCursor(const RECT *);
__declspec(dllimport) BOOL WINAPI SetCursorPos(int, int);
__declspec(dllimport) HWND WINAPI GetForegroundWindow(void);
__declspec(dllimport) BOOL WINAPI ShowWindow(HWND, int);
__declspec(dllimport) HWND WINAPI SetCapture(HWND);
__declspec(dllimport) BOOL WINAPI ReleaseCapture(void);''')

# Additional globals and hook pointers.
s = s.replace('static volatile LONG g_last_f1;\nstatic int g_cursor_calls;', '''static volatile LONG g_last_f1;
static volatile LONG g_app_active;
static volatile LONG g_mouse_down;
static int g_cursor_calls;
static int g_cursor_count;
static BOOL g_clip_saved;
static BOOL g_capture_owned;
static RECT g_saved_clip;''')
s = s.replace('static BOOL g_calculate_aspect_hooked;\nstatic const DWORD kGameBase', '''static BOOL g_calculate_aspect_hooked;
static BOOL g_set_cursor_pos_hooked;
static BOOL g_clip_cursor_hooked;
static BOOL g_show_cursor_hooked;
static void *g_set_cursor_pos_target;
static void *g_clip_cursor_target;
static void *g_show_cursor_target;
static SetCursorPosFn g_original_set_cursor_pos;
static ClipCursorFn g_original_clip_cursor;
static ShowCursorFn g_original_show_cursor;
static GetForegroundWindowFn g_get_foreground_window;
static GetCursorPosFn g_get_cursor_pos;
static ScreenToClientFn g_screen_to_client;
static GetClipCursorFn g_get_clip_cursor;
static ShowWindowFn g_show_window;
static SetCaptureFn g_set_capture;
static ReleaseCaptureFn g_release_capture;
static const DWORD kGameBase''')

# Raise stretch maximum and adjust startup default fallback.
s = s.replace('static const float kRatioMax = 2.5f;', 'static const float kRatioMax = 4.0f;')

# Add prototypes.
s = s.replace('static float __cdecl calculate_aspect_hook(void);', '''static float __cdecl calculate_aspect_hook(void);
static void menu_close(BOOL restore_game_clip);
static void poll_menu_mouse(void);
static BOOL WINAPI set_cursor_pos_hook(int x, int y);
static BOOL WINAPI clip_cursor_hook(const RECT *rect);
static int WINAPI show_cursor_hook(BOOL show);''')

# Replace UI label / presets / minimize button and maximum.
s = s.replace('''    d3d_draw_rect(device,(float)(ox+520),(float)(oy+9),28,28,ARGB(255,31,44,64));
    d3d_text(L"X",ox+520,oy+11,28,24,ARGB(255,211,225,242),DT_CENTER|DT_VCENTER|DT_SINGLELINE);''', '''    d3d_draw_rect(device,(float)(ox+482),(float)(oy+9),28,28,ARGB(255,31,44,64));
    d3d_text(L"-",ox+482,oy+7,28,27,ARGB(255,211,225,242),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+516),(float)(oy+9),28,28,ARGB(255,31,44,64));
    d3d_text(L"X",ox+516,oy+11,28,24,ARGB(255,211,225,242),DT_CENTER|DT_VCENTER|DT_SINGLELINE);''')
s = s.replace('''    d3d_text(L"2.50 : 1",ox+425,oy+289,86,16,ARGB(255,132,151,179),DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+49),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+130),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+211),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+425),(float)(oy+316),86,27,ARGB(255,31,48,70));
    d3d_text(L"4:3",ox+49,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"16:9",ox+130,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"21:9",ox+211,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"RESET",ox+425,oy+319,86,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"F1 MENU  |  ESC CLOSE  |  F12 UNLOAD",ox+28,oy+385,330,18,ARGB(255,121,143,171),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"UNLOAD",ox+435,oy+382,90,25,ARGB(255,255,192,199),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+390),(float)(oy+378),140,36,ARGB(255,79,39,51));
    d3d_text(L"UNLOAD",ox+390,oy+383,140,26,ARGB(255,255,192,199),DT_CENTER|DT_VCENTER|DT_SINGLELINE);''', '''    d3d_text(L"4.00 : 1",ox+425,oy+289,86,16,ARGB(255,132,151,179),DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+49),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+130),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+211),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+292),(float)(oy+316),72,27,ARGB(255,31,48,70));
    d3d_draw_rect(device,(float)(ox+425),(float)(oy+316),86,27,ARGB(255,31,48,70));
    d3d_text(L"4:3",ox+49,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"16:9",ox+130,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"21:9",ox+211,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"32:9",ox+292,oy+319,72,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"RESET",ox+425,oy+319,86,21,ARGB(255,184,207,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"F1 MENU  |  ESC CLOSE  |  ALT+TAB TO DESKTOP",ox+28,oy+385,350,18,ARGB(255,121,143,171),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+390),(float)(oy+378),140,36,ARGB(255,79,39,51));
    d3d_text(L"UNLOAD",ox+390,oy+383,140,26,ARGB(255,255,192,199),DT_CENTER|DT_VCENTER|DT_SINGLELINE);''')

# Replace cursor helpers and click handler block.
start = s.index('static void hide_menu_cursor(void) {')
end = s.index('\nLRESULT WINAPI tishka_game_wndproc', start)
new_block = r'''static BOOL game_is_foreground(void) {
    if (!g_game_window || !g_get_foreground_window) return TRUE;
    return g_get_foreground_window() == g_game_window;
}
static int original_show_cursor(BOOL show) {
    if (g_original_show_cursor) return g_original_show_cursor(show);
    return ShowCursor(show);
}
static BOOL original_clip_cursor(const RECT *rect) {
    if (g_original_clip_cursor) return g_original_clip_cursor(rect);
    return ClipCursor(rect);
}
static void show_menu_cursor(void) {
    int c;
    if (g_get_clip_cursor && g_get_clip_cursor(&g_saved_clip)) g_clip_saved=TRUE;
    else g_clip_saved=FALSE;
    (void)original_clip_cursor(NULL);
    g_cursor_calls=0;
    do {
        c=original_show_cursor(TRUE);
        ++g_cursor_calls;
        g_cursor_count=c;
    } while (c<0 && g_cursor_calls<32);
    if (g_game_window && g_set_capture) {
        (void)g_set_capture(g_game_window);
        g_capture_owned=TRUE;
    }
}
static void menu_close(BOOL restore_game_clip) {
    LONG was_visible = g_menu_visible;
    g_menu_visible=0;
    g_dragging=0;
    g_mouse_down=0;
    if (g_capture_owned && g_release_capture) {
        (void)g_release_capture();
        g_capture_owned=FALSE;
    }
    if (restore_game_clip && g_app_active && g_clip_saved)
        (void)original_clip_cursor(&g_saved_clip);
    else
        (void)original_clip_cursor(NULL);
    g_clip_saved=FALSE;
    while (g_cursor_calls>0) {
        g_cursor_count=original_show_cursor(FALSE);
        --g_cursor_calls;
    }
    if (was_visible) log_line("TISHKA STRETCH: menu closed; input/cursor released");
}
static BOOL point_in_menu(int x, int y, RECT *client) {
    int ox,oy;
    menu_layout(client,&ox,&oy);
    return x>=ox && x<=ox+560 && y>=oy && y<=oy+430;
}
static BOOL on_game_click(int x, int y, RECT *client) {
    int ox,oy;
    menu_layout(client,&ox,&oy);
    x-=ox; y-=oy;
    if (x>=482 && x<=510 && y>=9 && y<=37) {
        menu_close(TRUE);
        if (g_game_window && g_show_window) (void)g_show_window(g_game_window,SW_MINIMIZE);
    } else if (x>=516 && x<=544 && y>=9 && y<=37) {
        menu_close(TRUE);
    } else if (x>=447 && x<=520 && y>=108 && y<=158) {
        g_stretch_enabled=!g_stretch_enabled;
        if (g_stretch_enabled) {
            g_ratio_write_ok=write_aspect(g_ratio);
            if (!g_ratio_write_ok) g_stretch_enabled=0;
        } else restore_aspect();
    } else if (x>=44 && x<=516 && y>=264 && y<=294) {
        g_dragging=1;
        if (g_game_window && g_set_capture && !g_capture_owned) {
            (void)g_set_capture(g_game_window);
            g_capture_owned=TRUE;
        }
        update_ratio_mouse(x+ox,ox);
        if (g_stretch_enabled) {
            g_ratio_write_ok=write_aspect(g_ratio);
            if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect write failed while dragging");
        }
    } else if (x>=49 && x<=121 && y>=316 && y<=345) {
        g_ratio=1.3333333f; if (g_stretch_enabled) g_ratio_write_ok=write_aspect(g_ratio);
    } else if (x>=130 && x<=202 && y>=316 && y<=345) {
        g_ratio=1.7777778f; if (g_stretch_enabled) g_ratio_write_ok=write_aspect(g_ratio);
    } else if (x>=211 && x<=283 && y>=316 && y<=345) {
        g_ratio=2.3333333f; if (g_stretch_enabled) g_ratio_write_ok=write_aspect(g_ratio);
    } else if (x>=292 && x<=364 && y>=316 && y<=345) {
        g_ratio=3.5555556f; if (g_stretch_enabled) g_ratio_write_ok=write_aspect(g_ratio);
    } else if (x>=425 && x<=511 && y>=316 && y<=345) {
        g_ratio=g_original_ratio; if (g_stretch_enabled) g_ratio_write_ok=write_aspect(g_ratio);
    } else if (x>=390 && x<=530 && y>=378 && y<=416) {
        g_unload_requested=1;
    }
    return point_in_menu(x+ox,y+oy,client);
}
static void poll_menu_mouse(void) {
    POINT p;
    RECT rc;
    BOOL down;
    int ox,oy;
    if (!g_menu_visible || !g_app_active || !g_game_window) {
        g_mouse_down=0;
        return;
    }
    if (!g_get_cursor_pos || !g_screen_to_client || !GetClientRect(g_game_window,&rc)) return;
    if (!g_get_cursor_pos(&p) || !g_screen_to_client(g_game_window,&p)) return;
    down=(GetAsyncKeyState(VK_LBUTTON)&(SHORT)0x8000)!=0;
    if (down && !g_mouse_down) (void)on_game_click(p.x,p.y,&rc);
    if (down && g_dragging) {
        menu_layout(&rc,&ox,&oy);
        update_ratio_mouse(p.x,ox);
        if (g_stretch_enabled) {
            g_ratio_write_ok=write_aspect(g_ratio);
        }
    }
    if (!down && g_mouse_down) {
        g_dragging=0;
        if (g_capture_owned && g_release_capture) {
            (void)g_release_capture();
            g_capture_owned=FALSE;
        }
    }
    g_mouse_down=down;
}'''
s = s[:start] + new_block + s[end:]

# Replace WndProc block with pass-through-safe handler.
start = s.index('LRESULT WINAPI tishka_game_wndproc')
end = s.index('\nstatic void create_device_resources', start)
new_wndproc = r'''LRESULT WINAPI tishka_game_wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    LRESULT result=0;
    BOOL inside=FALSE;
    InterlockedIncrement(&g_active_wndproc);

    /* Never swallow activation, system-command, Alt+Tab or minimize messages. */
    if (msg==WM_ACTIVATEAPP) {
        if (!wp) {
            g_app_active=0;
            menu_close(FALSE);
        } else {
            g_app_active=1;
        }
    } else if (msg==WM_KILLFOCUS) {
        g_app_active=0;
        menu_close(FALSE);
    } else if (msg==WM_CAPTURECHANGED) {
        g_capture_owned=FALSE;
        g_dragging=0;
    } else if (msg==WM_SYSCOMMAND) {
        if ((wp & 0xFFF0UL)==SC_MINIMIZE) menu_close(FALSE);
    }

    if (g_menu_visible && msg==WM_SETCURSOR && game_is_foreground()) {
        SetCursor(LoadCursorA(NULL,IDC_ARROW));
        result=1;
        goto done;
    }

    if (g_menu_visible && (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONUP || msg==WM_MOUSEMOVE || msg==WM_MOUSEWHEEL)) {
        RECT rc;
        int x=(int)(short)(lp&0xFFFF);
        int y=(int)(short)((lp>>16)&0xFFFF);
        if (GetClientRect(hwnd,&rc)) inside=point_in_menu(x,y,&rc);
        if (inside || g_dragging) {
            result=0;
            goto done;
        }
    }

    /* All other input, especially WM_SYSKEYDOWN (Alt+Tab/Alt+Enter),
       WM_SYSCOMMAND and non-menu clicks, is forwarded to the game. */
    if (g_old_wndproc) result=CallWindowProcA(g_old_wndproc,hwnd,msg,wp,lp);
    else result=0;
done:
    InterlockedDecrement(&g_active_wndproc);
    return result;
}'''
s = s[:start] + new_wndproc + s[end:]

# Add hook functions before create_device_resources.
needle = 'static void create_device_resources(void *device) {'
hook_impl = r'''static BOOL WINAPI set_cursor_pos_hook(int x, int y) {
    if (g_menu_visible && g_app_active && game_is_foreground()) return TRUE;
    return g_original_set_cursor_pos ? g_original_set_cursor_pos(x,y) : SetCursorPos(x,y);
}
static BOOL WINAPI clip_cursor_hook(const RECT *rect) {
    if (g_menu_visible && g_app_active && game_is_foreground()) {
        if (g_original_clip_cursor) return g_original_clip_cursor(NULL);
        return ClipCursor(NULL);
    }
    return g_original_clip_cursor ? g_original_clip_cursor(rect) : ClipCursor(rect);
}
static int WINAPI show_cursor_hook(BOOL show) {
    if (g_menu_visible && g_app_active && game_is_foreground()) return g_cursor_count;
    if (g_original_show_cursor) {
        g_cursor_count=g_original_show_cursor(show);
        return g_cursor_count;
    }
    return ShowCursor(show);
}
static void install_cursor_hooks(void) {
    HMODULE user32=GetModuleHandleA("user32.dll");
    if (!user32) return;
    g_set_cursor_pos_target=GetProcAddress(user32,"SetCursorPos");
    g_clip_cursor_target=GetProcAddress(user32,"ClipCursor");
    g_show_cursor_target=GetProcAddress(user32,"ShowCursor");
    if (g_set_cursor_pos_target && hook_one(g_set_cursor_pos_target,(void *)set_cursor_pos_hook,(void **)&g_original_set_cursor_pos,&g_set_cursor_pos_hooked))
        log_line("TISHKA STRETCH: SetCursorPos menu hook installed");
    else log_line("TISHKA STRETCH: SetCursorPos hook unavailable; cursor polling fallback active");
    if (g_clip_cursor_target && hook_one(g_clip_cursor_target,(void *)clip_cursor_hook,(void **)&g_original_clip_cursor,&g_clip_cursor_hooked))
        log_line("TISHKA STRETCH: ClipCursor menu hook installed");
    else log_line("TISHKA STRETCH: ClipCursor hook unavailable; WndProc input fallback active");
    if (g_show_cursor_target && hook_one(g_show_cursor_target,(void *)show_cursor_hook,(void **)&g_original_show_cursor,&g_show_cursor_hooked))
        log_line("TISHKA STRETCH: ShowCursor menu hook installed");
    else log_line("TISHKA STRETCH: ShowCursor hook unavailable; ShowCursor counter fallback active");
}

'''
s = s.replace(needle, hook_impl + needle)

# Update EndScene/Present: app activation and mouse poll, remove duplicate F1 toggling when inactive.
s = s.replace('''            BOOL f1=(GetAsyncKeyState(VK_F1)&(SHORT)0x8000)!=0;
            if (f1 && !g_last_f1) {
                g_menu_visible=!g_menu_visible;
                if (g_menu_visible) show_menu_cursor(); else hide_menu_cursor();
            }
            g_last_f1=f1;
        }
        if (g_menu_visible && (GetAsyncKeyState(VK_ESCAPE)&1)) { g_menu_visible=0; hide_menu_cursor(); }
        if (g_stretch_enabled) { g_ratio_write_ok=write_aspect(g_ratio); if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect global write failed"); }
        if (g_menu_visible && g_font) draw_menu(device);''', '''            BOOL f1=(GetAsyncKeyState(VK_F1)&(SHORT)0x8000)!=0;
            if (g_get_foreground_window && g_game_window && g_get_foreground_window()!=g_game_window) {
                if (g_menu_visible) menu_close(FALSE);
            } else if (f1 && !g_last_f1 && g_app_active) {
                if (g_menu_visible) menu_close(TRUE);
                else { g_menu_visible=1; show_menu_cursor(); }
            }
            g_last_f1=f1;
        }
        if (g_menu_visible && (GetAsyncKeyState(VK_ESCAPE)&1)) menu_close(TRUE);
        if (g_menu_visible) poll_menu_mouse();
        if (g_stretch_enabled) { g_ratio_write_ok=write_aspect(g_ratio); if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect global write failed"); }
        if (g_menu_visible && g_font) draw_menu(device);''')

# Present variant currently similar, replace exact second occurrence if still present.
s = s.replace('''            BOOL f1=(GetAsyncKeyState(VK_F1)&(SHORT)0x8000)!=0;
            if (f1 && !g_last_f1) {
                g_menu_visible=!g_menu_visible;
                if (g_menu_visible) show_menu_cursor(); else hide_menu_cursor();
            }
            g_last_f1=f1;
        }
        if (g_stretch_enabled) { g_ratio_write_ok=write_aspect(g_ratio); if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect global write failed"); }
        if (g_menu_visible && g_font) {''', '''            BOOL f1=(GetAsyncKeyState(VK_F1)&(SHORT)0x8000)!=0;
            if (g_get_foreground_window && g_game_window && g_get_foreground_window()!=g_game_window) {
                if (g_menu_visible) menu_close(FALSE);
            } else if (f1 && !g_last_f1 && g_app_active) {
                if (g_menu_visible) menu_close(TRUE);
                else { g_menu_visible=1; show_menu_cursor(); }
            }
            g_last_f1=f1;
        }
        if (g_menu_visible && (GetAsyncKeyState(VK_ESCAPE)&1)) menu_close(TRUE);
        if (g_menu_visible) poll_menu_mouse();
        if (g_stretch_enabled) { g_ratio_write_ok=write_aspect(g_ratio); if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect global write failed"); }
        if (g_menu_visible && g_font) {''')

# In shutdown: disable new hooks and close menu.
s = s.replace('''    if (g_create_device_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_create_device_target);
    g_stop=1;''', '''    if (g_create_device_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_create_device_target);
    if (g_set_cursor_pos_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_set_cursor_pos_target);
    if (g_clip_cursor_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_clip_cursor_target);
    if (g_show_cursor_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_show_cursor_target);
    menu_close(FALSE);
    g_stop=1;''')
s = s.replace('''    if (g_create_device_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_create_device_target);
    if (g_d3dx_module)''', '''    if (g_create_device_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_create_device_target);
    if (g_set_cursor_pos_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_set_cursor_pos_target);
    if (g_clip_cursor_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_clip_cursor_target);
    if (g_show_cursor_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_show_cursor_target);
    if (g_d3dx_module)''')

# Initialize dynamic imports and hooks after MinHook initialises and before D3D helper device.
s = s.replace('''    init_status=MH_Initialize_p();
    if (init_status!=0 && init_status!=1) {''', '''    init_status=MH_Initialize_p();
    if (init_status!=0 && init_status!=1) {''')
s = s.replace('''    Direct3DCreate9_p=(Direct3DCreate9Fn)GetProcAddress(d3d,"Direct3DCreate9");''', '''    {
        HMODULE user32=GetModuleHandleA("user32.dll");
        if (user32) {
            g_get_foreground_window=(GetForegroundWindowFn)GetProcAddress(user32,"GetForegroundWindow");
            g_get_cursor_pos=(GetCursorPosFn)GetProcAddress(user32,"GetCursorPos");
            g_screen_to_client=(ScreenToClientFn)GetProcAddress(user32,"ScreenToClient");
            g_get_clip_cursor=(GetClipCursorFn)GetProcAddress(user32,"GetClipCursor");
            g_show_window=(ShowWindowFn)GetProcAddress(user32,"ShowWindow");
            g_set_capture=(SetCaptureFn)GetProcAddress(user32,"SetCapture");
            g_release_capture=(ReleaseCaptureFn)GetProcAddress(user32,"ReleaseCapture");
        }
        install_cursor_hooks();
    }
    Direct3DCreate9_p=(Direct3DCreate9Fn)GetProcAddress(d3d,"Direct3DCreate9");''')

# Replace title info and range footer.
s = s.replace('static const float kRatioMin = 1.0f;', 'static const float kRatioMin = 1.0f;')

p.write_text(s)
print('patched', p)
