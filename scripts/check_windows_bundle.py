#!/usr/bin/env python3
"""Fail closed until every distributed binary has a reviewed attribution record."""
import hashlib
import json
import pathlib
import sys

root = pathlib.Path(sys.argv[1])
manifest = root / 'licenses' / 'manifest.json'
try:
    records = json.loads(manifest.read_text(encoding='utf-8'))
    binaries = {p.relative_to(root).as_posix() for p in root.rglob('*') if p.suffix.lower() in ('.exe', '.dll')}
    if not binaries or set(records) != binaries:
        raise ValueError('manifest must list every exe and dll exactly once')
    for name, record in records.items():
        if not all(record.get(k) for k in ('version', 'origin', 'configuration', 'license', 'license_file', 'source_information', 'sha256')):
            raise ValueError(f'incomplete record: {name}')
        license_path = (root / record['license_file']).resolve()
        if not license_path.is_relative_to((root / 'licenses').resolve()) or not license_path.is_file() or license_path.stat().st_size == 0:
            raise ValueError(f'missing license text: {name}')
        if hashlib.sha256((root / name).read_bytes()).hexdigest() != record['sha256']:
            raise ValueError(f'hash mismatch: {name}')
except (OSError, ValueError, KeyError, TypeError, json.JSONDecodeError) as exc:
    print(f'Windows distribution blocked: {exc}', file=sys.stderr)
    sys.exit(1)
print(f'Attribution records present for {len(binaries)} binaries; legal review is still required.')
