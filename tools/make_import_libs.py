#!/usr/bin/env python3
import pathlib, struct, subprocess, sys, tempfile
IMPORTS={
'kernel32':('KERNEL32.dll',[
('CreateThread','CreateThread@24'),('CloseHandle','CloseHandle@4'),('DisableThreadLibraryCalls','DisableThreadLibraryCalls@4'),('Sleep','Sleep@4'),('FreeLibraryAndExitThread','FreeLibraryAndExitThread@8'),('GetModuleHandleA','GetModuleHandleA@4'),('LoadLibraryA','LoadLibraryA@4'),('GetProcAddress','GetProcAddress@8'),('GetModuleFileNameA','GetModuleFileNameA@12'),('CreateFileA','CreateFileA@28'),('ReadFile','ReadFile@20'),('WriteFile','WriteFile@20'),('VirtualProtect','VirtualProtect@16'),('VirtualQuery','VirtualQuery@12'),('InterlockedIncrement','InterlockedIncrement@4'),('InterlockedDecrement','InterlockedDecrement@4')]),
'user32':('USER32.dll',[
('CreateWindowExA','CreateWindowExA@48'),('DestroyWindow','DestroyWindow@4'),('SetWindowLongA','SetWindowLongA@12'),('GetWindowLongA','GetWindowLongA@8'),('CallWindowProcA','CallWindowProcA@20'),('GetAsyncKeyState','GetAsyncKeyState@4'),('GetClientRect','GetClientRect@8'),('ShowCursor','ShowCursor@4'),('LoadCursorA','LoadCursorA@8'),('SetCursor','SetCursor@4'),('GetCursorPos','GetCursorPos@4'),('ScreenToClient','ScreenToClient@8'),('GetClipCursor','GetClipCursor@4'),('ClipCursor','ClipCursor@4'),('SetCursorPos','SetCursorPos@8'),('GetForegroundWindow','GetForegroundWindow@0'),('ShowWindow','ShowWindow@8'),('SetCapture','SetCapture@4'),('ReleaseCapture','ReleaseCapture@0')]),
'advapi32':('ADVAPI32.dll',[
('CryptAcquireContextA','CryptAcquireContextA@20'),('CryptCreateHash','CryptCreateHash@20'),('CryptHashData','CryptHashData@16'),('CryptGetHashParam','CryptGetHashParam@20'),('CryptDestroyHash','CryptDestroyHash@4'),('CryptReleaseContext','CryptReleaseContext@8')])}
def obj(decorated,dll):
    data=('_'+decorated+'\0'+dll+'\0').encode('ascii')
    hdr=struct.pack('<HHHHIIHH',0,0xFFFF,0,0x014C,0,len(data),0,(3<<2)|0)
    return hdr+data

def main():
    out=pathlib.Path(sys.argv[1]); ar=sys.argv[2]; out.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory() as td:
        td=pathlib.Path(td)
        for lib,(dll,funcs) in IMPORTS.items():
            objs=[]
            for i,(name,dec) in enumerate(funcs):
                p=td/f'{lib}_{i:02}.obj'; p.write_bytes(obj(dec,dll)); objs.append(str(p))
            target=out/f'{lib}.lib'
            if target.exists(): target.unlink()
            subprocess.run([ar,'rcs',str(target),*objs],check=True)
if __name__=='__main__': main()
