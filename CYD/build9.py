from pathlib import Path
import subprocess as sp,concurrent.futures as cf,os,sys
# Official Arduino ESP32 2.0.17 and xtensa-esp32-elf 8.4.0 2021r2-patch5
root=Path(os.getenv('ESP_CORE','/tmp/esp32-2.0.17'))
sdk=root/'tools/sdk/esp32'
prefix=os.getenv('XTENSA_PREFIX','/tmp/xtensa-esp32-elf/bin/xtensa-esp32-elf-')
p=dict(x.split('=',1) for x in (root/'platform.txt').read_text().splitlines() if x.startswith('compiler.') and '=' in x)
def flags(n):
 return [i if i.startswith('-D') else i.strip('"') for i in p['compiler.'+n+'.esp32'].replace('{compiler.sdk.path}',str(sdk)).replace('{build.memory_type}','dio_qspi').split()]
common=flags('cpreprocessor.flags')+['-I'+str(root/q) for q in ['cores/esp32','libraries/SPI/src','variants/esp32','tools/sdk/esp32/dio_qspi/include']]+ '-Os -DF_CPU=240000000L -DARDUINO=10819 -DARDUINO_ESP32_DEV -DARDUINO_ARCH_ESP32 -DESP32 -DCORE_DEBUG_LEVEL=0 -DARDUINO_RUNNING_CORE=1 -DARDUINO_EVENT_RUNNING_CORE=1 -DARDUINO_USB_CDC_ON_BOOT=0'.split()
libs=[root/'libraries'/name/'src' for name in ['SPI','Preferences','SD','FS','WiFi']]
common+=['-I'+str(d) for d in libs]
Path('build').mkdir(exist_ok=True)
def compilefile(f):
 out='build/'+('diag' if f.parent==Path('src') else '')+f.name+'.o'
 if not Path(out).exists() or f.parent==Path('src'):
  sp.check_call([prefix+('gcc' if f.suffix=='.c' else 'g++')]+common+flags(f.suffix[1:]+'.flags')+[str(f),'-o',out])
 return out
with cf.ThreadPoolExecutor(5) as pool:
 obj=list(pool.map(compilefile,[Path('src/main.cpp'),]+[f for d in libs for f in d.glob('*') if f.suffix in ('.cpp','.c')]+sorted(f for f in (root/'cores/esp32').glob('*') if f.suffix in ('.cpp','.c'))))
sp.check_call([prefix+'ar','cr','build/core.a']+obj[2:])
sp.check_call([prefix+'g++']+['-L'+str(sdk/q) for q in ['lib','ld','dio_qspi']]+flags('c.elf.flags')+['-Wl,--start-group']+obj[:2]+['build/core.a']+flags('c.elf.libs')+['-Wl,--end-group','-Wl,-EL','-o','build/rc9.elf'])
sp.check_call([sys.executable,'-m','esptool','--chip','esp32','elf2image','--flash_mode','dio','--flash_freq','40m','--flash_size','4MB','--elf-sha256-offset','0xb0','-o','RC9_7_CYD40_APP.bin','build/rc9.elf'])

