from pathlib import Path
import struct, subprocess, sys
root = Path(__file__).resolve().parents[1]
src = (root/'src/tishka_stretch_control.c').read_text(encoding='utf-8', errors='replace')
checks = {
    'real GTA aspect global 0xC3EFA4': 'kAspectAddress = 0x00C3EFA4UL' in src,
    'real CDraw::CalculateAspectRatio address 0x6FF420': '0x006FF420UL' in src,
    'aspect ratio max 4.00': 'kRatioMax = 4.0f' in src,
    '4:3 preset': '1.3333333f' in src,
    '16:9 preset': '1.7777778f' in src,
    '21:9 preset': '2.3333333f' in src,
    '32:9 preset': '3.5555556f' in src,
    'F1 in-game menu key': 'GetAsyncKeyState(VK_F1)' in src,
    'slider drag uses capture': 'g_set_capture(g_game_window)' in src,
    'capture released after drag': 'g_release_capture()' in src,
    'menu drawn on actual game D3D device': 'capture_game_device(device)' in src and 'draw_menu(device)' in src,
    'state block applied after menu drawing': '(*(void ***)stateblock)[5]' in src,
    'Alt+Tab WM_SYSKEYDOWN forwarded': 'WM_SYSKEYDOWN' in src and 'CallWindowProcA(g_old_wndproc,hwnd,msg,wp,lp)' in src,
    'app deactivation releases menu': 'WM_ACTIVATEAPP' in src and 'menu_deactivate()' in src,
    'minimize SC_MINIMIZE passed through': 'SC_MINIMIZE' in src and 'CallWindowProcA(g_old_wndproc,hwnd,msg,wp,lp)' in src,
    'explicit minimize button': 'g_show_window(g_game_window,SW_MINIMIZE)' in src,
    'F12 unload request': 'GetAsyncKeyState(0x7B)' in src,
}
# Inspect hook bodies: no blocking branches remain for deactivated/background state.
import re
for name in ['set_cursor_pos_hook', 'clip_cursor_hook', 'show_cursor_hook']:
    match = re.search(r'static [^{\n]+\b' + name + r'\([^)]*\)\s*\{', src)
    assert match, f'missing function {name}'
    start = match.start()
    i = match.end()
    depth = 1
    while i < len(src) and depth:
        if src[i] == '{': depth += 1
        elif src[i] == '}': depth -= 1
        i += 1
    body = src[start:i]
    checks[f'{name} only suppresses game cursor calls while menu active'] = 'g_menu_visible && g_app_active && game_is_foreground()' in body and '|| g_menu_deactivated' not in body
    checks[f'{name} passes calls through when menu inactive'] = ('g_original_' in body or 'ShowCursor(show)' in body or 'ClipCursor(rect)' in body or 'SetCursorPos(x,y)' in body) and 'g_menu_deactivated' not in body
for k,v in checks.items():
    print(('PASS' if v else 'FAIL')+': '+k)
if not all(checks.values()):
    raise SystemExit(1)
# Binary checks
for name in ['TISHKA_STRETCH.dll','TISHKA_STRETCH.asi']:
    p=root/'build'/name
    b=p.read_bytes()
    assert b[:2] == b'MZ'
    pe=struct.unpack_from('<I',b,0x3c)[0]
    assert b[pe:pe+4] == b'PE\0\0'
    machine=struct.unpack_from('<H',b,pe+4)[0]
    magic=struct.unpack_from('<H',b,pe+24)[0]
    assert machine==0x14c and magic==0x10b
    print(f'PASS: {name} PE32/I386 ({len(b)} bytes)')
assert (root/'build/TISHKA_STRETCH.dll').read_bytes() == (root/'build/TISHKA_STRETCH.asi').read_bytes()
print('PASS: ASI/DLL byte-identical')
