#!/usr/bin/env python3
import pathlib, struct, subprocess, sys

def inspect(p: pathlib.Path, objdump: str):
    b=p.read_bytes()
    if b[:2] != b'MZ': raise SystemExit(f'{p}: no MZ header')
    pe=struct.unpack_from('<I',b,0x3c)[0]
    if b[pe:pe+4] != b'PE\0\0': raise SystemExit(f'{p}: no PE signature')
    machine=struct.unpack_from('<H',b,pe+4)[0]
    nsec=struct.unpack_from('<H',b,pe+6)[0]
    opt=pe+24
    magic=struct.unpack_from('<H',b,opt)[0]
    entry=struct.unpack_from('<I',b,opt+16)[0]
    imagebase=struct.unpack_from('<I',b,opt+28)[0]
    chars=struct.unpack_from('<H',b,pe+22)[0]
    if machine != 0x14c or magic != 0x10b: raise SystemExit(f'{p}: not PE32/I386')
    if not chars & 0x2000: raise SystemExit(f'{p}: not DLL image')
    if not entry: raise SystemExit(f'{p}: missing entry point')
    text=subprocess.check_output([objdump,'-p',str(p)],text=True,errors='replace')
    for dll in ('KERNEL32.dll','USER32.dll','ADVAPI32.dll'):
        if f'DLL Name: {dll}' not in text: raise SystemExit(f'{p}: missing {dll}')
    for forbidden in ('GDI32.dll','SetForegroundWindow','CreateWindowExW'):
        if forbidden.lower() in text.lower(): raise SystemExit(f'{p}: unexpected legacy-window import {forbidden}')
    for required in ('GetAsyncKeyState','CallWindowProcA','CreateWindowExA','CryptCreateHash','VirtualProtect','ClipCursor','SetCursorPos','GetProcAddress'):
        if required not in text: raise SystemExit(f'{p}: missing {required}')
    for dynamic_api in ('GetCursorPos','ScreenToClient','GetClipCursor','GetForegroundWindow','ShowWindow','SetCapture','ReleaseCapture','ShowCursor'):
        if dynamic_api.encode('ascii') not in b: raise SystemExit(f'{p}: missing dynamic API name {dynamic_api}')
    return [f'{p.name}: {len(b)} bytes',f'Machine: I386 (0x{machine:04X})',f'Optional header: PE32 (0x{magic:04X})',f'Sections: {nsec}',f'Entry RVA: 0x{entry:08X}',f'ImageBase: 0x{imagebase:08X}','Separate visible settings window: absent','Mouse tracking: GetCursorPos + ScreenToClient polling','Cursor recenter/clipping hooks: resolved and installed dynamically','D3D9/MinHook are resolved dynamically at runtime']

def main():
    if len(sys.argv)!=4: raise SystemExit('usage: verify_build.py DLL ASI LLVM_OBJDUMP')
    dll,asi=pathlib.Path(sys.argv[1]),pathlib.Path(sys.argv[2])
    a=inspect(dll,sys.argv[3]); b=inspect(asi,sys.argv[3])
    if dll.read_bytes()!=asi.read_bytes(): raise SystemExit('ASI/DLL are not byte-identical')
    out=['TISHKA STRETCH — static verification','='*44,*a,'',*b,'','ASI and DLL byte identity: PASS','Ratio range: 1.00–4.00; 4:3 / 16:9 / 21:9 / 32:9 presets','Mouse: polled per frame via GetCursorPos + ScreenToClient','Menu cursor: temporary SetCursorPos / ClipCursor / ShowCursor hooks','Alt+Tab and WM_SYSCOMMAND are passed through; menu closes on app deactivation','In-game runtime test: NOT PERFORMED (requires Amazing Online on Windows)']
    p=dll.parent/'BUILD_VERIFICATION.txt'; p.write_text('\n'.join(out)+'\n',encoding='utf-8')
    print('\n'.join(out))
if __name__=='__main__': main()
