"""Package the linked, freestanding Microsoft-x64-ABI ELF into PE32+."""
import struct as s, subprocess, pathlib, sys
B=0x140000000
elf=pathlib.Path(sys.argv[1]).read_bytes()
out=pathlib.Path(sys.argv[2])
def align(x,n):return (x+n-1)//n*n
def pack(fmt,*v):return s.pack('<'+fmt,*v)
h=s.unpack_from('<16sHHIQQQIHHHHHH',elf)
_,_,machine,_,entry,_,shoff,_,_,_,_,shents,shnum,shstr=h
assert machine==62 and shents==64
sh=[s.unpack_from('<IIQQQQIIQQ',elf,shoff+i*shents) for i in range(shnum)]
st=elf[sh[shstr][4]:sh[shstr][4]+sh[shstr][5]]
secs=[]
for name,typ,flags,addr,off,size,*_ in sh:
 n=st[name:].split(b'\0')[0].decode()
 if n in ('.text','.rdata','.data','.bss'):
  chars={'.text':0x60000020,'.rdata':0x40000040,'.data':0xc0000040,'.bss':0xc0000080}[n]
  secs.append([n,addr-B,size,bytearray(elf[off:off+size]) if typ!=8 else bytearray(),chars])
sym=subprocess.check_output(['nm',sys.argv[1]],text=True)
iat=int(next(x.split()[0] for x in sym.splitlines() if x.endswith(' win_iat')),16)-B
groups=[('KERNEL32.dll','GetStdHandle WriteConsoleW ReadConsoleW ExitProcess GetFullPathNameW GetFileAttributesW CreateDirectoryW CreateFileW GetFileInformationByHandle ReadFile WriteFile CloseHandle FlushFileBuffers MoveFileExW DeleteFileW CompareStringOrdinal GetLastError GetDriveTypeW'.split()),('bcrypt.dll','BCryptOpenAlgorithmProvider BCryptHash BCryptCloseAlgorithmProvider'.split()),
('KERNEL32.dll',['GetModuleHandleW']),
('USER32.dll','RegisterClassW CreateWindowExW DefWindowProcW ShowWindow UpdateWindow GetMessageW TranslateMessage DispatchMessageW PostQuitMessage SendMessageW SetWindowTextW MessageBoxW EnableWindow DestroyWindow IsDialogMessageW GetSystemMetrics'.split()),
('SHELL32.dll','SHBrowseForFolderW SHGetPathFromIDListW'.split()),
('OLE32.dll','CoInitializeEx CoTaskMemFree CoUninitialize'.split()),
('GDI32.dll',['GetStockObject']),('USER32.dll',['LoadCursorW'])]
idata_rva=align(max(r+v for _,r,v,_,_ in secs),4096)
idata=bytearray(20*(len(groups)+1))
def add(data,alignment=1):
 idata.extend(b'\0'*(align(len(idata),alignment)-len(idata)))
 r=idata_rva+len(idata);idata.extend(data);return r
idata_iat=bytearray()
for i,(dll,names) in enumerate(groups):
 name_rva=add(dll.encode()+b'\0')
 nr=[add(b'\0\0'+n.encode()+b'\0',2) for n in names]
 thunk=b''.join(pack('Q',x) for x in nr+[0])
 ilt=add(thunk,8)
 desc=pack('IIIII',ilt,0,0,name_rva,iat+len(idata_iat))
 idata[i*20:i*20+20]=desc
 idata_iat+=thunk
assert len(idata_iat)==53*8
for n,r,v,d,c in secs:
 if n=='.data':
  assert 0<=iat-r<=len(d)-len(idata_iat)
  d[iat-r:iat-r+len(idata_iat)]=idata_iat
secs.append(['.idata',idata_rva,len(idata),idata,0xc0000040])
# no absolute virtual-address relocations: verified at compile time in build.sh.
# Empty relocation block permits ASLR without address fixups.
reloc_rva=align(idata_rva+len(idata),4096)
reloc=pack('IIHH',0x1000,12,0,0)
secs.append(['.reloc',reloc_rva,len(reloc),bytearray(reloc),0x42000040])
headers=align(0x80+4+20+240+40*len(secs),512)
raw=bytearray(headers);raw[0:2]=b'MZ';s.pack_into('<I',raw,0x3c,0x80)
raw[0x80:0x84]=b'PE\0\0'
s.pack_into('<HHIIIHH',raw,0x84,0x8664,len(secs),0,0,0,240,0x0022)
o=0x98
sizecode=sum(align(len(d),512) for n,r,v,d,c in secs if c&32)
sizeinit=sum(align(len(d),512) for n,r,v,d,c in secs if c&64)
sizeuninit=sum(align(v,512) for n,r,v,d,c in secs if c&128)
s.pack_into('<HBBIIIIIQIIHHHHHHIIIIHHQQQQII',raw,o,0x20b,1,0,sizecode,sizeinit,sizeuninit,entry-B,0x1000,B,4096,512,6,0,0,0,6,0,0,align(reloc_rva+len(reloc),4096),headers,0,2,0x0160,0x100000,0x10000,0x100000,0x1000,0,16)
for i,r,z in [(1,idata_rva,20*(len(groups)+1)),(5,reloc_rva,len(reloc)),(12,iat,len(idata_iat))]:s.pack_into('<II',raw,o+112+8*i,r,z)
for i,(n,r,v,d,c) in enumerate(secs):
 size=align(len(d),512);p=len(raw) if size else 0
 s.pack_into('<8sIIIIIIHHI',raw,o+240+40*i,n.encode(),v,r,size,p,0,0,0,0,c)
 raw.extend(d);raw.extend(b'\0'*(size-len(d)))
out.write_bytes(raw)
