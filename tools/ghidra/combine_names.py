#!/usr/bin/env python3
"""Merges name tables from match_functions.py made from different source builds for one target.

Usage: combine_names.py out.tsv label1=table1.tsv label2=table2.tsv ...

Each target function takes the name its sources agree on; with only one source, that one's; when
they disagree, the higher-scored one, marked as disputed (ApplyNames calls it low confidence).
A mangled name is kept from any source naming it the same. out.tsv has match_functions.py's
columns plus "source" (which builds and their entries), as ApplyNames.java reads it.
"""
import csv
import sys

out_path = sys.argv[1]
tables = []
for arg in sys.argv[2:]:
    label, _, path = arg.partition('=')
    tables.append((label, {r['entry_220']: r for r in csv.DictReader(open(path, encoding='utf-8'), delimiter='\t')}))

entries = sorted({e for _, t in tables for e in t}, key=lambda e: int(e, 16))
counts = {'agreed': 0, 'agreed-weak': 0, 'single': 0, 'disputed': 0}


def confident(r):  # (ApplyNames.java's own rule for a match it takes as sure)
    return r['how'] != 'call position' and not r['how'].startswith('disputed') and \
        (float(r['score']) >= 0.5 or r['how'] in ('name', 'strings'))


with open(out_path, 'w', encoding='utf-8') as out:
    out.write('entry_220\tentry_101\tname\tmangled\thow\tscore\tsource\n')
    for e in entries:
        have = [(label, t[e]) for label, t in tables if e in t]
        names = {r['name'] for _, r in have}
        best_label, best = max(have, key=lambda lr: float(lr[1]['score']))
        if len(have) > 1 and len(names) == 1 and any(confident(r) for _, r in have):
            how, kind = 'agreeing builds', 'agreed'
            score = max(float(r['score']) for _, r in have)
        elif len(have) > 1 and len(names) == 1:
            # (weak matches naming it alike aren't independent confirmation - a newer build's name may be
            # the older one's carried over: the best one's own method and its low-confidence warning stay)
            how, kind = best['how'], 'agreed-weak'
            score = float(best['score'])
        elif len(have) == 1:
            how, kind = best['how'], 'single'
            score = float(best['score'])
        else:
            how, kind = 'disputed: ' + ', '.join(f"{l} {r['name']}" for l, r in have), 'disputed'
            score = float(best['score'])
        counts[kind] += 1
        # (the winner's own; another row's only when every row naming it gives the same one - a different
        # mangled name with the same plain name is another overload)
        others = {r['mangled'] for _, r in have if r['name'] == best['name'] and r['mangled']}
        mangled = best['mangled'] or (others.pop() if len(others) == 1 else '')
        source = ' and '.join(f"{l} @ 0x{r['entry_101'].lstrip('0')}" for l, r in have if r['name'] == best['name'])
        out.write(f"{e}\t{best['entry_101']}\t{best['name']}\t{mangled}\t{how}\t{score:.2f}\t{source}\n")
print(f"{len(entries)} functions: {counts['agreed']} named alike by several builds ({counts['agreed-weak']} more by weak "
      f"matches only), {counts['single']} by one, "
      f"{counts['disputed']} disputed (the higher score taken) -> {out_path}")
