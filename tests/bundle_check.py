import json, pathlib, subprocess, sys, tempfile, hashlib
script=sys.argv[1]
with tempfile.TemporaryDirectory() as tmp:
 root=pathlib.Path(tmp); (root/'a.exe').write_bytes(b'test')
 def check(): return subprocess.run([sys.executable,script,str(root)],capture_output=True).returncode
 assert check()!=0
 (root/'licenses').mkdir();(root/'licenses'/'MIT.txt').write_text('test license',encoding='utf-8')
 record=dict(version='1',origin='example',configuration='test',license='MIT',license_file='licenses/MIT.txt',source_information='example',sha256=hashlib.sha256(b'test').hexdigest())
 (root/'licenses'/'manifest.json').write_text(json.dumps({'a.exe':record}),encoding='utf-8')
 assert check()==0
 (root/'other.dll').write_bytes(b'test')
 assert check()!=0
