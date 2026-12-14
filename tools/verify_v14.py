from pathlib import Path
src = Path(__file__).resolve().parents[1] / 'src' / 'tishka_stretch_control.c'
s = src.read_text()
checks = {
    'Alt+Tab explicitly calls ShowWindow(SW_MINIMIZE)': 'msg==WM_SYSKEYDOWN && wp==0x09UL && (lp & 0x20000000L)' in s and 'ShowWindow(hwnd,SW_MINIMIZE)' in s,
    'SC_MINIMIZE explicitly calls ShowWindow(SW_MINIMIZE)': '(wp & 0xFFF0UL)==SC_MINIMIZE' in s and 'ShowWindow(hwnd,SW_MINIMIZE)' in s,
    'F9 emergency minimize hotkey exists': 'GetAsyncKeyState(VK_F9)&1' in s and 'ShowWindow(g_game_window,SW_MINIMIZE)' in s,
    'F1 in-game menu remains': 'GetAsyncKeyState(VK_F1)' in s,
    'aspect ratio writes game global': 'kAspectAddress' in s and 'write_aspect(g_ratio)' in s,
    'CalculateAspectRatio hook remains': '0x006FF420UL' in s and 'calculate_aspect_hook' in s,
    'ratio maximum remains 4.00': 'kRatioMax = 4.0f' in s,
    '4:3 / 16:9 / 21:9 / 32:9 presets remain': all(x in s for x in ('1.3333333f','1.7777778f','2.3333333f','3.5555556f')),
}
for label, ok in checks.items():
    print(('PASS' if ok else 'FAIL') + ': ' + label)
if not all(checks.values()):
    raise SystemExit(1)
print(f'All {len(checks)} v1.4 source checks passed.')
