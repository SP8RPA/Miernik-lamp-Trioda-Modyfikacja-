from pathlib import Path
import subprocess as sp,sys,hashlib,os
root=Path(os.getenv('ESP_CORE','/tmp/esp32-2.0.17'))/'tools'
tool=[sys.executable,'-m','esptool','--chip','esp32']
opts=['--flash_mode','dio','--flash_freq','40m','--flash_size','4MB']
app=Path('RC9_7_CYD28_APP.bin')
full=Path('RC9_7_CYD28_FULL_0x0000.bin')
boot=Path('build/bootloader.bin')
part=Path('build/partitions.bin')
ota=root/'partitions/boot_app0.bin'
sp.check_call(tool+['elf2image']+opts+['-o',boot,root/'sdk/esp32/bin/bootloader_dio_40m.elf'])
sp.check_call([sys.executable,root/'gen_esp32part.py',root/'partitions/default.csv',part])
sp.check_call(tool+['merge_bin','-o',full]+opts+['0x1000',boot,'0x8000',part,'0xe000',ota,'0x10000',app])
b=full.read_bytes()
assert b[:4096]==b'\xff'*4096 and b[0x9000:0xe000]==b'\xff'*0x5000
assert b[0x10000:]==app.read_bytes() and len(b)<=0x150000
for offset,f in [(0x1000,boot),(0x8000,part),(0xe000,ota)]:
 data=f.read_bytes()
 assert b[offset:offset+len(data)]==data
for f in [app,boot]:
 out=sp.check_output(tool+['image_info',f]).decode()
 assert '(invalid)' not in out and '(valid)' in out
print('PASS bootloader, partitions, OTA data and application')
for f in [app,full]:print(hashlib.sha256(f.read_bytes()).hexdigest(),f)

