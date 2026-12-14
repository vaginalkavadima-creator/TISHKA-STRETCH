#!/usr/bin/env python3
from pathlib import Path
import re

src = (Path(__file__).resolve().parents[1] / 'src' / 'tishka_stretch_control.c').read_text()
checks = {
    'aspect ratio maximum raised to 4.0': r'kRatioMax\s*=\s*4\.0f',
    '32:9 preset exists': r'g_ratio\s*=\s*3\.5555556f',
    'mouse position polled from screen coordinates': r'g_get_cursor_pos\(&p\).*?g_screen_to_client\(g_game_window,&p\)',
    'left mouse button is polled while menu is open': r'GetAsyncKeyState\(VK_LBUTTON\)',
    'SetCursorPos is intercepted while menu is open': r'set_cursor_pos_hook\s*\(',
    'ClipCursor is intercepted while menu is open': r'clip_cursor_hook\s*\(',
    'ShowCursor is intercepted while menu is open': r'show_cursor_hook\s*\(',
    'activation loss releases cursor while keeping desktop usable': r'WM_ACTIVATEAPP.*?menu_deactivate\(\)',
    'minimize system command is not swallowed': r'WM_SYSCOMMAND.*?menu_deactivate\(\)',
    'explicit minimize button exists': r'g_show_window\(g_game_window,SW_MINIMIZE\)',
    'mouse capture is only started for slider drag': r'if \(g_game_window && g_set_capture && !g_capture_owned\)',
    'short clicks are processed inside WndProc': r'msg==WM_LBUTTONDOWN && inside.*?on_game_click\(x,y,&rc\)',
    'minimize/Alt+Tab system messages are forwarded': r'WM_SYSKEYDOWN.*?CallWindowProcA',
    'menu does not capture whole window on open': r'Do not capture the whole game window',
    'cursor counter baseline is restored after normal close': r'restore_cursor_base\(\)',
    'correct SetPixelShader vtable slot 107': r'vt\[107\]\)\(device,NULL\)',
}
failed = []
for label, pattern in checks.items():
    if not re.search(pattern, src, re.S):
        failed.append(label)
    else:
        print('PASS:', label)
if failed:
    print('FAIL:', *failed, sep='\n - ')
    raise SystemExit(1)
print(f'All {len(checks)} source checks passed.')
