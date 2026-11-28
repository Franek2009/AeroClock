import json, os, re, subprocess, sys
exe=sys.argv[1]
env=os.environ.copy()
for k in ('DISPLAY','WAYLAND_DISPLAY','XDG_RUNTIME_DIR'): env.pop(k,None)
env['QT_QPA_PLATFORM']='invalid'
def run(*args): return subprocess.run([exe,*args],env=env,text=True,capture_output=True,timeout=10)
for mode in ('BIN','DEC','HEX','OCT','BCD'):
 p=run('--json','--mode',mode,'--zone','UTC'); assert p.returncode==0,p.stderr
 obj=json.loads(p.stdout); assert set(('text','tooltip','class')) <= obj.keys(); assert obj['text'].count(':')==2
assert re.fullmatch(r'\d\d:\d\d:\d\d\n',run('--print','--mode','DEC').stdout)
for args in [('--mode','bad'),('--zone','bad/zone'),('--view','bad'),('--theme','bad'),('--mode',),('--bad',),('--print','--view','timer')]: assert run(*args).returncode!=0,args
print('CLI: 5 trybów JSON, tekst i 7 błędnych argumentów')
