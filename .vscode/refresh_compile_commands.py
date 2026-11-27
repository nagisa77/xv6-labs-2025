#!/usr/bin/env python3
"""Read the current Makefile's dry run; generate clangd commands, never build."""
import json
from pathlib import Path
import shlex
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
p = subprocess.run(
    ['make', '-Bn', 'kernel/kernel', 'fs.img', 'CC=clang',
     'TOOLPREFIX=riscv64-elf-'], cwd=root, text=True, capture_output=True)
if p.returncode:
    sys.exit(p.stderr or p.stdout)
entries = {}
for line in p.stdout.splitlines():
    try:
        args = shlex.split(line)
    except ValueError:
        continue
    if not args or Path(args[0]).name not in {'clang', 'gcc', 'cc'}:
        continue
    sources = [a for a in args[1:] if a.endswith('.c') and (root / a).is_file()]
    if len(sources) != 1:
        continue
    source = sources[0]
    if source.startswith(('kernel/', 'user/')) and '-c' not in args:
        continue
    entries[source] = dict(directory=str(root), file=str(root / source), arguments=args)
for folder, sample in [('user', 'user/sh.c'), ('kernel', 'kernel/exec.c')]:
    if sample not in entries:
        sys.exit(f'Missing compile command for {sample}; database not changed.')
    for path in sorted((root / folder).glob('*.c')):
        source = path.relative_to(root).as_posix()
        if source in entries:
            continue
        args, skip = [], False
        for arg in entries[sample]['arguments']:
            if skip:
                skip = False
            elif arg == '-o':
                skip = True
            else:
                args.append(source if arg == sample else arg)
        entries[source] = dict(directory=str(root), file=str(path), arguments=args)
tmp = root / 'compile_commands.json.tmp'
tmp.write_text(json.dumps(list(entries.values()), ensure_ascii=False, indent=2) + '\n')
tmp.replace(root / 'compile_commands.json')
print(f'Updated clangd commands for {len(entries)} C files.')
