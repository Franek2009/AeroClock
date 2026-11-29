import json, random, subprocess, sys

rng = random.Random(0xA3C10C)
numbers = [0, 1, 7, 8, 9, 10, 15, 16, 59, 255, 256, 2**64-1, 2**64, 2**128-1]
for digits in (1, 2, 3, 8, 16, 32, 63):
    for _ in range(8):
        numbers.append(rng.randrange(10**(digits-1), 10**digits))
def representations(n):
    return [format(n, 'b'), str(n), format(n, 'X'), format(n, 'o'), ' '.join(format(int(c), '04b') for c in str(n))]
requests = []
for n in numbers:
    ref = representations(n)
    for base, value in enumerate(ref):
        requests.append((base, value, ref))
        # Leading zeros, independently generated even for BCD.
        requests.append((base, ('0000 ' if base == 4 else '000') + value, ref))
# Input length boundary and invalid input classes.
requests += [(1, '9'*256, representations(int('9'*256))), (0, '1'*256, representations(int('1'*256, 2))), (2, 'F'*256, representations(int('F'*256, 16))), (3, '7'*256, representations(int('7'*256, 8))), (4, '1001'*64, representations(int('9'*64)))]
invalid = [(0, ''),(0,'2'),(1,'-1'),(1,'1.0'),(2,'0xFF'),(3,'8'),(4,'1010'),(4,'1111'),(4,'000'),(4,'001x'),(1,'1'*257),(5,'1')]
requests.extend((b,s,None) for b,s in invalid)
proc=subprocess.Popen([sys.argv[1]],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
input_data=''.join(json.dumps({'base':b,'value':v})+'\n' for b,v,_ in requests)
stdout,_=proc.communicate(input_data.encode("utf-8"))
assert proc.returncode == 0
assert stdout.endswith(b"\n")
responses=stdout[:-1].split(b"\n")
assert len(responses)==len(requests),(len(responses),len(requests))
checks=0
for (base,value,expected),raw in zip(requests,responses):
    result=json.loads(raw)
    if expected is None:
        assert result['error'],(base,value,result)
    else:
        assert not result['error'],(base,value,result)
        for i,(actual,want) in enumerate(zip(result['values'],expected)):
            assert actual==want,(base,value,i,actual,want)
            checks += 1
        assert len(result['values'])==5
print(f'{len(requests)-len(invalid)} poprawnych wejść, {checks} porównań wyników, {len(invalid)} błędnych wejść')
