import json,pathlib,hashlib,re
P=pathlib.Path(__file__).parent
raw=(P/'recipe.json').read_bytes()
assert hashlib.sha256(raw).hexdigest()=='2603f6037c707804264666136854d3bc78f9b11db0689e522952e862ac38f53c'
r=json.loads(raw)
assert r['format']==2 and r['production_release'] is False
assert r['backup_recipe_sha256']=='ccd5962af35ba7171c6e9a13cf99741be32d6fd170ad76bd1b0f73c9bd854993'
files=r['files'];assert len(files)==44
def arr(b):return '{'+','.join(str(v) for v in b)+'}'
blob=bytearray();commands=[];entries=[]
for name,v in files.items():
 assert re.fullmatch(r'[A-Za-z0-9_./]+',name) and len(name)<64 and '..' not in name
 assert re.fullmatch('[a-f0-9]{64}',v['source_sha256']) and re.fullmatch('[a-f0-9]{64}',v['target_sha256'])
 assert 0<v['source_size']<2**32 and 0<v['target_size']<2**32
 start=len(commands);total=0
 for c in v['commands']:
  if c[0]=='literal':
   assert len(c)==2
   data=bytes.fromhex(c[1]);p=len(blob);n=len(data);blob+=data;k=1
  else:
   assert len(c)==3
   _,p,n=c;assert isinstance(p,int) and isinstance(n,int) and p>=0
   if c[0]=='copy':k=0;assert p+n<=v['source_size']
   else:k=2;assert c[0]=='zero' and p==0
  assert 0<n<2**32
  commands.append((k,p,n));total+=n
 assert total==v['target_size']
 entries.append((name,v,start,len(commands)-start))
with (P/'recipe.inc').open('w') as f:
 f.write('static const unsigned char payload[] = '+arr(blob)+';\n')
 f.write('static const Command commands[] = {\n'+',\n'.join('{'+','.join(map(str,c))+'}' for c in commands)+'\n};\n')
 f.write('static const Recipe recipes[] = {\n')
 for name,v,start,count in entries:
  f.write('{L"'+name.replace('/','\\\\')+'",'+str(v['source_size'])+','+str(v['target_size'])+','+arr(bytes.fromhex(v['source_sha256']))+','+arr(bytes.fromhex(v['target_sha256']))+','+str(start)+','+str(count)+'},\n')
 f.write('};\n')
 f.write('#define NFILES 44\n#define NCOMMANDS '+str(len(commands))+'\n#define PAYLOAD_SIZE '+str(len(blob))+'\n#define MAX_FILE '+str(max(max(v['source_size'],v['target_size']) for v in files.values()))+'\n')
 # Keep backup compatibility with version 0.264.0: identical source and target identities.
 f.write('#define RECIPE_HASH L"'+r['backup_recipe_sha256']+'"\n')
print(f"{len(commands)} commands, {len(blob)} literal bytes")
