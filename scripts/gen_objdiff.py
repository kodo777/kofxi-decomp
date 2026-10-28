"""objdiff.json for the decompiled C units: target = original code of the unit (build/target/<unit>.o from scripts/gen_target_objs.py),
base = our C object (build/src/<unit>.c.o). Not validated against objdiff itself (not installed; ask before downloading)."""
import csv, json
units = [r[0] for r in csv.reader(open('config/cfiles.tsv'), delimiter='\t') if r and not r[0].startswith('#') and r[0] != 'name']
cfg = {
    "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
    "custom_make": "make",
    "custom_args": ["-s"],
    "target_dir": "build/target",
    "base_dir": "build/src",
    "build_target": False,
    "build_base": True,
    "watch_patterns": ["src/**/*.c", "src/**/*.h", "config/*.tsv"],
    "ignore_patterns": ["build/**/*"],
    "progress_categories": [{"id": "game", "name": "Game code"}],
    "units": [{"name": "game/%s" % u, "target_path": "build/target/%s.o" % u, "base_path": "build/src/%s.c.o" % u,
               "metadata": {"source_path": "src/%s.c" % u, "progress_categories": ["game"]}} for u in units],
}
json.dump(cfg, open('objdiff.json', 'w'), indent=2); open('objdiff.json', 'a').write('\n')
print(len(units), 'units')
