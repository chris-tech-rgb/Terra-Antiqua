"""Audit the full English reading stream from --verify-catalogue. No writes to the atlas."""
import argparse
import collections
import csv
import json
import re
import unicodedata
from pathlib import Path


def table(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE)


def fold(s):
    return unicodedata.normalize('NFC', s).casefold().replace('\u2019', "'")


word = re.compile(r"[^\W_]+(?:['\u2019\-][^\W_]+)*")
joiners = set('of the and de del della des du di al la le las da do dos van der'.split())
suffix = set(('sea seas river rivers creek channel archipelago archipelagoes bank basin basins bay '
              'canyon cape coast delta desert estuary fjord gulf harbour harbor highlands island islands '
              'isle isles isthmus lake lakes lagoon mountains mountain glacier ridge range ocean plateau '
              'peninsula plain plains river shelf sound strait straits trench valley massif peninsula '
              'waterway marsh dunes pass gulf lowland upland plateau highland foothills foothill ranges '
              'tributary mouth coastline cape peninsula outlet belt shores trough seamount canal '
              'volcano inlet spring escarpment depression divide oasis stream rapids falls').split())
skip = set(('A An And At As By Before Because During Even Each Its It His Here In If Later Low Much Most '
            'Near No On Off One Other Some Several Since The These Their There Then They That This Those '
            'To Today Where When With While Without Within Across Between Both From For On Only Under '
            'South North East West Western Eastern Southern Northern Lower Upper Inland Around '
            'Reference Unnamed Natural Modern Source Ancient Physical World Map Geographic '
            'March September CE BCE BP AD BC N S W E').split())
generic = suffix | set('ice water west east north south channel range frost inland rock sand snow heights '
                       'open cold elevation depths forest evidence sites study sea ocean land river core'.split())


def role(r):
    if r['text'].startswith(('↗', 'http')):
        return 'source'
    if r['paragraph'] == '1':
        return 'title'
    if r['prose'] == '1':
        return 'body' if r['size'] != '13' or ' · ' not in r['text'] else 'relationship'
    return 'other'


def proper(token):
    return token and token[0].isupper() and not token.isdigit()


def phrases(tokens, line):
    # Independent pass over residual mixed-script text. Preserve one-word
    # candidates too, including names for which no geographic noun is present.
    n = len(tokens)
    i = 0
    while i < n:
        w = tokens[i][0]
        if not proper(w) or w in skip and w not in ('West', 'East', 'North', 'South', 'Northern',
                                                  'Southern', 'Western', 'Eastern', 'Upper', 'Lower'):
            i += 1
            continue
        j = i + 1
        while j < n and j - i < 10:
            t = tokens[j][0]
            if not line[tokens[j - 1][2]:tokens[j][1]].isspace():
                break
            if proper(t) and t not in skip or t in joiners or fold(t) in suffix:
                j += 1
            else:
                break
        while j > i + 1 and tokens[j - 1][0] in joiners:
            j -= 1
        if j > i + 1 or w not in skip and len(w) > 1:
            yield tokens[i][1], tokens[j - 1][2]
        i = j


def inspect(directory, output):
    output.mkdir(exist_ok=True, parents=True)
    names = {r['id']: r for r in table(directory/'names-en.tsv')}
    tree = {}
    for key, row in names.items():
        for field in ['title', 'english', 'local', 'aliases', 'index_names', 'attested_forms']:
            for value in row[field].split('|'):
                ts = word.findall(value)
                if not ts or value.startswith('Unnamed '):
                    continue
                branch = tree
                for token in ts:
                    branch = branch.setdefault(fold(token), {})
                branch.setdefault(None, set()).add(key)
    # English is the editorial edition. Validate every localized hit span
    # independently, without assuming identical paragraph or word counts.
    local_names = {r['id'] for r in table(directory/'names-zh.tsv')}
    assert local_names == set(names), 'Localized record identity mismatch'
    spans = collections.defaultdict(list)
    local_spans = collections.defaultdict(list)
    targets = collections.defaultdict(collections.Counter)
    for lang in ('en', 'zh'):
        for link in table(directory/f'links-{lang}.tsv'):
            key, num = link['id'], link['paragraph']
            assert key != link['target'] and key in names and link['target'] in names
            targets[lang][key, link['target']] += 1
            (spans if lang == 'en' else local_spans)[key, num].append(link)
    stats, seen = collections.Counter(), set()
    localized = set()
    for row in table(directory/'paragraphs-zh.tsv'):
        key = row['id']
        localized.add(key)
        stats['localized-rows'] += 1
        end = 0
        for link in local_spans.pop((key, row['paragraph']), []):
            start = int(link['start_utf16']) * 2
            assert start >= end and link['label']
            end = start + int(link['length_utf16']) * 2
            assert row['text'].encode('utf-16-le')[start:end].decode('utf-16-le') == link['label']
            stats['localized-links'] += 1
    assert not local_spans and localized == set(names)
    groups = {}
    with (output/'contexts.tsv').open('w', encoding='utf-8', newline='') as out:
        out.write('id\tparagraph\trole\tstart\tend\ttext\tstatus\ttargets\tcontext\n')
        for r in table(directory/'paragraphs-en.tsv'):
            key, num, text = r['id'], r['paragraph'], r['text']
            assert key in names
            seen.add(key)
            part = role(r)
            stats['paragraphs'] += 1
            stats['rows.'+part] += 1
            if r['prose'] == '1':
                stats['prose'] += 1

            def record(a, b, status, match=()):
                label = text[a:b]
                ids = '|'.join(sorted(match))
                stats[f'{part}.{status}'] += 1
                out.write(f'{key}\t{num}\t{part}\t{a}\t{b}\t{label}\t{status}\t{ids}\t{text}\n')
                g = groups.setdefault((part, status, label, ids), [0, set(), key, text])
                g[0] += 1
                g[1].add(key)

            covered = []
            for s in spans.pop((key, num), []):
                start = int(s['start_utf16'])*2
                raw = text.encode('utf-16-le')
                a = len(raw[:start].decode('utf-16-le'))
                b = a + len(s['label'])
                assert text[a:b] == s['label'] and len(s['label'].encode('utf-16-le')) == 2*int(s['length_utf16'])
                assert not covered or covered[-1][1] <= a
                covered.append((a, b))
                record(a, b, 'linked', [s['target']])
            tokens = [(m[0], *m.span()) for m in word.finditer(text)]
            idx = 0
            while idx < len(tokens):
                w, a, _ = tokens[idx]
                branch, best = tree, None
                for j in range(idx, len(tokens)):
                    t, pos, b = tokens[j]
                    if j > idx and re.search(r'[^\s.\-\'\u2019]', text[tokens[j-1][2]:pos]):
                        break
                    branch = branch.get(fold(t))
                    if branch is None:
                        break
                    if None in branch:
                        best = j, b, branch[None]
                if best is None:
                    idx += 1
                    continue
                j, b, ids = best
                idx = j + 1
                if any(a < right and b > left for left, right in covered):
                    continue
                if key in ids:
                    status = 'own'
                elif not proper(w) and (not any(c.isupper() for c in text[a:b])):
                    continue
                elif fold(text[a:b]) in generic or len(text[a:b]) == 1:
                    status = 'generic'
                elif len(ids) != 1:
                    status = 'ambiguous'
                else:
                    status = 'unlinked-match'
                record(a, b, status, ids)
                if status != 'generic':
                    covered.append((a, b))
            # Coordinated and elided names can share a head noun. Keep the
            # combined expression even when both halves have separate links.
            for k in range(1, len(tokens)-1):
                if tokens[k][0] not in ('and', 'or') or not proper(tokens[k-1][0]) or not proper(tokens[k+1][0]):
                    continue
                a = tokens[k-1][1]
                z = k + 1
                while z + 1 < len(tokens) and z < k + 5:
                    name, pos, _ = tokens[z+1]
                    if not text[tokens[z][2]:pos].isspace() or (not proper(name) and fold(name) not in suffix):
                        break
                    z += 1
                b = tokens[z][2]
                record(a, b, 'coordinated')
            for a, b in phrases(tokens, text):
                if any(a >= left and b <= right for left, right in covered):
                    continue
                words = word.findall(text[a:b])
                kind = ('compound' if any(a < right and b > left for left, right in covered)
                        else 'geographic-noun' if any(fold(w) in suffix for w in words)
                        else 'proper-phrase' if len(words) > 1 else 'single')
                record(a, b, kind)
    assert not spans and len(seen) == len(names)
    stats['entries'] = len(seen)
    stats['pairs.english'] = len(targets['en'])
    stats['pairs.local'] = len(targets['zh'])
    with (output/'counterparts.tsv').open('w', encoding='utf-8') as out:
        out.write('id\ttarget\ten\tlocal\n')
        for p in sorted(targets['en'] | targets['zh']):
            a, b = targets['en'][p], targets['zh'][p]
            if a != b:
                out.write(f'{p[0]}\t{p[1]}\t{a}\t{b}\n')
                stats['different-multiplicity' if a*b else 'one-language'] += 1
    with (output/'phrases.tsv').open('w', encoding='utf-8') as out:
        out.write('role\tstatus\ttext\ttargets\tmentions\tpages\tfirst\tcontext\n')
        for (kind, status, phrase, ids), (count, pages, key, text) in sorted(groups.items()):
            out.write(f'{kind}\t{status}\t{phrase}\t{ids}\t{count}\t{len(pages)}\t{key}\t{text}\n')
    (output/'counts.json').write_text(json.dumps(stats, indent=2, sort_keys=True)+'\n', encoding='utf-8')
    print(f'{len(seen)} entries, {stats["paragraphs"]} paragraphs, {stats["prose"]} prose rows')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('catalogue', type=Path)
    cli.add_argument('output', type=Path)
    args = cli.parse_args()
    inspect(args.catalogue, args.output)
