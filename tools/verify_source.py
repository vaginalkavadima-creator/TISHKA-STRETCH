#!/usr/bin/env python3
from pathlib import Path
import re

src = (Path(__file__).resolve().parents[1] / 'src' / 'tishka_stretch_control.c').read_text(encoding='utf-8')
checks = {
    'adapter mode is queried': r'GetAdapterDisplayMode',
    'exclusive windowed flag is disabled': r'pp->Windowed\s*=\s*FALSE',
    'backbuffer width follows the adapter': r'BackBufferWidth\s*=\s*mode\.Width',
    'backbuffer height follows the adapter': r'BackBufferHeight\s*=\s*mode\.Height',
    'already-created device can be promoted': r'try_exclusive_reset',
    'Present hook is installed for recovery': r'Present hook installed for fullscreen recovery',
    'active Reset preserves exclusive mode': r'keeping game Reset in exclusive fullscreen mode',
    'Alt+Tab reaches the original window procedure': r'CallWindowProcA\(g_old_wndproc,hwnd,msg,wp,lp\)',
    'activation loss releases menu input': r'WM_ACTIVATEAPP.*?menu_deactivate\(\)',
    'focus return schedules exclusive reacquisition': r'WM_SETFOCUS.*?g_exclusive_reset_pending=1',
}
for label, pattern in checks.items():
    if not re.search(pattern, src, re.S):
        raise SystemExit('FAIL: ' + label)
    print('PASS:', label)

for forbidden in ('ShowWindow', 'SW_MINIMIZE', 'VK_F9', 'F9 minimize hotkey requested'):
    if forbidden in src:
        raise SystemExit('FAIL: legacy minimize workaround remains: ' + forbidden)
    print('PASS: removed legacy minimize workaround:', forbidden)

wnd = src[src.index('LRESULT WINAPI tishka_game_wndproc'):src.index('static BOOL WINAPI set_cursor_pos_hook')]
if 'WM_SYSKEYDOWN' in wnd and 'ShowWindow' in wnd:
    raise SystemExit('FAIL: Alt+Tab is intercepted and minimized')
print('PASS: WndProc does not override Alt+Tab/minimize')
print('All source checks passed.')
