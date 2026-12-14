/* TISHKA STRETCH 1.5 — in-game aspect-ratio control for the user's Amazing Online x86 build.
 * No visible/helper top-level settings window is created. The menu is rendered
 * from IDirect3DDevice9::EndScene and mouse messages are consumed by a temporary
 * subclass of the game's own window. F1 toggles the menu.
 *
 * Target evidence supplied by the user:
 *   amazing.exe SHA256 FCECE1CD1AD48401A88E25030C3616B4DB33A713A0FA4AF6457338D49EE2309D
 *   PE32/I386, base 0x00400000, SizeOfImage 0x01177000, 11 sections
 *   CDraw::ms_fAspectRatio = 0x00C3EFA4 (Plugin-SDK and recovered callback)
 *   MinHook.x86.dll is already loaded in the client.
 *
 * Runtime integration is statically build-checked only; it must still be tested
 * inside the user's exact Amazing Online client. Never runs a separate UI window.
 */

#include <stddef.h>

typedef void *HANDLE;
typedef void *HINSTANCE;
typedef void *HMODULE;
typedef void *HWND;
typedef void *LPVOID;
typedef const void *LPCVOID;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned short wchar_t;
typedef const char *LPCSTR;
typedef const wchar_t *LPCWSTR;
typedef char *LPSTR;
typedef wchar_t *LPWSTR;
typedef unsigned long DWORD;
typedef unsigned long UINT;
typedef unsigned long ULONG;
typedef unsigned long SIZE_T;
typedef unsigned long COLORREF;
typedef long LONG;
typedef long HRESULT;
typedef long LONG_PTR;
typedef unsigned long WPARAM;
typedef long LPARAM;
typedef long LRESULT;
typedef int BOOL;
typedef short SHORT;

#define WINAPI __stdcall
#define STDMETHODCALLTYPE __stdcall
#define TRUE 1
#define FALSE 0
#define DLL_PROCESS_ATTACH 1
#define DLL_PROCESS_DETACH 0
#define INVALID_HANDLE_VALUE ((HANDLE)(LONG_PTR)-1)
#define GENERIC_READ 0x80000000UL
#define FILE_SHARE_READ 1UL
#define FILE_SHARE_WRITE 2UL
#define FILE_SHARE_DELETE 4UL
#define OPEN_EXISTING 3UL
#define FILE_ATTRIBUTE_NORMAL 0x80UL
#define FILE_APPEND_DATA 0x00000004UL
#define OPEN_ALWAYS 4UL
#define PROV_RSA_AES 24UL
#define CRYPT_VERIFYCONTEXT 0xF0000000UL
#define CALG_SHA_256 0x0000800CUL
#define HP_HASHVAL 2UL
#define PAGE_GUARD 0x100UL
#define MEM_COMMIT 0x1000UL
#define MEM_IMAGE 0x01000000UL
#define PAGE_NOACCESS 1UL
#define PAGE_READONLY 2UL
#define PAGE_READWRITE 4UL
#define PAGE_WRITECOPY 8UL
#define PAGE_EXECUTE 0x10UL
#define PAGE_EXECUTE_READ 0x20UL
#define PAGE_EXECUTE_READWRITE 0x40UL
#define PAGE_EXECUTE_WRITECOPY 0x80UL
#define WS_POPUP 0x80000000UL
#define WS_EX_TOOLWINDOW 0x80UL
#define WS_EX_NOACTIVATE 0x08000000UL
#define GWL_WNDPROC (-4)
#define WM_NCDESTROY 0x0082U
#define WM_SETCURSOR 0x0020U
#define WM_KEYDOWN 0x0100U
#define WM_SYSKEYDOWN 0x0104U
#define WM_MOUSEMOVE 0x0200U
#define WM_LBUTTONDOWN 0x0201U
#define WM_LBUTTONUP 0x0202U
#define WM_MOUSEWHEEL 0x020AU
#define WM_ACTIVATEAPP 0x001CU
#define WM_KILLFOCUS 0x0008U
#define WM_SETFOCUS 0x0007U
#define WM_CAPTURECHANGED 0x0215U
#define WM_SYSCOMMAND 0x0112U
#define SC_MINIMIZE 0xF020U
#define VK_LBUTTON 0x01
#define VK_F1 0x70
#define VK_ESCAPE 0x1B
#define IDC_ARROW ((LPCSTR)32512)
#define SW_SHOW 5
#define D3D_SDK_VERSION 32U
#define D3DDEVTYPE_HAL 1U
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x20UL
#define D3DCREATE_HARDWARE_VERTEXPROCESSING 0x40UL
#define D3DSWAPEFFECT_DISCARD 1U
#define D3DPRESENT_INTERVAL_IMMEDIATE 0x80000000UL
#define D3DSBT_ALL 1U
#define D3DPT_TRIANGLELIST 4U
#define D3DFVF_XYZRHW 0x004UL
#define D3DFVF_DIFFUSE 0x040UL
#define D3DRS_ZENABLE 7U
#define D3DRS_ZWRITEENABLE 14U
#define D3DRS_ALPHATESTENABLE 15U
#define D3DRS_SRCBLEND 19U
#define D3DRS_DESTBLEND 20U
#define D3DRS_CULLMODE 22U
#define D3DRS_ALPHABLENDENABLE 27U
#define D3DBLEND_SRCALPHA 5U
#define D3DBLEND_INVSRCALPHA 6U
#define D3DCULL_NONE 1U
#define D3DTSS_COLOROP 1U
#define D3DTSS_COLORARG1 2U
#define D3DTSS_ALPHAOP 4U
#define D3DTSS_ALPHAARG1 5U
#define D3DTOP_SELECTARG1 2U
#define D3DTA_DIFFUSE 0U
#define D3DTS_PROJECTION 3U
#define DT_LEFT 0x00000000U
#define DT_RIGHT 0x00000002U
#define DT_CENTER 0x00000001U
#define DT_VCENTER 0x00000004U
#define DT_SINGLELINE 0x00000020U
#define DT_NOCLIP 0x00000100U
#define FW_NORMAL 400U
#define FW_BOLD 700U
#define DEFAULT_CHARSET 1U
#define OUT_DEFAULT_PRECIS 0U
#define ANTIALIASED_QUALITY 4U
#define DEFAULT_PITCH 0U
#define FF_DONTCARE 0U
#define RGB(r,g,b) ((DWORD)(((BYTE)(r)) | ((WORD)((BYTE)(g))<<8) | (((DWORD)(BYTE)(b))<<16)))
#define ARGB(a,r,g,b) ((DWORD)(((DWORD)(BYTE)(a)<<24) | ((DWORD)(BYTE)(r)<<16) | ((DWORD)(BYTE)(g)<<8) | (BYTE)(b)))

typedef struct { LONG left, top, right, bottom; } RECT;
typedef struct { LONG x, y; } POINT;
typedef struct {
    LPVOID BaseAddress;
    LPVOID AllocationBase;
    DWORD AllocationProtect;
    SIZE_T RegionSize;
    DWORD State;
    DWORD Protect;
    DWORD Type;
} MEMORY_BASIC_INFORMATION;
typedef struct {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    DWORD BackBufferFormat;
    UINT BackBufferCount;
    DWORD MultiSampleType;
    DWORD MultiSampleQuality;
    DWORD SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    DWORD AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT PresentationInterval;
} D3DPRESENT_PARAMETERS;
typedef struct {
    UINT Width;
    UINT Height;
    UINT RefreshRate;
    DWORD Format;
} D3DDISPLAYMODE;
typedef struct {
    UINT AdapterOrdinal;
    DWORD DeviceType;
    HWND hFocusWindow;
    DWORD BehaviorFlags;
} D3DDEVICE_CREATION_PARAMETERS;
typedef struct {
    float x, y, z, rhw;
    DWORD color;
} TLVERTEX;
typedef struct { float m[16]; } MATRIX4;
typedef char assert_mbi28[(sizeof(MEMORY_BASIC_INFORMATION)==28)?1:-1];
typedef char assert_presentparams56[(sizeof(D3DPRESENT_PARAMETERS)==56)?1:-1];
typedef char assert_creationparams16[(sizeof(D3DDEVICE_CREATION_PARAMETERS)==16)?1:-1];
typedef char assert_tlvertex20[(sizeof(TLVERTEX)==20)?1:-1];

typedef DWORD (WINAPI *LPTHREAD_START_ROUTINE)(LPVOID);
typedef LRESULT (WINAPI *WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef HRESULT (STDMETHODCALLTYPE *D3DCreateDeviceFn)(void *, UINT, UINT, HWND, DWORD, D3DPRESENT_PARAMETERS *, void **);
typedef HRESULT (STDMETHODCALLTYPE *D3DEndSceneFn)(void *);
typedef HRESULT (STDMETHODCALLTYPE *D3DResetFn)(void *, D3DPRESENT_PARAMETERS *);
typedef HRESULT (STDMETHODCALLTYPE *D3DPresentFn)(void *, const RECT *, const RECT *, HWND, const void *);
typedef float (__cdecl *CalculateAspectFn)(void);
typedef int (WINAPI *MH_InitializeFn)(void);
typedef int (WINAPI *MH_CreateHookFn)(void *, void *, void **);
typedef int (WINAPI *MH_EnableHookFn)(void *);
typedef int (WINAPI *MH_DisableHookFn)(void *);
typedef int (WINAPI *MH_RemoveHookFn)(void *);
typedef void *(WINAPI *Direct3DCreate9Fn)(UINT);
typedef HRESULT (WINAPI *D3DXCreateFontWFn)(void *, int, UINT, UINT, UINT, BOOL, DWORD, DWORD, DWORD, DWORD, LPCWSTR, void **);
typedef int (STDMETHODCALLTYPE *FontDrawTextWFn)(void *, void *, LPCWSTR, int, RECT *, DWORD, DWORD);
typedef BOOL (WINAPI *SetCursorPosFn)(int, int);
typedef BOOL (WINAPI *ClipCursorFn)(const RECT *);
typedef int (WINAPI *ShowCursorFn)(BOOL);
typedef BOOL (WINAPI *GetCursorPosFn)(POINT *);
typedef BOOL (WINAPI *ScreenToClientFn)(HWND, POINT *);
typedef BOOL (WINAPI *GetClipCursorFn)(RECT *);
typedef HWND (WINAPI *GetForegroundWindowFn)(void);
typedef HWND (WINAPI *SetCaptureFn)(HWND);
typedef BOOL (WINAPI *ReleaseCaptureFn)(void);

/* Imports */
__declspec(dllimport) HANDLE WINAPI CreateThread(LPVOID, SIZE_T, LPTHREAD_START_ROUTINE, LPVOID, DWORD, DWORD *);
__declspec(dllimport) BOOL WINAPI CloseHandle(HANDLE);
__declspec(dllimport) BOOL WINAPI DisableThreadLibraryCalls(HMODULE);
__declspec(dllimport) void WINAPI Sleep(DWORD);
__declspec(dllimport) void WINAPI FreeLibraryAndExitThread(HMODULE, DWORD);
__declspec(dllimport) HMODULE WINAPI GetModuleHandleA(LPCSTR);
__declspec(dllimport) HMODULE WINAPI LoadLibraryA(LPCSTR);
__declspec(dllimport) LPVOID WINAPI GetProcAddress(HMODULE, LPCSTR);
__declspec(dllimport) DWORD WINAPI GetModuleFileNameA(HMODULE, LPSTR, DWORD);
__declspec(dllimport) HANDLE WINAPI CreateFileA(LPCSTR, DWORD, DWORD, LPVOID, DWORD, DWORD, HANDLE);
__declspec(dllimport) BOOL WINAPI ReadFile(HANDLE, LPVOID, DWORD, DWORD *, LPVOID);
__declspec(dllimport) BOOL WINAPI WriteFile(HANDLE, LPCVOID, DWORD, DWORD *, LPVOID);
__declspec(dllimport) BOOL WINAPI VirtualProtect(LPVOID, SIZE_T, DWORD, DWORD *);
__declspec(dllimport) SIZE_T WINAPI VirtualQuery(LPCVOID, MEMORY_BASIC_INFORMATION *, SIZE_T);
__declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG *);
__declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG *);
__declspec(dllimport) BOOL WINAPI CryptAcquireContextA(DWORD *, LPCSTR, LPCSTR, DWORD, DWORD);
__declspec(dllimport) BOOL WINAPI CryptCreateHash(DWORD, DWORD, DWORD, DWORD, DWORD *);
__declspec(dllimport) BOOL WINAPI CryptHashData(DWORD, const BYTE *, DWORD, DWORD);
__declspec(dllimport) BOOL WINAPI CryptGetHashParam(DWORD, DWORD, BYTE *, DWORD *, DWORD);
__declspec(dllimport) BOOL WINAPI CryptDestroyHash(DWORD);
__declspec(dllimport) BOOL WINAPI CryptReleaseContext(DWORD, DWORD);

__declspec(dllimport) HWND WINAPI CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, void *, HINSTANCE, LPVOID);
__declspec(dllimport) BOOL WINAPI DestroyWindow(HWND);
__declspec(dllimport) LONG WINAPI SetWindowLongA(HWND, int, LONG);
__declspec(dllimport) LONG WINAPI GetWindowLongA(HWND, int);
__declspec(dllimport) LRESULT WINAPI CallWindowProcA(WNDPROC, HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) SHORT WINAPI GetAsyncKeyState(int);
__declspec(dllimport) BOOL WINAPI GetClientRect(HWND, RECT *);
__declspec(dllimport) int WINAPI ShowCursor(BOOL);
__declspec(dllimport) void *WINAPI LoadCursorA(HINSTANCE, LPCSTR);
__declspec(dllimport) void *WINAPI SetCursor(void *);
__declspec(dllimport) BOOL WINAPI GetCursorPos(POINT *);
__declspec(dllimport) BOOL WINAPI ScreenToClient(HWND, POINT *);
__declspec(dllimport) BOOL WINAPI GetClipCursor(RECT *);
__declspec(dllimport) BOOL WINAPI ClipCursor(const RECT *);
__declspec(dllimport) BOOL WINAPI SetCursorPos(int, int);
__declspec(dllimport) HWND WINAPI GetForegroundWindow(void);
__declspec(dllimport) HWND WINAPI SetCapture(HWND);
__declspec(dllimport) BOOL WINAPI ReleaseCapture(void);

int __fltused __asm__("__fltused") = 0;

static HINSTANCE g_module;
static volatile LONG g_stop;
static volatile LONG g_active_hooks;
static volatile LONG g_active_wndproc;
static volatile LONG g_unload_requested;
static volatile LONG g_menu_visible;
static volatile LONG g_stretch_enabled;
static volatile LONG g_dragging;
static volatile LONG g_last_f1;
static volatile LONG g_app_active;
static volatile LONG g_menu_deactivated;
static volatile LONG g_mouse_down;
static int g_cursor_calls;
static int g_cursor_count;
static int g_cursor_base_count;
static BOOL g_clip_saved;
static BOOL g_capture_owned;
static RECT g_saved_clip;
static int g_status;
static int g_hook_status;
static int g_font_status;
static float g_ratio = 1.7777778f;
static float g_original_ratio = 1.7777778f;
static BOOL g_original_saved;
static BOOL g_ratio_write_ok;
static HWND g_dummy_window;
static void *g_d3d9;
static void *g_dummy_device;
static void *g_font;
static void *g_state_block;
static HWND g_game_window;
static void *g_game_device;
static UINT g_game_adapter;
static volatile LONG g_exclusive_requested;
static volatile LONG g_exclusive_active;
static volatile LONG g_exclusive_reset_pending;
static WNDPROC g_old_wndproc;
static HMODULE g_min_hook_module;
static HMODULE g_d3dx_module;
static MH_InitializeFn MH_Initialize_p;
static MH_CreateHookFn MH_CreateHook_p;
static MH_EnableHookFn MH_EnableHook_p;
static MH_DisableHookFn MH_DisableHook_p;
static MH_RemoveHookFn MH_RemoveHook_p;
static Direct3DCreate9Fn Direct3DCreate9_p;
static D3DXCreateFontWFn D3DXCreateFontW_p;
static D3DCreateDeviceFn g_original_create_device;
static D3DEndSceneFn g_original_end_scene;
static D3DResetFn g_original_reset;
static D3DPresentFn g_original_present;
static CalculateAspectFn g_original_calculate_aspect;
static void *g_create_device_target;
static void *g_end_scene_target;
static void *g_reset_target;
static void *g_present_target;
static void *g_calculate_aspect_target;
static BOOL g_create_device_hooked;
static BOOL g_end_scene_hooked;
static BOOL g_reset_hooked;
static BOOL g_device_captured;
static BOOL g_present_hooked;
static BOOL g_calculate_aspect_hooked;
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
static SetCaptureFn g_set_capture;
static ReleaseCaptureFn g_release_capture;
static const DWORD kGameBase = 0x00400000UL;
static const DWORD kGameImageSize = 0x01177000UL;
static const DWORD kAspectAddress = 0x00C3EFA4UL;
static const DWORD kPlantAddress = 0x005DBAE0UL;
static const float kRatioMin = 1.0f;
static const float kRatioMax = 4.0f;
static const float kRatioDefault = 1.7777778f;
static const BYTE kExpectedSha[32] = {
  0xFC,0xEC,0xE1,0xCD,0x1A,0xD4,0x84,0x01,0xA8,0x8E,0x25,0x03,0x0C,0x36,0x16,0xB4,
  0xDB,0x33,0xA7,0x13,0xA0,0xFA,0x4A,0xF6,0x45,0x73,0x38,0xD4,0x9E,0xE2,0x30,0x9D
};

static DWORD vcall_release(void *obj) {
    void **vt = *(void ***)obj;
    typedef ULONG (STDMETHODCALLTYPE *Fn)(void *);
    return ((Fn)vt[2])(obj);
}
static float clamp_ratio(float v) {
    if (!(v == v)) return kRatioDefault;
    if (v < kRatioMin) return kRatioMin;
    if (v > kRatioMax) return kRatioMax;
    return v;
}
static BOOL is_image_address(DWORD address, DWORD size, DWORD required_protect) {
    MEMORY_BASIC_INFORMATION mbi;
    HMODULE exe = GetModuleHandleA(NULL);
    DWORD p;
    if (!exe || (DWORD)exe != kGameBase) return FALSE;
    if (address < kGameBase || address + size > kGameBase + kGameImageSize) return FALSE;
    if (VirtualQuery((LPCVOID)address, &mbi, sizeof(mbi)) != sizeof(mbi)) return FALSE;
    if (mbi.State != MEM_COMMIT || mbi.Type != MEM_IMAGE || mbi.AllocationBase != (LPVOID)exe) return FALSE;
    if (mbi.Protect & PAGE_GUARD) return FALSE;
    p = mbi.Protect & 0xFFUL;
    if (required_protect == 1) {
        return p == PAGE_EXECUTE || p == PAGE_EXECUTE_READ || p == PAGE_EXECUTE_READWRITE || p == PAGE_EXECUTE_WRITECOPY;
    }
    return p == PAGE_READONLY || p == PAGE_READWRITE || p == PAGE_WRITECOPY || p == PAGE_EXECUTE_READ || p == PAGE_EXECUTE_READWRITE || p == PAGE_EXECUTE_WRITECOPY;
}
static BOOL hash_matches_exe(void) {
    char path[520];
    DWORD n = GetModuleFileNameA(NULL, path, sizeof(path));
    HANDLE f;
    DWORD provider = 0, hash = 0, got = 0, cb = 32;
    BYTE buf[1024], digest[32];
    int i;
    BOOL ok = FALSE;
    if (!n || n >= sizeof(path)) return FALSE;
    f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return FALSE;
    if (!CryptAcquireContextA(&provider, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) goto done;
    if (!CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash)) goto done;
    for (;;) {
        got = 0;
        if (!ReadFile(f, buf, sizeof(buf), &got, NULL)) goto done;
        if (!got) break;
        if (!CryptHashData(hash, buf, got, 0)) goto done;
    }
    if (!CryptGetHashParam(hash, HP_HASHVAL, digest, &cb, 0) || cb != 32) goto done;
    for (i = 0; i < 32; ++i) if (digest[i] != kExpectedSha[i]) goto done;
    ok = TRUE;
done:
    if (hash) CryptDestroyHash(hash);
    if (provider) CryptReleaseContext(provider, 0);
    CloseHandle(f);
    return ok;
}
static void log_line(const char *text) {
    char path[520];
    const char suffix[]="TISHKA_STRETCH.log";
    DWORD n=GetModuleFileNameA(NULL,path,sizeof(path));
    int i, start=-1, j, len=0;
    HANDLE f;
    DWORD wrote=0;
    if (!n || n>=sizeof(path)) return;
    for (i=0;i<(int)n;i++) if (path[i]=='\\' || path[i]=='/') start=i+1;
    if (start<0) return;
    for (j=0;suffix[j];j++) path[start+j]=suffix[j];
    path[start+j]=0;
    /* Volatile byte reads keep clang-cl from synthesizing a CRT strlen call. */
    while (*(volatile const char *)(text + len)) len++;
    f=CreateFileA(path,FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if (f==INVALID_HANDLE_VALUE) return;
    WriteFile(f,text,(DWORD)len,&wrote,NULL);
    WriteFile(f,"\r\n",2,&wrote,NULL);
    CloseHandle(f);
}
static BOOL validate_host(void) {
    volatile BYTE *base = (volatile BYTE *)kGameBase;
    DWORD peoff, imagesize;
    WORD machine, magic, sections;
    float current;
    if ((DWORD)GetModuleHandleA(NULL) != kGameBase) { g_status = 1; return FALSE; }
    if (base[0] != 'M' || base[1] != 'Z') { g_status = 2; return FALSE; }
    peoff = *(volatile DWORD *)(base + 0x3C);
    if (peoff < 0x40 || peoff > 0x1000) { g_status = 3; return FALSE; }
    if (*(volatile DWORD *)(base + peoff) != 0x00004550UL) { g_status = 4; return FALSE; }
    machine = *(volatile WORD *)(base + peoff + 4);
    sections = *(volatile WORD *)(base + peoff + 6);
    magic = *(volatile WORD *)(base + peoff + 24);
    imagesize = *(volatile DWORD *)(base + peoff + 24 + 56);
    if (machine != 0x014C || magic != 0x010B || sections != 11 || imagesize != kGameImageSize) { g_status = 5; return FALSE; }
    if (!hash_matches_exe()) { g_status = 6; return FALSE; }
    if (!is_image_address(kPlantAddress, 16, 1)) { g_status = 7; return FALSE; }
    if (!is_image_address(kAspectAddress, 4, 0)) { g_status = 8; return FALSE; }
    current = *(volatile float *)kAspectAddress;
    if (!(current == current) || current < 0.5f || current > 3.0f) { g_status = 9; return FALSE; }
    g_original_ratio = current;
    g_original_saved = TRUE;
    g_ratio = current;
    g_status = 0;
    return TRUE;
}
static BOOL write_aspect(float value) {
    volatile float *p = (volatile float *)kAspectAddress;
    DWORD oldp, ignored;
    if (!is_image_address(kAspectAddress, 4, 0)) return FALSE;
    if (!VirtualProtect((LPVOID)p, 4, PAGE_READWRITE, &oldp)) return FALSE;
    *p = clamp_ratio(value);
    if (!VirtualProtect((LPVOID)p, 4, oldp, &ignored)) return FALSE;
    return TRUE;
}
static void restore_aspect(void) {
    if (g_original_saved) (void)write_aspect(g_original_ratio);
}

static HRESULT STDMETHODCALLTYPE create_device_hook(void *self, UINT adapter, UINT type, HWND focus, DWORD behavior, D3DPRESENT_PARAMETERS *pp, void **outdev);
static HRESULT STDMETHODCALLTYPE end_scene_hook(void *device);
static HRESULT STDMETHODCALLTYPE reset_hook(void *device, D3DPRESENT_PARAMETERS *pp);
static HRESULT STDMETHODCALLTYPE present_hook(void *device, const RECT *src, const RECT *dst, HWND wnd, const void *dirty);
static float __cdecl calculate_aspect_hook(void);
static void menu_close(BOOL restore_game_clip);
static void poll_menu_mouse(void);
static BOOL WINAPI set_cursor_pos_hook(int x, int y);
static BOOL WINAPI clip_cursor_hook(const RECT *rect);
static int WINAPI show_cursor_hook(BOOL show);
static BOOL set_exclusive_present_parameters(void *d3d9, UINT adapter, HWND window, D3DPRESENT_PARAMETERS *pp);
static HRESULT try_exclusive_reset(void *device);

static BOOL hook_one(void *target, void *detour, void **original, BOOL *flag) {
    int s;
    if (!target || *flag) return *flag;
    s = MH_CreateHook_p(target, detour, original);
    if (s != 0) { g_hook_status = 100 + s; return FALSE; }
    s = MH_EnableHook_p(target);
    if (s != 0) { g_hook_status = 200 + s; (void)MH_RemoveHook_p(target); return FALSE; }
    *flag = TRUE;
    return TRUE;
}
static BOOL install_device_hooks(void *device) {
    void **vt = *(void ***)device;
    BOOL ok = TRUE;
    if (!g_end_scene_hooked && !g_present_hooked) {
        g_end_scene_target = vt[42];
        if (!hook_one(g_end_scene_target, (void *)end_scene_hook, (void **)&g_original_end_scene, &g_end_scene_hooked)) {
            g_present_target = vt[17];
            ok = hook_one(g_present_target, (void *)present_hook, (void **)&g_original_present, &g_present_hooked);
        }
    }
    if (!g_reset_hooked) {
        g_reset_target = vt[16];
        (void)hook_one(g_reset_target, (void *)reset_hook, (void **)&g_original_reset, &g_reset_hooked);
    }
    return ok;
}

static BOOL set_exclusive_present_parameters(void *d3d9, UINT adapter, HWND window, D3DPRESENT_PARAMETERS *pp) {
    D3DDISPLAYMODE mode;
    void **vt;
    typedef HRESULT (STDMETHODCALLTYPE *GetAdapterDisplayModeFn)(void *, UINT, D3DDISPLAYMODE *);
    GetAdapterDisplayModeFn get_mode;
    if (!d3d9 || !window || !pp) return FALSE;
    vt = *(void ***)d3d9;
    /* IDirect3D9::GetAdapterDisplayMode is vtable slot 8. */
    get_mode = (GetAdapterDisplayModeFn)vt[8];
    if (!get_mode || get_mode(d3d9, adapter, &mode) < 0) return FALSE;
    if (!mode.Width || !mode.Height || !mode.Format) return FALSE;
    pp->BackBufferWidth = mode.Width;
    pp->BackBufferHeight = mode.Height;
    pp->BackBufferFormat = mode.Format;
    if (!pp->BackBufferCount) pp->BackBufferCount = 1;
    pp->hDeviceWindow = window;
    pp->Windowed = FALSE;
    /* Let D3D9 choose the adapter's default compatible refresh rate. */
    pp->FullScreen_RefreshRateInHz = 0;
    return TRUE;
}

static HRESULT STDMETHODCALLTYPE create_device_hook(void *self, UINT adapter, UINT type, HWND focus, DWORD behavior, D3DPRESENT_PARAMETERS *pp, void **outdev) {
    HRESULT hr;
    HWND target = pp && pp->hDeviceWindow ? pp->hDeviceWindow : focus;
    BOOL attempted = FALSE;
    D3DPRESENT_PARAMETERS original_pp;
    InterlockedIncrement(&g_active_hooks);

    /* Do not touch the hidden probe or arbitrary background D3D windows.
       The first active game window is the only CreateDevice candidate. */
    if (!g_exclusive_requested && pp && target && target != g_dummy_window &&
        focus && target == focus &&
        (!g_get_foreground_window || g_get_foreground_window() == target)) {
        original_pp = *pp;
        if (set_exclusive_present_parameters(self, adapter, target, pp)) {
            attempted = TRUE;
            g_exclusive_requested = 1;
            hr = g_original_create_device(self, adapter, type, focus, behavior, pp, outdev);
            if (hr >= 0 && outdev && *outdev) {
                g_game_window = target;
                g_game_adapter = adapter;
                g_exclusive_active = 1;
                g_exclusive_reset_pending = 0;
                log_line("TISHKA STRETCH: exclusive fullscreen requested at adapter desktop mode");
            } else {
                *pp = original_pp;
                if (outdev) *outdev = NULL;
                hr = g_original_create_device(self, adapter, type, focus, behavior, pp, outdev);
                g_exclusive_active = 0;
                g_exclusive_reset_pending = 1;
                log_line("TISHKA STRETCH: exclusive CreateDevice failed; original parameters retried");
            }
        }
    }
    if (!attempted) {
        hr = g_original_create_device(self, adapter, type, focus, behavior, pp, outdev);
    }
    if (hr >= 0 && outdev && *outdev && !g_stop) (void)install_device_hooks(*outdev);
    InterlockedDecrement(&g_active_hooks);
    return hr;
}


static void menu_layout(RECT *client, int *left, int *top) {
    int w = client->right - client->left;
    int h = client->bottom - client->top;
    *left = (w > 580) ? (w - 560) / 2 : 10;
    *top = (h > 450) ? (h - 430) / 2 : 10;
}
static DWORD *device_vtable(void *device) { return (DWORD *)(*(void ***)device); }
static void d3d_set_state(void *device, DWORD state, DWORD value) {
    typedef HRESULT (STDMETHODCALLTYPE *SetRenderStateFn)(void *, DWORD, DWORD);
    ((SetRenderStateFn)device_vtable(device)[57])(device, state, value);
}
static void d3d_draw_rect(void *device, float x, float y, float w, float h, DWORD color) {
    TLVERTEX v[6];
    typedef HRESULT (STDMETHODCALLTYPE *SetFVFFn)(void *, DWORD);
    typedef HRESULT (STDMETHODCALLTYPE *DrawPrimitiveUPFn)(void *, DWORD, UINT, const void *, UINT);
    float x2=x+w, y2=y+h;
    v[0]=(TLVERTEX){x,y,0.0f,1.0f,color};
    v[1]=(TLVERTEX){x2,y,0.0f,1.0f,color};
    v[2]=(TLVERTEX){x2,y2,0.0f,1.0f,color};
    v[3]=(TLVERTEX){x,y,0.0f,1.0f,color};
    v[4]=(TLVERTEX){x2,y2,0.0f,1.0f,color};
    v[5]=(TLVERTEX){x,y2,0.0f,1.0f,color};
    ((SetFVFFn)device_vtable(device)[89])(device, D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    ((DrawPrimitiveUPFn)device_vtable(device)[83])(device, D3DPT_TRIANGLELIST, 2, v, sizeof(TLVERTEX));
}
static void d3d_text(LPCWSTR text, int x, int y, int w, int h, DWORD color, DWORD flags) {
    RECT r;
    FontDrawTextWFn draw;
    if (!g_font) return;
    r.left=x; r.top=y; r.right=x+w; r.bottom=y+h;
    draw=(FontDrawTextWFn)(*(void ***)g_font)[15];
    draw(g_font, NULL, text, -1, &r, flags|DT_NOCLIP, color);
}
static void draw_menu(void *device) {
    void **vt = *(void ***)device;
    void *stateblock = NULL;
    typedef HRESULT (STDMETHODCALLTYPE *CreateStateBlockFn)(void *, DWORD, void **);
    typedef HRESULT (STDMETHODCALLTYPE *SetTextureFn)(void *, DWORD, void *);
    typedef HRESULT (STDMETHODCALLTYPE *SetVertexShaderFn)(void *, void *);
    typedef HRESULT (STDMETHODCALLTYPE *SetPixelShaderFn)(void *, void *);
    typedef HRESULT (STDMETHODCALLTYPE *SetTextureStageStateFn)(void *, DWORD, DWORD, DWORD);
    typedef HRESULT (STDMETHODCALLTYPE *CaptureApplyFn)(void *);
    RECT cr;
    int ox, oy, knob;
    float t;
    wchar_t ratio_text[32];
    int iv=(int)(clamp_ratio(g_ratio)*100.0f+0.5f);
    if (!g_game_window || !g_font) return;
    if (!GetClientRect(g_game_window, &cr)) return;
    menu_layout(&cr,&ox,&oy);
    ((CreateStateBlockFn)vt[59])(device,D3DSBT_ALL,&stateblock);
    if (stateblock) ((CaptureApplyFn)(*(void ***)stateblock)[4])(stateblock);
    d3d_set_state(device,D3DRS_ZENABLE,0);
    d3d_set_state(device,D3DRS_ZWRITEENABLE,0);
    d3d_set_state(device,D3DRS_ALPHATESTENABLE,0);
    d3d_set_state(device,D3DRS_ALPHABLENDENABLE,1);
    d3d_set_state(device,D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);
    d3d_set_state(device,D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
    d3d_set_state(device,D3DRS_CULLMODE,D3DCULL_NONE);
    ((SetTextureFn)vt[65])(device,0,NULL);
    /* IDirect3DDevice9 vtable: SetVertexShader=92, CreatePixelShader=106,
       SetPixelShader=107. Calling slot 106 as a two-argument setter is an ABI
       mismatch: CreatePixelShader has an extra ppShader output argument and
       pops a different stack size on x86. */
    ((SetVertexShaderFn)vt[92])(device,NULL);
    ((SetPixelShaderFn)vt[107])(device,NULL);
    ((SetTextureStageStateFn)vt[67])(device,0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
    ((SetTextureStageStateFn)vt[67])(device,0,D3DTSS_COLORARG1,D3DTA_DIFFUSE);
    ((SetTextureStageStateFn)vt[67])(device,0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
    ((SetTextureStageStateFn)vt[67])(device,0,D3DTSS_ALPHAARG1,D3DTA_DIFFUSE);

    d3d_draw_rect(device,(float)ox,(float)oy,560,430,ARGB(248,8,12,22));
    d3d_draw_rect(device,(float)(ox+2),(float)(oy+2),556,426,ARGB(255,13,19,32));
    d3d_draw_rect(device,(float)(ox+28),(float)(oy+27),5,35,ARGB(255,50,190,235));
    d3d_text(L"TISHKA STRETCH",ox+48,oy+22,300,30,ARGB(255,241,247,255),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"AMAZING ONLINE  //  ASPECT CONTROL",ox+49,oy+51,340,18,ARGB(255,135,156,184),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+348),(float)(oy+27),124,29,ARGB(255,24,57,51));
    d3d_draw_rect(device,(float)(ox+482),(float)(oy+9),28,28,ARGB(255,31,44,64));
    d3d_text(L"-",ox+482,oy+7,28,27,ARGB(255,211,225,242),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+516),(float)(oy+9),28,28,ARGB(255,31,44,64));
    d3d_text(L"X",ox+516,oy+11,28,24,ARGB(255,211,225,242),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text((g_status==0 && g_hook_status==0)?L"CLIENT READY":L"CHECK CLIENT",ox+352,oy+32,116,18,(g_status==0 && g_hook_status==0)?ARGB(255,128,238,200):ARGB(255,255,158,166),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+27),(float)(oy+88),506,91,ARGB(255,19,28,45));
    d3d_text(L"Enable screen stretch",ox+48,oy+106,300,24,ARGB(255,236,243,255),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"Applies aspect ratio to the active game renderer",ox+49,oy+133,360,18,ARGB(255,132,151,179),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+447),(float)(oy+112),65,34,g_stretch_enabled?ARGB(255,25,145,127):ARGB(255,47,61,83));
    d3d_draw_rect(device,(float)(ox+(g_stretch_enabled?488:452)),(float)(oy+117),24,24,ARGB(255,235,246,255));
    d3d_draw_rect(device,(float)(ox+27),(float)(oy+194),506,166,ARGB(255,19,28,45));
    d3d_text(L"Aspect ratio",ox+48,oy+209,250,24,ARGB(255,236,243,255),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    ratio_text[0]=(wchar_t)(L'0'+(iv/100)%10); ratio_text[1]=L'.';
    ratio_text[2]=(wchar_t)(L'0'+(iv/10)%10); ratio_text[3]=(wchar_t)(L'0'+iv%10);
    ratio_text[4]=L' '; ratio_text[5]=L':'; ratio_text[6]=L'1'; ratio_text[7]=0;
    d3d_text(ratio_text,ox+419,oy+208,100,24,ARGB(255,87,205,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"Adjust horizontal aspect ratio",ox+49,oy+237,360,18,ARGB(255,132,151,179),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_draw_rect(device,(float)(ox+49),(float)(oy+274),462,7,ARGB(255,46,61,84));
    t=(clamp_ratio(g_ratio)-kRatioMin)/(kRatioMax-kRatioMin);
    knob=ox+52+(int)(456.0f*t+0.5f);
    d3d_draw_rect(device,(float)(ox+52),(float)(oy+274),(float)(knob-(ox+52)),7,ARGB(255,50,174,226));
    d3d_draw_rect(device,(float)(knob-8),(float)(oy+268),16,19,ARGB(255,231,247,255));
    d3d_text(L"1.00 : 1",ox+49,oy+289,100,16,ARGB(255,132,151,179),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    d3d_text(L"4.00 : 1",ox+425,oy+289,86,16,ARGB(255,132,151,179),DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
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
    d3d_text(L"UNLOAD",ox+390,oy+383,140,26,ARGB(255,255,192,199),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    if (stateblock) {
        ((CaptureApplyFn)(*(void ***)stateblock)[5])(stateblock);
        vcall_release(stateblock);
    }
}

static void update_ratio_mouse(int x, int ox) {
    float t;
    int local=x-ox;
    if (local<52) local=52;
    if (local>508) local=508;
    t=(float)(local-52)/456.0f;
    g_ratio=clamp_ratio(kRatioMin+t*(kRatioMax-kRatioMin));
}
static BOOL game_is_foreground(void) {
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
static void restore_cursor_base(void) {
    int guard=0;
    if (g_cursor_count < g_cursor_base_count) {
        while (g_cursor_count < g_cursor_base_count && guard++ < 256)
            g_cursor_count=original_show_cursor(TRUE);
    } else if (g_cursor_count > g_cursor_base_count) {
        while (g_cursor_count > g_cursor_base_count && guard++ < 256)
            g_cursor_count=original_show_cursor(FALSE);
    }
    g_cursor_calls=0;
}
static void show_menu_cursor(void) {
    int c;
    if (g_get_clip_cursor && g_get_clip_cursor(&g_saved_clip)) g_clip_saved=TRUE;
    else g_clip_saved=FALSE;
    (void)original_clip_cursor(NULL);
    g_cursor_calls=0;
    c=original_show_cursor(TRUE);
    g_cursor_base_count=c-1;
    ++g_cursor_calls;
    g_cursor_count=c;
    while (c<0 && g_cursor_calls<256) {
        c=original_show_cursor(TRUE);
        ++g_cursor_calls;
        g_cursor_count=c;
    }
    /* Do not capture the whole game window. The desktop and taskbar remain usable. */
}
static void ensure_menu_cursor_visible(void) {
    int c;
    if ((!g_menu_visible && !g_menu_deactivated) || (!g_app_active && !g_menu_deactivated)) return;
    if (g_cursor_count < 0 && g_cursor_calls < 256) {
        c=original_show_cursor(TRUE);
        ++g_cursor_calls;
        g_cursor_count=c;
    }
}
static void menu_close(BOOL restore_game_clip) {
    LONG was_visible = g_menu_visible;
    g_menu_visible=0;
    g_menu_deactivated=0;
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
    restore_cursor_base();
    if (was_visible) log_line("TISHKA STRETCH: menu closed; input/cursor released");
}
static void menu_deactivate(void) {
    if (!g_menu_visible && !g_menu_deactivated) return;
    g_menu_visible=0;
    g_menu_deactivated=1;
    g_dragging=0;
    g_mouse_down=0;
    if (g_capture_owned && g_release_capture) {
        (void)g_release_capture();
        g_capture_owned=FALSE;
    }
    /* Keep the desktop cursor visible while Amazing is minimized or Alt-Tabbed. */
    (void)original_clip_cursor(NULL);
    log_line("TISHKA STRETCH: app deactivated; desktop input released");
}
static void restore_after_deactivate(void) {
    if (!g_menu_deactivated) return;
    g_menu_deactivated=0;
    g_app_active=1;
    g_exclusive_reset_pending=1;
    restore_cursor_base();
    if (g_clip_saved) (void)original_clip_cursor(&g_saved_clip);
    g_clip_saved=FALSE;
    log_line("TISHKA STRETCH: app reactivated; game cursor state restored");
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
    ensure_menu_cursor_visible();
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
}
LRESULT WINAPI tishka_game_wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    LRESULT result=0;
    BOOL inside=FALSE;
    InterlockedIncrement(&g_active_wndproc);

    /* Alt+Tab and system commands are never converted into synthetic
       minimization. The original game WndProc receives them unchanged. */
    if (msg==WM_ACTIVATEAPP) {
        if (!wp) {
            g_app_active=0;
            menu_deactivate();
        } else {
            g_app_active=1;
            g_exclusive_reset_pending=1;
            restore_after_deactivate();
        }
    } else if (msg==WM_KILLFOCUS) {
        g_app_active=0;
        menu_deactivate();
    } else if (msg==WM_SETFOCUS) {
        g_app_active=1;
        g_exclusive_reset_pending=1;
        restore_after_deactivate();
    } else if (msg==WM_CAPTURECHANGED) {
        g_capture_owned=FALSE;
        g_dragging=0;
    } else if (msg==WM_SYSCOMMAND && (wp & 0xFFF0UL)==SC_MINIMIZE) {
        menu_deactivate();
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
        if (msg==WM_LBUTTONDOWN && inside && GetClientRect(hwnd,&rc)) {
            (void)on_game_click(x,y,&rc);
            g_mouse_down=1;
            result=0;
            goto done;
        }
        if (msg==WM_LBUTTONUP && (inside || g_dragging)) {
            g_dragging=0;
            g_mouse_down=0;
            if (g_capture_owned && g_release_capture) {
                (void)g_release_capture();
                g_capture_owned=FALSE;
            }
            result=0;
            goto done;
        }
        if (msg==WM_MOUSEMOVE && g_dragging) {
            int ox,oy;
            menu_layout(&rc,&ox,&oy);
            update_ratio_mouse(x,ox);
            if (g_stretch_enabled) g_ratio_write_ok=write_aspect(g_ratio);
            result=0;
            goto done;
        }
        if (msg==WM_MOUSEWHEEL && inside) {
            result=0;
            goto done;
        }
        if (msg==WM_MOUSEMOVE && inside) {
            result=0;
            goto done;
        }
    }

    if (g_old_wndproc) result=CallWindowProcA(g_old_wndproc,hwnd,msg,wp,lp);
    else result=0;
done:
    InterlockedDecrement(&g_active_wndproc);
    return result;
}
static BOOL WINAPI set_cursor_pos_hook(int x, int y) {
    BOOL result;
    InterlockedIncrement(&g_active_hooks);
    if (g_menu_visible && g_app_active && game_is_foreground()) result=TRUE;
    else result=g_original_set_cursor_pos ? g_original_set_cursor_pos(x,y) : SetCursorPos(x,y);
    InterlockedDecrement(&g_active_hooks);
    return result;
}
static BOOL WINAPI clip_cursor_hook(const RECT *rect) {
    BOOL result;
    InterlockedIncrement(&g_active_hooks);
    if (g_menu_visible && g_app_active && game_is_foreground()) {
        if (g_original_clip_cursor) result=g_original_clip_cursor(NULL);
        else result=ClipCursor(NULL);
    } else {
        result=g_original_clip_cursor ? g_original_clip_cursor(rect) : ClipCursor(rect);
    }
    InterlockedDecrement(&g_active_hooks);
    return result;
}
static int WINAPI show_cursor_hook(BOOL show) {
    int result;
    InterlockedIncrement(&g_active_hooks);
    if (g_menu_visible && g_app_active && game_is_foreground()) result=g_cursor_count;
    else if (g_original_show_cursor) {
        result=g_original_show_cursor(show);
        g_cursor_count=result;
    } else result=ShowCursor(show);
    InterlockedDecrement(&g_active_hooks);
    return result;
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

static void create_device_resources(void *device) {
    HMODULE dx;
    if (!g_d3dx_module) {
        dx=GetModuleHandleA("d3dx9_43.dll");
        if (!dx) dx=LoadLibraryA("d3dx9_43.dll");
        g_d3dx_module=dx;
        if (dx) D3DXCreateFontW_p=(D3DXCreateFontWFn)GetProcAddress(dx,"D3DXCreateFontW");
    }
    if (!g_font && D3DXCreateFontW_p) {
        HRESULT hr=D3DXCreateFontW_p(device,16,0,FW_BOLD,1,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI",&g_font);
        g_font_status=(hr>=0 && g_font)?0:1;
        log_line(g_font_status==0?"TISHKA STRETCH: D3DX font ready":"TISHKA STRETCH: D3DX font creation failed");
    } else if (!D3DXCreateFontW_p) { g_font_status=2; log_line("TISHKA STRETCH: D3DXCreateFontW export not found"); }
    if (g_game_window && !g_old_wndproc) {
        LONG prev=GetWindowLongA(g_game_window,GWL_WNDPROC);
        g_old_wndproc=(WNDPROC)(LONG_PTR)prev;
        if (g_old_wndproc) SetWindowLongA(g_game_window,GWL_WNDPROC,(LONG)(LONG_PTR)tishka_game_wndproc);
    }
}
static void capture_game_device(void *device) {
    D3DDEVICE_CREATION_PARAMETERS cp;
    typedef HRESULT (STDMETHODCALLTYPE *GetCreationParametersFn)(void *, D3DDEVICE_CREATION_PARAMETERS *);
    void **vt=*(void ***)device;
    if (((GetCreationParametersFn)vt[9])(device,&cp)>=0 && cp.hFocusWindow) {
        g_game_device=device;
        g_game_adapter=cp.AdapterOrdinal;
        if (!g_exclusive_active) g_exclusive_reset_pending=1;
        if (g_game_window!=cp.hFocusWindow) {
            if (g_game_window && g_old_wndproc) SetWindowLongA(g_game_window,GWL_WNDPROC,(LONG)(LONG_PTR)g_old_wndproc);
            g_game_window=cp.hFocusWindow;
            g_old_wndproc=NULL;
        }
        if (g_get_foreground_window) g_app_active=(g_get_foreground_window()==g_game_window);
    }
    create_device_resources(device);
    if (!g_device_captured) { g_device_captured=TRUE; log_line("TISHKA STRETCH: actual game D3D9 device captured"); }
}

static HRESULT try_exclusive_reset(void *device) {
    D3DPRESENT_PARAMETERS pp;
    void *swap_chain=NULL;
    void **device_vt;
    void **chain_vt;
    HRESULT hr;
    typedef HRESULT (STDMETHODCALLTYPE *GetSwapChainFn)(void *, UINT, void **);
    typedef HRESULT (STDMETHODCALLTYPE *GetPresentParametersFn)(void *, D3DPRESENT_PARAMETERS *);

    if (!device || device!=g_game_device || !g_original_reset || !g_d3d9 || !g_game_window) return -1;
    if (!g_app_active || !game_is_foreground()) return -1;
    device_vt=*(void ***)device;
    hr=((GetSwapChainFn)device_vt[14])(device,0,&swap_chain);
    if (hr<0 || !swap_chain) return hr;
    chain_vt=*(void ***)swap_chain;
    hr=((GetPresentParametersFn)chain_vt[9])(swap_chain,&pp);
    vcall_release(swap_chain);
    if (hr<0) return hr;

    if (!pp.Windowed) {
        g_exclusive_active=1;
        g_exclusive_reset_pending=0;
        return 0;
    }
    if (!set_exclusive_present_parameters(g_d3d9,g_game_adapter,g_game_window,&pp)) {
        g_exclusive_reset_pending=0;
        log_line("TISHKA STRETCH: adapter mode query failed; exclusive Reset skipped");
        return -1;
    }
    if (g_font) (void)((HRESULT (STDMETHODCALLTYPE *)(void *))(*(void ***)g_font)[16])(g_font);
    hr=g_original_reset(device,&pp);
    if (hr>=0) {
        if (g_font) (void)((HRESULT (STDMETHODCALLTYPE *)(void *))(*(void ***)g_font)[17])(g_font);
        g_exclusive_active=1;
        log_line("TISHKA STRETCH: existing game device switched to exclusive fullscreen");
    } else {
        /* Do not spin on a failed Reset: the game owns normal D3D9 device-loss recovery. */
        log_line("TISHKA STRETCH: exclusive Reset failed; waiting for game's device recovery");
    }
    g_exclusive_reset_pending=0;
    return hr;
}

static HRESULT STDMETHODCALLTYPE end_scene_hook(void *device) {
    HRESULT hr;
    InterlockedIncrement(&g_active_hooks);
    if (!g_stop) {
        capture_game_device(device);
        {
            BOOL f1=(GetAsyncKeyState(VK_F1)&(SHORT)0x8000)!=0;
            if (g_get_foreground_window && g_game_window && g_get_foreground_window()!=g_game_window) {
                if (g_menu_visible) menu_deactivate();
            } else if (g_get_foreground_window && g_game_window && g_get_foreground_window()==g_game_window) {
                if (g_menu_deactivated) restore_after_deactivate();
                if (f1 && !g_last_f1 && g_app_active) {
                    if (g_menu_visible) menu_close(TRUE);
                    else { g_menu_visible=1; show_menu_cursor(); }
                }
            } else if (f1 && !g_last_f1 && g_app_active) {
                if (g_menu_visible) menu_close(TRUE);
                else { g_menu_visible=1; show_menu_cursor(); }
            }
            g_last_f1=f1;
        }
        if (g_menu_visible && (GetAsyncKeyState(VK_ESCAPE)&1)) menu_close(TRUE);
        if (g_menu_visible) poll_menu_mouse();
        if (g_stretch_enabled) { g_ratio_write_ok=write_aspect(g_ratio); if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect global write failed"); }
        if (g_menu_visible && g_font) draw_menu(device);
    }
    hr=g_original_end_scene?g_original_end_scene(device):0;
    InterlockedDecrement(&g_active_hooks);
    return hr;
}
static HRESULT STDMETHODCALLTYPE reset_hook(void *device, D3DPRESENT_PARAMETERS *pp) {
    HRESULT hr;
    InterlockedIncrement(&g_active_hooks);
    if (g_font) ((HRESULT (STDMETHODCALLTYPE *)(void *))(*(void ***)g_font)[16])(g_font);
    if (g_state_block) { vcall_release(g_state_block); g_state_block=NULL; }
    if (device==g_game_device && g_app_active && pp) {
        if (set_exclusive_present_parameters(g_d3d9,g_game_adapter,g_game_window,pp))
            log_line("TISHKA STRETCH: keeping game Reset in exclusive fullscreen mode");
    }
    hr=g_original_reset?g_original_reset(device,pp):-1;
    if (hr>=0) {
        if (g_font) ((HRESULT (STDMETHODCALLTYPE *)(void *))(*(void ***)g_font)[17])(g_font);
        if (device==g_game_device) {
            g_exclusive_active = pp ? !pp->Windowed : g_exclusive_active;
            if (g_exclusive_active) g_exclusive_reset_pending=0;
        }
    }
    InterlockedDecrement(&g_active_hooks);
    return hr;
}
static float __cdecl calculate_aspect_hook(void) {
    float result;
    InterlockedIncrement(&g_active_hooks);
    if (g_stretch_enabled) result=clamp_ratio(g_ratio);
    else result=g_original_calculate_aspect ? g_original_calculate_aspect() : g_original_ratio;
    InterlockedDecrement(&g_active_hooks);
    return result;
}

static HRESULT STDMETHODCALLTYPE present_hook(void *device, const RECT *src, const RECT *dst, HWND wnd, const void *dirty) {
    HRESULT hr;
    InterlockedIncrement(&g_active_hooks);
    if (!g_stop) {
        capture_game_device(device);
        if (g_exclusive_reset_pending && g_app_active && game_is_foreground())
            (void)try_exclusive_reset(device);

        /* EndScene owns menu rendering when available. Present stays hooked
           for one-time exclusive promotion and focus-return recovery. */
        if (!g_end_scene_hooked) {
            BOOL f1=(GetAsyncKeyState(VK_F1)&(SHORT)0x8000)!=0;
            if (g_get_foreground_window && g_game_window && g_get_foreground_window()!=g_game_window) {
                if (g_menu_visible) menu_deactivate();
            } else if (g_get_foreground_window && g_game_window && g_get_foreground_window()==g_game_window) {
                if (g_menu_deactivated) restore_after_deactivate();
                if (f1 && !g_last_f1 && g_app_active) {
                    if (g_menu_visible) menu_close(TRUE);
                    else { g_menu_visible=1; show_menu_cursor(); }
                }
            } else if (f1 && !g_last_f1 && g_app_active) {
                if (g_menu_visible) menu_close(TRUE);
                else { g_menu_visible=1; show_menu_cursor(); }
            }
            g_last_f1=f1;
            if (g_menu_visible && (GetAsyncKeyState(VK_ESCAPE)&1)) menu_close(TRUE);
            if (g_menu_visible) poll_menu_mouse();
            if (g_stretch_enabled) {
                g_ratio_write_ok=write_aspect(g_ratio);
                if (!g_ratio_write_ok) log_line("TISHKA STRETCH: aspect global write failed");
            }
            if (g_menu_visible && g_font) {
                void **vt=*(void ***)device;
                typedef HRESULT (STDMETHODCALLTYPE *SceneFn)(void *);
                HRESULT begin=((SceneFn)vt[41])(device);
                if (begin>=0) {
                    draw_menu(device);
                    ((SceneFn)vt[42])(device);
                }
            }
        }
    }
    hr=g_original_present?g_original_present(device,src,dst,wnd,dirty):0;
    InterlockedDecrement(&g_active_hooks);
    return hr;
}

static void shutdown_module(void) {
    if (g_end_scene_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_end_scene_target);
    if (g_reset_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_reset_target);
    if (g_present_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_present_target);
    if (g_calculate_aspect_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_calculate_aspect_target);
    if (g_create_device_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_create_device_target);
    if (g_set_cursor_pos_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_set_cursor_pos_target);
    if (g_clip_cursor_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_clip_cursor_target);
    if (g_show_cursor_hooked && MH_DisableHook_p) (void)MH_DisableHook_p(g_show_cursor_target);
    if (g_menu_deactivated && !g_app_active) {
        /* Unloading while alt-tabbed: leave the desktop cursor visible. */
        g_menu_visible=0;
        g_menu_deactivated=0;
        g_dragging=0;
        g_mouse_down=0;
        if (g_capture_owned && g_release_capture) (void)g_release_capture();
        g_capture_owned=FALSE;
        (void)original_clip_cursor(NULL);
        g_clip_saved=FALSE;
        g_cursor_calls=0;
    } else {
        menu_close(TRUE);
    }
    g_stop=1;
    if (g_game_window && g_old_wndproc) {
        if ((WNDPROC)(LONG_PTR)GetWindowLongA(g_game_window,GWL_WNDPROC)==tishka_game_wndproc)
            SetWindowLongA(g_game_window,GWL_WNDPROC,(LONG)(LONG_PTR)g_old_wndproc);
    }
    while (g_active_hooks || g_active_wndproc) Sleep(10);
    restore_aspect();
    if (g_cursor_calls>0) { while (g_cursor_calls>0) { ShowCursor(FALSE); --g_cursor_calls; } }
    if (g_font) { vcall_release(g_font); g_font=NULL; }
    if (g_state_block) { vcall_release(g_state_block); g_state_block=NULL; }
    if (g_dummy_device) { vcall_release(g_dummy_device); g_dummy_device=NULL; }
    if (g_d3d9) { vcall_release(g_d3d9); g_d3d9=NULL; }
    if (g_dummy_window) { DestroyWindow(g_dummy_window); g_dummy_window=NULL; }
    if (g_end_scene_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_end_scene_target);
    if (g_reset_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_reset_target);
    if (g_present_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_present_target);
    if (g_calculate_aspect_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_calculate_aspect_target);
    if (g_create_device_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_create_device_target);
    if (g_set_cursor_pos_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_set_cursor_pos_target);
    if (g_clip_cursor_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_clip_cursor_target);
    if (g_show_cursor_hooked && MH_RemoveHook_p) (void)MH_RemoveHook_p(g_show_cursor_target);
    if (g_d3dx_module) { /* d3dx9_43 may be shared by the host; do not FreeLibrary */ }
}

static DWORD WINAPI worker(LPVOID unused) {
    HMODULE d3d, mh;
    int i, init_status;
    void **d3d_vt, **dev_vt;
    D3DPRESENT_PARAMETERS pp;
    HRESULT hr;
    (void)unused;
    log_line("TISHKA STRETCH 1.5: injected; checking Amazing Online image");
    if (!validate_host()) {
        log_line("TISHKA STRETCH: host validation failed");
        /* Do not install hooks or show an unrelated window on an unverified host. */
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module();
        FreeLibraryAndExitThread(g_module,0);
        return 0;
    }
    log_line("TISHKA STRETCH: host image verified");
    for (i=0;i<200 && !g_stop;i++) {
        d3d=GetModuleHandleA("d3d9.dll");
        mh=GetModuleHandleA("MinHook.x86.dll");
        if (d3d && mh) break;
        Sleep(100);
    }
    if (i>=200 || !d3d || !mh) {
        g_hook_status=1;
        log_line("TISHKA STRETCH: d3d9.dll or MinHook.x86.dll not found");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    log_line("TISHKA STRETCH: d3d9 and MinHook modules found");
    g_min_hook_module=mh;
    MH_Initialize_p=(MH_InitializeFn)GetProcAddress(mh,"MH_Initialize");
    MH_CreateHook_p=(MH_CreateHookFn)GetProcAddress(mh,"MH_CreateHook");
    MH_EnableHook_p=(MH_EnableHookFn)GetProcAddress(mh,"MH_EnableHook");
    MH_DisableHook_p=(MH_DisableHookFn)GetProcAddress(mh,"MH_DisableHook");
    MH_RemoveHook_p=(MH_RemoveHookFn)GetProcAddress(mh,"MH_RemoveHook");
    if (!MH_Initialize_p || !MH_CreateHook_p || !MH_EnableHook_p || !MH_DisableHook_p || !MH_RemoveHook_p) {
        g_hook_status=2;
        log_line("TISHKA STRETCH: MinHook exports are incomplete");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    init_status=MH_Initialize_p();
    if (init_status!=0 && init_status!=1) {
        g_hook_status=10+init_status;
        log_line("TISHKA STRETCH: MinHook initialization failed");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    {
        HMODULE user32=GetModuleHandleA("user32.dll");
        if (user32) {
            g_get_foreground_window=(GetForegroundWindowFn)GetProcAddress(user32,"GetForegroundWindow");
            g_get_cursor_pos=(GetCursorPosFn)GetProcAddress(user32,"GetCursorPos");
            g_screen_to_client=(ScreenToClientFn)GetProcAddress(user32,"ScreenToClient");
            g_get_clip_cursor=(GetClipCursorFn)GetProcAddress(user32,"GetClipCursor");
            g_set_capture=(SetCaptureFn)GetProcAddress(user32,"SetCapture");
            g_release_capture=(ReleaseCaptureFn)GetProcAddress(user32,"ReleaseCapture");
        }
        install_cursor_hooks();
    }
    Direct3DCreate9_p=(Direct3DCreate9Fn)GetProcAddress(d3d,"Direct3DCreate9");
    if (!Direct3DCreate9_p) {
        g_hook_status=3;
        log_line("TISHKA STRETCH: Direct3DCreate9 export not found");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    g_dummy_window=CreateWindowExA(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,"STATIC","TISHKA_STRETCH_DUMMY",WS_POPUP,-32000,-32000,64,64,NULL,NULL,GetModuleHandleA(NULL),NULL);
    if (!g_dummy_window) {
        g_hook_status=4;
        log_line("TISHKA STRETCH: hidden D3D helper window creation failed");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    g_d3d9=Direct3DCreate9_p(D3D_SDK_VERSION);
    if (!g_d3d9) {
        g_hook_status=5;
        log_line("TISHKA STRETCH: Direct3DCreate9 returned NULL");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    for (i=0;i<(int)sizeof(pp)/4;i++) ((DWORD *)&pp)[i]=0;
    pp.BackBufferWidth=64; pp.BackBufferHeight=64; pp.BackBufferFormat=0; pp.BackBufferCount=1;
    pp.SwapEffect=D3DSWAPEFFECT_DISCARD; pp.hDeviceWindow=g_dummy_window; pp.Windowed=TRUE; pp.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
    d3d_vt=*(void ***)g_d3d9;
    g_create_device_target=d3d_vt[16];
    hr=((D3DCreateDeviceFn)g_create_device_target)(g_d3d9,0,D3DDEVTYPE_HAL,g_dummy_window,D3DCREATE_HARDWARE_VERTEXPROCESSING,&pp,&g_dummy_device);
    if (hr<0 || !g_dummy_device) {
        g_dummy_device=NULL;
        hr=((D3DCreateDeviceFn)g_create_device_target)(g_d3d9,0,D3DDEVTYPE_HAL,g_dummy_window,D3DCREATE_SOFTWARE_VERTEXPROCESSING,&pp,&g_dummy_device);
    }
    if (hr<0 || !g_dummy_device) {
        g_hook_status=6;
        log_line("TISHKA STRETCH: D3D9 dummy device creation failed");
        while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
        shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
    }
    log_line("TISHKA STRETCH: hidden D3D9 probe device created");
    dev_vt=*(void ***)g_dummy_device;
    g_end_scene_target=dev_vt[42];
    g_reset_target=dev_vt[16];
    if (!hook_one(g_end_scene_target,(void *)end_scene_hook,(void **)&g_original_end_scene,&g_end_scene_hooked)) {
        g_present_target=dev_vt[17];
        if (hook_one(g_present_target,(void *)present_hook,(void **)&g_original_present,&g_present_hooked)) {
            log_line("TISHKA STRETCH: Present hook installed as fallback");
        } else {
            log_line("TISHKA STRETCH: EndScene and Present hooks unavailable");
            while (!g_unload_requested) { if (GetAsyncKeyState(0x7B)&1) g_unload_requested=1; Sleep(100); }
            shutdown_module(); FreeLibraryAndExitThread(g_module,0); return 0;
        }
    } else {
        log_line("TISHKA STRETCH: EndScene hook installed");
    }
    if (hook_one(g_reset_target,(void *)reset_hook,(void **)&g_original_reset,&g_reset_hooked)) log_line("TISHKA STRETCH: device Reset hook installed"); else log_line("TISHKA STRETCH: Reset hook unavailable; overlay will attempt to recover on next frame");
    if (!g_present_hooked) {
        g_present_target=dev_vt[17];
        if (hook_one(g_present_target,(void *)present_hook,(void **)&g_original_present,&g_present_hooked))
            log_line("TISHKA STRETCH: Present hook installed for fullscreen recovery");
        else
            log_line("TISHKA STRETCH: Present hook unavailable; fullscreen recovery relies on game Reset");
    }
    if (is_image_address(0x006FF420UL, 8, 1)) {
        g_calculate_aspect_target=(void *)0x006FF420UL;
        if (hook_one(g_calculate_aspect_target,(void *)calculate_aspect_hook,(void **)&g_original_calculate_aspect,&g_calculate_aspect_hooked)) log_line("TISHKA STRETCH: CDraw::CalculateAspectRatio hook installed"); else log_line("TISHKA STRETCH: CDraw hook unavailable; global aspect write fallback active");
    } else log_line("TISHKA STRETCH: CDraw::CalculateAspectRatio address was not executable; global aspect write fallback active");
    if (hook_one(g_create_device_target,(void *)create_device_hook,(void **)&g_original_create_device,&g_create_device_hooked)) log_line("TISHKA STRETCH: CreateDevice hook installed"); else log_line("TISHKA STRETCH: CreateDevice hook unavailable; shared D3D9 vtable path will be used");
    g_hook_status=0;
    while (!g_unload_requested) {
        if ((GetAsyncKeyState(0x7B)&1) &&
            (!g_get_foreground_window || !g_game_window || g_get_foreground_window()==g_game_window))
            g_unload_requested=1; /* F12 emergency unload only while game owns focus */
        Sleep(50);
    }
    shutdown_module();
    FreeLibraryAndExitThread(g_module,0);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason==DLL_PROCESS_ATTACH) {
        HANDLE th;
        g_module=instance;
        DisableThreadLibraryCalls(instance);
        th=CreateThread(NULL,0,worker,NULL,0,NULL);
        if (!th) return FALSE;
        CloseHandle(th);
    }
    return TRUE;
}
