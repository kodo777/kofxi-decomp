"""Create a decomp-permuter work dir for a nonmatching function: build/permuter/<name>/{base.c,target.o,compile.sh,settings.toml}.
Needs tools/dl/permuter/{src,venv} (see docs/TOOLS.md), build/target/<unit>.o from gen_target_objs.py.
Usage: python3 -I scripts/permute_setup.py FUN_0019ffc0 [unit=fun_0019ffc0] [seed.c]
seed.c = an already preprocessed source (a permuter output-N/source.c kept in build/permuter_seeds/) to start from instead of nonmatching/<unit>.c
Run: tools/dl/permuter/venv/bin/python tools/dl/permuter/src/permuter.py build/permuter/FUN_0019ffc0 -j8 --best-only"""
import os, re, shutil, subprocess, sys
name = sys.argv[1]; unit = sys.argv[2] if len(sys.argv) > 2 else name.lower()
root = os.getcwd(); d = f'build/permuter/{name}'; shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
src = f'nonmatching/{unit}.c'
seed = sys.argv[3] if len(sys.argv) > 3 else None
pp = open(seed).read() if seed else subprocess.run(['gcc', '-E', '-P', '-Isrc', '-Iinclude', '-x', 'c', src], capture_output=True, text=True, check=True).stdout
open(f'{d}/base.c', 'w').write(pp)
shutil.copy(f'build/target/{unit}.o', f'{d}/target.o')
cc = 'tools/compilers/mwcps2-3.0.1b198-051011'
open(f'{d}/compile.sh', 'w').write(f'''#!/bin/bash
# permuter calls: compile.sh input.c -o output.o
cd {root}/{cc} && MWCIncludes=/nonexistent {root}/tools/bin/wibo mwccps2.exe -c -lang c -sdatathreshold 0 -O4,p -o "$3" "$1"
''')
os.chmod(f'{d}/compile.sh', 0o755)
open(f'{d}/settings.toml', 'w').write(f'func_name = "{name}"\ncompiler_type = "base"\n')
print('created', d)
