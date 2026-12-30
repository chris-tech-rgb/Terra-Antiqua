"""Recheck the source of the eastern route layer, independent of the renderer.

The base audit is read-only and needs only Python 3.10+. Optional terrain
and surface-water checks take local rasters documented in docs/eastern-roads.md.
"""

import argparse
import itertools
import math
import re
from collections import Counter
from dataclasses import dataclass, replace
from pathlib import Path

SOURCE = Path(__file__).resolve().parents[1] / "src" / "eastern_routes.inc"
HELLENISTIC = SOURCE.with_name("hellenistic_routes.inc")
FOUR_MODELS = ("geo-four-", "geo-span-four-")
HEADER = re.compile(
    r'^group\(L"([^"]+)", L"(?:\\.|[^"\\])*", (-?\d+), (-?\d+), L"([^"]+)",'
)
POINT = re.compile(r"\{(-?[\d.]+),(-?[\d.]+)\}")


@dataclass
class Study:
    start: int
    stop: int
    kind: str
    legs: list
    source: str


def check(condition, message):
    if not condition:
        raise ValueError(message)


def parse_studies(text):
    """Read the shared group format without mixing the two catalogues."""
    rows = {}
    for item in re.split(r"(?=^group\()", text, flags=re.MULTILINE)[1:]:
        head = HEADER.match(item)
        check(head, f"Cannot parse {item[:110]}")
        key, start, stop, kind = head.groups()
        a, b = int(start), int(stop)
        check((a == b == 0) or (a and b and a <= b), f"Invalid evidence dates in {key}")
        check(key not in rows, f"Duplicate id {key}")
        body = item.split("\n    }", 1)[0]
        legs = []
        for line in body.splitlines():
            if not line.strip().startswith("{{"):
                continue
            points = tuple((float(x), float(y)) for x, y in POINT.findall(line))
            check(
                len(points) >= 2 and len(points) == line.count("{") - 1,
                f"Incomplete geometry in {key}",
            )
            check(all(-180 <= x <= 180 and -90 <= y <= 90 for x, y in points), key)
            check(
                all(p != q for p, q in itertools.pairwise(points)),
                f"Repeated vertex in {key}",
            )
            legs.append(points)
        check(legs and 'L"http' in body, f"Missing line or source in {key}")
        rows[key] = Study(a, b, kind, legs, body)
    count = sum(len(r.legs) for r in rows.values())
    check(rows and count == text.count("\n        {{"), "Unparsed geometry")
    return rows


def hellenistic_approaches():
    """Extra anchors for the four-region audit, never part of Eastern totals."""
    names = ("sipylus", "tabai", "kibyra", "didyma", "pelusium")
    rows = parse_studies(HELLENISTIC.read_text(encoding="utf-8-sig"))
    return {"he-" + k: rows[k] for k in names}


def read_routes(source):
    text = source.read_text(encoding="utf-8-sig")
    rows = parse_studies(text)
    segments = [leg for r in rows.values() for leg in r.legs]
    distinct = {min(leg, leg[::-1]) for leg in segments}
    print(
        f"{len(rows)} studies, {len(segments)} lines, {len(distinct)} distinct complete lines"
    )
    print(dict(Counter(r.kind for r in rows.values())))
    for year in (-331, -1, 1, 14, 15, 150):
        match = [r for r in rows.values() if r.start <= year <= r.stop]
        print(
            f"{year:4d} in range: {len(match)} studies / {sum(len(r.legs) for r in match)} lines"
        )
    stations = text.split('itinerary(L"parthian",', 1)[1].split("\n    });", 1)[0]
    parts = re.findall(r'\{L"([^"]+)", L"(\d+[–\d]*)"\}', stations)
    ids = [k for k, _ in parts]
    chapters = set()
    last = 0
    for k, chapters_text in parts:
        bounds = list(map(int, chapters_text.split("–")))
        check(k in rows and last <= bounds[0] <= bounds[-1], f"Check section {k}")
        last = bounds[0]
        chapters.update(range(bounds[0], bounds[-1] + 1))
        check((rows[k].start, rows[k].stop) == (1, 14), f"Dating conflict in {k}")
    check(
        chapters == set(range(1, 20)) and len(set(ids)) == len(ids),
        "Incomplete or repeated sections in Parthian Stations",
    )
    # A model can cite the text for the flanking roads. It is never itself
    # a chapter of the itinerary and must not inherit its evidence window.
    check(
        set(ids) == {
            k for k, r in rows.items()
            if "parthian_stations.htm" in r.source and r.kind != "Modelled road"
        },
        "Check the set of studies using the Schoff translation",
    )
    audit_models(rows, ids)
    print(
        f"Parthian Stations: {len(parts)} studies, {sum(len(rows[k].legs) for k in ids)} lines"
    )
    key = "mes-arbela-plain"
    opts = re.findall(
        r'\{L"([^"]+)", (\d+)\}', text.split(f'group(L"{key}"')[1].split(");")[0]
    )
    check(
        [int(n) for _, n in opts] == [2] * 5 and len(rows[key].legs) == 10,
        "Crossing groups",
    )
    for (name, _), approach, exit_leg in zip(
        opts, rows[key].legs[::2], rows[key].legs[1::2]
    ):
        check(
            approach[-1] != exit_leg[0] and exit_leg[-1] == (44.01, 36.19),
            f"Check the open crossing at {name}",
        )
    return rows


def audit_models(rows, chapters):
    """Check both ends against the original linework before allowing any new links."""
    vertices = {}
    edges = set()
    models = {}
    sources = rows
    if any(key.startswith(FOUR_MODELS) for key in rows):
        sources = rows | hellenistic_approaches()
    for name, item in sources.items():
        model = item.kind == "Modelled road"
        check(model == name.startswith("geo-"), f"Mislabelled model {name}")
        if model:
            check(len(item.legs) == 1 and not item.start and not item.stop,
                  f"A model must be one undated link: {name}")
            models[name] = item.legs[0]
            continue
        for i, leg in enumerate(item.legs):
            for pt in leg:
                vertices.setdefault(pt, set()).add((name, i))
            edges.update(tuple(sorted(pair)) for pair in itertools.pairwise(leg))
    for name, leg in models.items():
        ends = [vertices.get(p, set()) for p in (leg[0], leg[-1])]
        check(any(i != j for i in ends[0] for j in ends[1]), f"Unanchored estimate: {name}")
        check(len(set(leg)) == len(leg), f"Loop on estimated route: {name}")
        if name.startswith(FOUR_MODELS):
            check_four_link(name, leg, ends, sources)
        if "parthian_stations.htm" in rows[name].source:
            check(any(k in chapters for anchors in ends for k, _ in anchors),
                  f"Unrelated itinerary reference on {name}")
        for segment in itertools.pairwise(leg):
            edge = tuple(sorted(segment))
            check(edge not in edges, f"Duplicated linework in {name}: {edge}")
            edges.add(edge)
    if models:
        print(f"Independently anchored terrain links: {len(models)}")


def shared_vertices(rows):
    """Find neighbours of individual strokes, including different legs of one study."""
    at = {}
    neighbours = {}
    for key, study in rows.items():
        for n, leg in enumerate(study.legs):
            item = key, n
            neighbours[item] = set()
            for lon, lat in set(leg):
                others = at.setdefault((round(lon, 5), round(lat, 5)), set())
                for other in others - {item}:
                    neighbours[item].add(other)
                    neighbours[other].add(item)
                others.add(item)
    return neighbours


def compare_branches(previous, current):
    """Count newly attached old lines without assigning a date to unrecorded links."""
    for key, study in previous.items():
        check(key in current, f"Removed {key}")
        replacement = current[key]
        check(len(study.legs) == len(replacement.legs), f"Re-segmented {key}")
        for old, new in zip(study.legs, replacement.legs):
            # An inserted junction may split an interval between existing controls.
            points = iter(new)
            check(all(p in points for p in old), f"Changed earlier alignment of {key}")
    old_graph, graph = shared_vertices(previous), shared_vertices(current)
    single = {k for k, ns in old_graph.items() if not ns}
    attached = {k for k in single if graph[k]}
    fresh = graph.keys() - old_graph.keys()
    anchored = sum(any(v in old_graph for v in graph[k]) for k in fresh)
    print(f"New strokes: {len(fresh)}, directly touching an older stroke: {anchored}")
    if fresh and all(current[key].kind == "Modelled road" for key, _ in fresh):
        for key, study in previous.items():
            if current[key] == study:
                continue
            # Preserve the strict comparison except for one documented correction
            # to Ammianus 23.2.7. No other text or geometry may change.
            corrected = study.source.replace("on boats and reached", "on a bridge of boats and reached")
            check(key == "mes-hierapolis" and current[key] == replace(study, source=corrected),
                  f"An estimate changed the source linework, date or reading of {key}")
            print(f"{key} wording corrected: pontoon bridge")
    remaining = sum(not ns for ns in graph.values())
    print(f"Isolated strokes: {len(single)} before, {remaining} now")
    for key, n in sorted(attached):
        a = current[key]
        for other, m in sorted(graph[key, n]):
            b = current[other]
            start, stop = max(a.start, b.start), min(a.stop, b.stop)
            overlap = start <= stop and a.start != 0 and b.start != 0
            dates = f"{start} to {stop}" if overlap else "cross-period only"
            if b.kind == "Modelled road":
                dates = "model only"
            print(f"  {key}[{n}] meets {other}[{m}] / {dates}")


def inner_gaps(rows):
    """Screen consecutive strokes independently of connections at their far ends.

    These pairs are for inspection only. A river, a fork or two incompatible
    alternatives can look like an omitted link. Never generate a line here.
    """
    spans = {}
    for key, study in rows.items():
        for leg in study.legs:
            spans.setdefault(frozenset((leg[0], leg[-1])), []).append(key)

    def kilometres(a, b):
        dx = math.remainder(a[0] - b[0], 360) * math.cos(math.radians((a[1] + b[1]) / 2))
        return 111.2 * math.hypot(dx, a[1] - b[1])

    for key, study in rows.items():
        for i, (left, right) in enumerate(itertools.pairwise(study.legs)):
            if not set(left).isdisjoint(right):
                continue
            a, b = left[-1], right[0]
            gap = kilometres(a, b)
            # Only screen forward pairs whose inner ends are nearest.
            if gap > min(kilometres(x, y) for x in (left[0], a) for y in (b, right[-1])):
                continue
            yield gap, key, i, spans.get(frozenset((a, b)), [])


def review_gaps(rows, four_regions=False):
    """Review independent source strokes, including reversed and non-adjacent pairs.

    Report geometric candidates only. Compare all four end combinations even
    when a stroke has a neighbour at its far end. Do not create edges.
    """
    fringe = {"ca-mespila", "ca-kentrites", "ca-marand", "ca-media", "cas-kotur",
              "cas-pagan", "cas-salmas", "cas-aqchay", "lv-navkur"}
    if four_regions:
        # Keep the Anatolian and Sinai approaches from the Levant studies.
        # Other Levantine entries stop in Syria, Mesopotamia or on the coast.
        prefixes = ("arabia-", "wd-", "eg-", "sinai-", "ca-", "cas-", "lv-")
        exclude = {"lv-navkur", "lv-thapsacus", "lv-nisibis", "lv-marathus",
                   "lv-sidon", "lv-gaza", "lv-return"}
        sources = {k: r for k, r in rows.items() if k.startswith(prefixes) and k not in exclude}
        sources.update(hellenistic_approaches())
        print("Four regions: pairs for review may include forks or alternative readings.")
    else:
        sources = {k: r for k, r in rows.items() if k.startswith(("mes-", "ir-")) or k in fringe}
    spans = {}
    models = [(name, row.legs[0]) for name, row in rows.items() if row.kind == "Modelled road"]
    for k, r in (rows | sources).items():
        for path in r.legs:
            spans.setdefault(frozenset((path[0], path[-1])), []).append(k)

    def gap(a, b):
        latitude = math.radians((a[1] + b[1]) / 2)
        return 111.2 * math.hypot((b[0] - a[0]) * math.cos(latitude), b[1] - a[1])

    def facing(near, tip, target):
        c = math.cos(math.radians(tip[1]))
        x, y = c * (tip[0] - near[0]), tip[1] - near[1]
        u, v = c * (target[0] - tip[0]), target[1] - tip[1]
        return x * u + y * v >= math.cos(math.pi / 6) * math.hypot(x, y) * math.hypot(u, v)

    legs = [(k, i, path, set(path)) for k, r in sources.items() for i, path in enumerate(r.legs)]
    counts = Counter()
    endpoints = {}
    for (k, i, left, u), (j, n, right, v) in itertools.combinations(legs, 2):
        same = k == j
        if same:
            counts["same study pairs"] += 1
        if not u.isdisjoint(v):
            continue
        km, a, b = min((gap(left[x], right[y]), x, y) for x in (0, -1) for y in (0, -1))
        aligned = (facing(left[1 if a == 0 else -2], left[a], right[b]) and
                   facing(right[1 if b == 0 else -2], right[b], left[a]))
        if not same and not (aligned and 0.5 <= km <= 65):
            continue
        category = "successive" if same and n == i + 1 else "other pair" if same else "across studies"
        pair = frozenset((left[a], right[b]))
        match = spans.get(pair, [])
        if same and n == i + 1:
            endpoints[pair] = bool(match)
        counts[category] += 1
        counts[category + " with exact span"] += bool(match)
        note = ", ".join(match) or "review"
        if four_regions and not match:
            # Where a hairpin or branch turns back, the closest tips can be
            # the wrong ones. Report other attachments separately, never as
            # an exact span of the screened tips.
            other = [
                name for name, path in models
                if (path[0] in u and path[-1] in v) or (path[-1] in u and path[0] in v)
            ]
            if other:
                counts[category + " joined elsewhere"] += 1
                note = "other attachment: " + ", ".join(other)
        print(f"{category} {k}[{i}][{a}] to {j}[{n}][{b}] {km:.2f} km / {note}")
    print(f"Scope: {len(sources)} original studies, {len(legs)} strokes / {dict(counts)}")
    print(f"Distinct consecutive pairs: {len(endpoints)}, exactly spanned: {sum(endpoints.values())}")


def proper_crossing(a, b, c, d):
    """Exclude a shared endpoint, which is a legitimate attachment."""
    def side(p, u, v):
        return (p[0] - u[0]) * (v[1] - u[1]) - (p[1] - u[1]) * (v[0] - u[0])

    return (side(a, c, d) * side(b, c, d) < 0 and side(c, a, b) * side(d, a, b) < 0)


def check_four_link(key, leg, ends, sources):
    """Match both tips to distinct cited strokes, in either drawing direction."""
    refs = re.findall(r"\[\[road-(east|hellenistic)-([\w-]+):", sources[key].source)
    catalogue = "hellenistic" if key.startswith(("geo-four-he-", "geo-span-four-he-")) else "east"
    check(1 <= len(refs) <= 2 and len(refs) == len(set(refs))
          and all(book == catalogue for book, _ in refs),
          f"Check the source catalogue for {key}")
    parents = {("he-" if book == "hellenistic" else "") + name for book, name in refs}
    segments = list(itertools.pairwise(leg))
    check(not any(proper_crossing(*u, *v) for u, v in itertools.combinations(segments, 2)),
          f"Self-intersection in {key}")

    # A junction may touch several branches. Require a valid pairing, rather
    # than treating every nearby branch as the intended approach.
    def clear(stroke):
        name, i = stroke
        return not any(proper_crossing(*u, *v) for u in segments
                       for v in itertools.pairwise(sources[name].legs[i]))

    candidates = [(a, b) for a in ends[0] for b in ends[1]
                  if a != b and {a[0], b[0]} == parents]
    check(candidates, f"Check the two cited approaches for {key}")
    check(any(clear(a) and clear(b) for a, b in candidates),
          f"Crosses an approach before attachment: {key}")


def check_internal_links(rows):
    """A model must bridge the intended gap, even in studies with alternative branches."""
    if "geo-mid-mespila" not in rows:
        return
    for key, entry in rows.items():
        if key.startswith(FOUR_MODELS):
            continue  # Checked separately, including reversed and non-adjacent strokes.
        if not key.startswith(("geo-mid-", "geo-span-", "geo-irn-gangush-rim")):
            continue
        parents = re.findall(r"\[\[road-east-([\w-]+):", entry.source)
        check(parents and all(k in rows and rows[k].kind != "Modelled road" for k in parents),
              f"Missing source study for {key}")
        segments = list(itertools.pairwise(entry.legs[0]))
        check(not any(proper_crossing(*u, *v) for u, v in itertools.combinations(segments, 2)),
              f"Self-intersection in {key}")
        left, right = entry.legs[0][0], entry.legs[0][-1]
        for parent in parents:
            for approach in rows[parent].legs:
                if left in approach or right in approach:
                    check(not any(proper_crossing(*u, *v) for u in segments
                                  for v in itertools.pairwise(approach)),
                          f"Crosses its own approach {parent} before attachment: {key}")
        if len(parents) == 1:
            legs = rows[parents[0]].legs
            check(any(a[-1] == left and b[0] == right for a, b in itertools.pairwise(legs)),
                  f"Incorrect inner ends for {key}")
        else:
            check(any(left in a for a in rows[parents[0]].legs)
                  and any(right in b for b in rows[parents[-1]].legs), f"Wrong parents for {key}")
    link = rows["geo-mid-mespila"].legs[0]
    for k, q in (("ca-mespila", link), ("lv-navkur", link[::-1])):
        a, b = rows[k].legs
        check(q[0] == a[-1] and q[-1] == b[0], f"Wrong shared approaches in {k}")
    for key, r in rows.items():
        if key.startswith("geo-span-"):
            check(r.kind == "Modelled road" and not r.start and not r.stop, key)


def check_palmyra(rows):
    # Neither half of the two desert roads is isolated. The southern
    # alternative meets the approaches but cannot stand in for the gap.
    links = {"mes-desert-dura", "mes-qaara", "mes-apamea"}
    south = "geo-mes-qaara-south"
    if not any("geo-" + k in rows for k in links) and south not in rows:
        return  # Earlier archives did not model these gaps.
    exact = {(k, n): names for _, k, n, names in inner_gaps(rows)}
    for key in links:
        name = "geo-" + key
        check(name in exact.get((key, 0), []), f"Unspanned inner ends at {key}")
    check(south in rows, "Missing southern water comparison")
    west, east = rows["mes-qaara"].legs
    path = rows[south].legs[0]
    check(path[0] in west[:-1] and path[-1] in east[1:] and
          min(y for _, y in path) < min(y for _, y in rows["geo-mes-qaara"].legs[0]),
          "Keep the southern route distinct from the direct terrain test")


def check_branches(rows):
    """Distinguish street junctions, rival gates and unresolved river crossings."""
    if "mes-babylon-crossing" not in rows:
        return  # Allows earlier releases to be audited independently.
    south, north = rows["mes-babylon-procession"].legs
    (bridge,) = rows["mes-babylon-crossing"].legs
    check(
        bridge[0] == south[-1] and bridge[-1] == north[0]
        and rows["mes-babylon-crossing"].kind == "Reconstructed corridor",
        "The lost section must stay a separate reconstruction",
    )
    gate_a, gate_b = rows["mes-nineveh-halahhi"].legs
    check(gate_a[0] != gate_b[0] and gate_a[-1] == gate_b[-1], "Gate alternatives")
    for key in (
        "mes-kalhu-quwair",
        "mes-balawat-kilizu",
        "ir-tamukkan-dalaki",
        "ir-sarakhs",
    ):
        approach, departure = rows[key].legs
        check(approach[-1] != departure[0], f"Unproven crossing at {key}")
    trace = rows["mes-kalhu-gates"].legs[2]
    extension = rows["mes-kalhu-quwair"].legs[0]
    check(
        trace[-1] == extension[0] and set(trace) & set(extension) == {trace[-1]},
        "Keep the Kalhu approach selectable. Extend from the last old point.",
    )
    graph = shared_vertices(rows)
    for a, b in (
        ("mes-babylon-procession", "mes-merkes-temple"),
        ("mes-merkes-temple", "mes-merkes-east"),
        ("mes-harran", "mes-edessa"),
        ("mes-harran", "mes-singara"),
        ("ir-fars-kavar", "ir-fars-zanjiran"),
        ("ir-neka-sari", "ir-shamshir"),
    ):
        check(any(k == b for k, _ in graph[a, 0]), f"Missing junction: {a} / {b}")


def contact_totals(routes):
    """Count study pairs once, even at multiple controls or on parallel readings."""
    graph = shared_vertices(routes)
    pairs = {(a, b) for (a, _), others in graph.items() for b, _ in others if a < b}
    incomplete = separate = overlap = 0
    for a, b in pairs:
        u, v = routes[a], routes[b]
        if not (u.start and v.start):
            incomplete += 1
        elif max(u.start, v.start) <= min(u.stop, v.stop):
            overlap += 1
        else:
            separate += 1
    if "ir-karun-uplands" in routes:
        main = routes["ir-gorgan-axis"].legs[0]
        lane = routes["ir-gorgan-lane"].legs[0]
        check(set(main) & set(lane) == {main[2]} and lane[2] == main[2],
              "The transverse lane must cross the street at the surveyed hollow")
        check(not any(k == "ir-gorgan-hollows" for k, _ in graph["ir-gorgan-lane", 0]),
              "No gate to the outer tracks has been established")
        for a, b in (
            ("ir-ardal-farsan", "ir-borujen"),
            ("ir-izadkhast", "ir-kabas"),
            ("ir-ray-gachin", "ir-gachin-qom"),
            ("mes-hatra-saadya", "mes-hatra-ashur-foietta"),
        ):
            check(tuple(sorted((a, b))) in pairs, f"Lost shared control at {a} / {b}")
        for key in ("ir-karun-uplands", "ir-kabas", "ir-ardal-farsan", "ir-gachin-qom"):
            left, right = routes[key].legs
            check(not set(left).intersection(right), f"Check unresolved crossing at {key}")
        check(not routes["ir-ray-gachin"].start and not routes["ir-gachin-qom"].start,
              "A disputed age of the inn cannot date the road")
    if "ir-jaz-north" in routes:
        for old, leg, branch in (
            ("up-bampur", 0, "ir-dalgan"),
            ("up-halil", 0, "ir-jaz-north"),
            ("ir-gachin-qom", 1, "ir-qom-kashan"),
            ("ir-gachin-qom", 1, "ir-qom-khorheh"),
            ("mes-merkes-east", 0, "mes-merkes-upper"),
        ):
            check((branch, 0) in graph[old, leg], f"Missing branch at {old} / {branch}")
        for key, old in (("ir-dalgan", "up-bampur"), ("ir-jaz-north", "up-halil")):
            study = routes[key]
            check(not study.start and not study.stop, f"Undated well route dated at {key}")
            check(set(study.legs[0]) & set(routes[old].legs[0][1:-1]),
                  f"Do not extend the dry-basin tip of {old}")
        check(("ir-jaz-north", 0) in graph["ir-dalgan", 0], "Missing well-route contact")
        for (key, _), nearby in graph.items():
            if key.startswith("ir-gangush-"):
                check(not routes[key].start, f"Pottery cannot date a hollow way at {key}")
                check(not any(k.startswith("ir-gorgan-") for k, _ in nearby),
                      "No access through the Gorgan wall has been documented here")
    return f"Contacts {len(pairs)} overlap {overlap} different {separate} incomplete {incomplete}"


def surface_log(routes, path):
    """Read one complete --verify-transport pass, without conflating eras."""
    checked = {}
    expected = {(k, n) for k, r in routes.items() for n in range(len(r.legs))}
    for line in path.read_text(encoding="utf-8-sig").splitlines():
        if not line.startswith("Surface "):
            continue
        cols = line.split()
        check(
            len(cols) == 14 and cols[1].startswith("road-east-"),
            "Malformed surface row",
        )
        key, leg = cols[1].removeprefix("road-east-"), int(cols[2])
        pair = key, leg
        check(
            pair in expected and pair not in checked, f"Unexpected or repeated {pair}"
        )
        year, n, sea, lake, omitted, longest, runs = map(int, cols[3:10])
        ends = tuple(map(float, cols[10:]))
        wet = sea + lake
        check(
            min(sea, lake, omitted, runs, longest) >= 0
            and 0 <= wet + omitted <= n
            and runs <= wet
            and longest <= wet <= longest * runs
            and bool(wet) == bool(runs) == bool(longest) == any(ends),
            f"Impossible sample totals on {pair}",
        )
        study = routes[key]
        check(year == (study.start or -331), f"Unexpected year for {pair}")
        points = study.legs[leg]
        # Each control interval is first split at about 1 km in the atlas,
        # then at 0.2 km for the verification run. Allow round-off at ties.
        lo = hi = 1
        for p, q in itertools.pairwise(points):
            length = math.dist(p, q)
            pieces = max(1, math.ceil(length * 112))
            lo += pieces * max(1, math.ceil(length * 560 / pieces - 1e-8))
            hi += pieces * max(1, math.ceil(length * 560 / pieces + 1e-8))
        check(
            lo <= n <= hi,
            f"Stale or incomplete path for {pair}, got {n}, expected {lo}–{hi}",
        )
        if wet:
            for k in range(2):
                axis = [p[k] for p in points]
                check(
                    all(
                        min(axis) - 0.0001 <= a <= max(axis) + 0.0001
                        for a in ends[k::2]
                    ),
                    f"Contact off trace {pair}",
                )
        checked[pair] = {
            "year": year,
            "samples": n,
            "sea": sea,
            "lake": lake,
            "other": omitted,
            "longest": longest,
            "runs": runs,
            "ends": ends,
        }
    check(
        checked.keys() == expected,
        f"Missing samples on {len(expected - checked.keys())} lines",
    )
    contacts = {k for k, s in checked.items() if s["sea"] or s["lake"]}
    print(
        f"Surface at opening dates: {sum(s['samples'] for s in checked.values())} samples, "
        f"{len(contacts)} of {len(expected)} lines touch water across {len({k[0] for k in contacts})} studies."
    )
    for k, i in sorted(contacts):
        v = checked[k, i]
        print(
            f"{k}/{i} at {v['year']}: {v['sea']} marine, {v['lake']} inland, {v['runs']} separate intervals"
        )
    return checked


def terrain_checks(routes, path, south=None, water=None, heights=None, occ=None):
    import numpy as np
    import rasterio
    import scipy.ndimage as ndi
    import scipy.sparse as sp
    import scipy.sparse.csgraph as graph
    from shapely.affinity import scale
    from shapely.geometry import LineString

    def relief_corridor(d, anchors, weight=48, blur=0.70, barrier=None):
        xs, ys = zip(*anchors)
        y0, x0 = d.index(min(xs) - 0.135, max(ys) + 0.135)
        y1, x1 = d.index(max(xs) + 0.135, min(ys) - 0.135)
        wdt, hgt = x1 - x0, y1 - y0
        z = d.read(1, window=((y0, y1), (x0, x1))).astype("float64")
        if blur:
            z = ndi.gaussian_filter(z, blur)
        mx = d.res[0] * 111320 * math.cos(math.radians(np.mean(ys)))
        my = d.res[1] * 110574
        ids = np.arange(z.size).reshape(z.shape)
        I = []
        J = []
        V = []
        for dx, dy in [(0, 1), (1, 0), (1, 1), (1, -1)]:
            A = ids[max(0, -dy) : hgt - max(0, dy), : wdt - dx].ravel()
            B = A + dx + dy * wdt
            length = (dx * mx) ** 2 + (dy * my) ** 2
            slope2 = ((z.ravel()[A] - z.ravel()[B]) ** 2) / length
            if barrier is not None:
                allowed = ~(barrier.ravel()[A] | barrier.ravel()[B])
                A, B, slope2 = A[allowed], B[allowed], slope2[allowed]
            I.append(A)
            J.append(B)
            V.append(length**0.5 * (1 + weight * slope2))
        matrix = sp.csr_matrix(
            (np.concatenate(V), (np.concatenate(I), np.concatenate(J))),
            shape=(z.size, z.size),
        )
        yy, xx = rasterio.transform.rowcol(d.transform, np.array(xs), np.array(ys))
        anchor_idx = ids[np.array(yy) - y0, np.array(xx) - x0]
        path = [anchor_idx[0]]
        for a, b in itertools.pairwise(anchor_idx):
            _cost, prev = graph.dijkstra(
                matrix, directed=False, indices=int(a), return_predecessors=True
            )
            steps = []
            while b != a:
                steps.append(b)
                b = prev[b]
                check(b >= 0, "Unreachable control in the relief model")
            path.extend(reversed(steps))
        X, Y = rasterio.transform.xy(
            d.transform, y0 + np.array(path) // wdt, x0 + np.array(path) % wdt
        )
        coords = np.column_stack((X, Y))
        coords[0], coords[-1] = anchors[0], anchors[-1]
        return LineString(coords)

    if heights:
        anatolian_checks(routes, relief_corridor, heights, occ)
    anchors = {
        "ir-stations-media": [
            (47.96, 34.50),
            (48.12012, 34.78241),
            (48.16334, 34.81296),
            (48.52, 34.80),
        ],
        "ir-stations-gates": [(51.44, 35.59), (52.17604, 35.2774), (52.49, 35.28)],
    }
    with rasterio.open(path) as d:
        check(
            d.crs.is_geographic and abs(d.res[0] - 1 / 240) < 1e-7,
            "Use the 15 arc-second tile",
        )
        for key, controls in anchors.items():
            line = relief_corridor(d, controls)
            pts = tuple(
                (round(x, 3), round(y, 3)) for x, y in line.simplify(0.008).coords
            )
            check(routes[key].legs == [pts], f"Recheck terrain controls in {key}")
            xkm = 111.32 * math.cos(math.radians(np.mean([p[1] for p in controls])))

            def metric(line, factor=xkm):
                return scale(line, factor, 110.574, origin=(0, 0))

            alternative = relief_corridor(d, [controls[0], controls[-1]])
            separation = metric(line).hausdorff_distance(metric(alternative))
            print(
                f"{key}: {len(pts)} points verified, removing interior controls shifts the model by up to ~{separation:.2f} km"
            )

    if not south:
        return
    from rasterio.io import MemoryFile
    from rasterio.merge import merge
    from rasterio.warp import reproject

    def via(terrain, a, b):
        line = relief_corridor(terrain, [a, b])
        pts = [(round(x, 3), round(y, 3)) for x, y in line.simplify(0.008).coords]
        pts[0], pts[-1] = a, b
        return pts

    legs = routes["ir-kur"].legs
    check(
        len(legs) == 4 and all(legs[i][-1] != legs[i + 1][0] for i in (0, 2)),
        "The northern pass and the southern crossing both have open gaps",
    )
    with rasterio.open(path) as d, rasterio.open(south) as twin, MemoryFile() as mem:
        check(
            twin.crs == d.crs
            and twin.res == d.res
            and twin.bounds.top == d.bounds.bottom,
            "For the southern route use N30E045 together with N45E045",
        )
        array, transform = merge(
            [d, twin], bounds=(49.7, 29.435, 53.4, 31.05), target_aligned_pixels=True
        )
        with mem.open(
            driver="GTiff",
            width=array.shape[2],
            height=array.shape[1],
            count=1,
            transform=transform,
            dtype=array.dtype,
            crs=d.crs,
        ) as f:
            f.write(array)
            a, m, b = (51.508, 30.17), (52.41036, 30.00322), (52.695, 29.96)
            west = via(f, a, m) + via(f, m, b)[1:]
            east = via(f, (52.795, 29.955), (52.88841, 29.935945))
            check(
                [tuple(west), tuple(east)] == legs[2:],
                "Recheck the southern Kor hypothesis",
            )
            print("Southern approach via Malyan verified. No line spans the Kor gap.")
        if not water:
            return
        ends = [(51.678, 29.599), (51.805, 29.436)]
        xs, ys = zip(*ends)
        y0, x0 = twin.index(min(xs) - 0.135, max(ys) + 0.135)
        y1, x1 = twin.index(max(xs) + 0.135, min(ys) - 0.135)
        box = ((y0, y1), (x0, x1))
        peak = np.zeros((y1 - y0, x1 - x0), np.uint8)
        with rasterio.open(water) as lake:
            check(
                lake.bounds.left == 50 and lake.bounds.top == 30,
                "Use 50E_30N occurrence",
            )
            reproject(
                rasterio.band(lake, 1),
                peak,
                dst_transform=twin.window_transform(box),
                dst_crs=twin.crs,
                resampling=rasterio.enums.Resampling.max,
            )
        near = relief_corridor(twin, ends, barrier=peak >= 5)
        pts = tuple((round(x, 4), round(y, 4)) for x, y in near.simplify(0.004).coords)
        check(
            pts == routes["ir-fars-joreh"].legs[0][3:7],
            "Recheck the Parishan lake approach",
        )
        for threshold in (10, 25, 50):
            alt = relief_corridor(twin, ends, barrier=peak >= threshold)

            def metric_lake(line):
                return scale(
                    line, 111.32 * math.cos(math.radians(29.52)), 110.574, origin=(0, 0)
                )

            shift = metric_lake(near).hausdorff_distance(metric_lake(alt))
            print(
                f"Parishan: JRC threshold 5 vs {threshold}%, maximum separation ~{shift:.2f} km"
            )


# Each small modern inset has its own georeference and is kept out of the
# historical renderer. Column and row counts refer to the 0.00025 degree grid.
# Trace the two sides of a submerged valley only up to the last dry anchors.
# These are sensitivity tests on modern relief. They cannot date a highway.
def anatolian_checks(routes, relief_corridor, heights, occurrence):
    import numpy as np
    import rasterio
    import scipy.ndimage as ndi
    from rasterio.warp import reproject
    from shapely.affinity import scale
    from shapely.geometry import LineString

    def pair(d, lake, a, b, threshold):
        xs, ys = zip(a, b)
        y0, x0 = d.index(min(xs) - 0.135, max(ys) + 0.135)
        y1, x1 = d.index(max(xs) + 0.135, min(ys) - 0.135)
        check(
            x0 >= 0 and y0 >= 0 and x1 <= d.width and y1 <= d.height,
            "Anatolian relief tile",
        )
        mask = None
        # Only the connected natural lake is relevant in the east.
        # Do not force the path around the modern Karakaya reservoir.
        hazar = min(xs) >= 39.16 and max(xs) <= 39.85 and min(ys) > 38.26
        if hazar or a[0] < 38:
            occ = np.zeros((y1 - y0, x1 - x0), np.uint8)
            reproject(
                rasterio.band(lake, 1),
                occ,
                dst_transform=d.window_transform(((y0, y1), (x0, x1))),
                dst_crs=d.crs,
                resampling=rasterio.enums.Resampling.max,
            )
            mask = occ >= threshold
            if hazar:
                cc, _ = ndi.label(mask)
                v, u = d.index(39.40580, 38.48762)
                comp = (
                    cc[v - y0, u - x0]
                    if 0 <= v - y0 < occ.shape[0] and 0 <= u - x0 < occ.shape[1]
                    else 0
                )
                mask = (cc == comp) if comp else None
        return relief_corridor(d, (a, b), barrier=mask)

    def rebuild(controls, threshold):
        points = []
        west = int(controls[0][0] < 30)
        with rasterio.open(heights[west]) as d, rasterio.open(occurrence[west]) as lake:
            check(
                d.crs.is_geographic and abs(d.res[0] - 1 / 240) < 1e-7,
                "ETOPO 15s required",
            )
            for a, b in itertools.pairwise(controls):
                route = pair(d, lake, a, b, threshold)
                pts = [
                    (round(x, 4), round(y, 4)) for x, y in route.simplify(0.005).coords
                ]
                pts[0], pts[-1] = a, b
                points.extend(pts[1:] if points else pts)
        return tuple(points)

    tests = [
        (
            "Ergani",
            [(39.767, 38.267), (39.229, 38.526)],
            routes["ca-upper-tigris"].legs[0][6:],
        ),
        (
            "Gezin",
            [
                (40.233, 37.912),
                (39.79767, 38.22984),
                (39.66408, 38.38669),
                (39.55071, 38.5129),
                (39.23827, 38.42525),
                (39.03744, 38.45725),
            ],
            routes["ca-upper-tigris"].legs[1],
        ),
        ("Marmara", [(27.847, 39.122), (28.04, 38.488)], routes["lv-hermus"].legs[1]),
        ("Burdur", [(30.38, 37.65), (30.172, 38.07)], routes["lv-ascania"].legs[0][3:]),
    ]
    for label, controls, drawn in tests:

        def km(seq, lat=controls[0][1]):
            return scale(
                LineString(seq),
                111.32 * math.cos(math.radians(lat)),
                110.574,
                origin=(0, 0),
            )

        checked = rebuild(controls, 5)
        check(checked == drawn, f"Recheck the {label} sketch")
        for th in (10, 25, 50):
            shift = km(checked).hausdorff_distance(km(rebuild(controls, th)))
            print(
                f"{label}: JRC threshold 5 vs {th}%, drawn line separation ~{shift:.2f} km"
            )
    west, east = routes["ca-tomisa"].legs
    check(
        west == rebuild([(38.3645942, 38.422023), (38.46659, 38.44395)], 5)
        and east == rebuild([(39.03744, 38.45725), (38.79358, 38.43332)], 5)[:-1],
        "Two independent approaches to the unlocated Euphrates crossing",
    )
    check(
        east[0] == routes["ca-upper-tigris"].legs[1][-1]
        and west[0] == routes["ca-melitene"].legs[0][-1]
        and west[-1][0] < east[-1][0] - 0.35,
        "Open gap and junctions at the ends of the study",
    )
    print(
        "Both approaches stop short of a crossing. Küllük joins only the Gezin interpretation."
    )


def regional_archive(path):
    """Screen the wider archive without joining near misses or moving source coordinates."""
    import csv
    from collections import defaultdict

    boxes = [(26, 36, 40, 42), (40, 38, 50, 45), (24, 22, 35, 32), (35, 12, 60, 32)]

    def inside(p):
        x, y = p
        return any(w <= x < e and s <= y < n for w, s, e, n in boxes)

    def vector(a, b):
        scale = math.cos(math.radians((a[1] + b[1]) / 2))
        return (b[0] - a[0]) * scale, b[1] - a[1]

    def distance(a, b):
        return 111.32 * math.hypot(*vector(a, b))

    def facing(prev, end, target):
        u, v = vector(prev, end), vector(end, target)
        return sum(a * b for a, b in zip(u, v)) >= math.cos(math.radians(35)) * math.hypot(*u) * math.hypot(*v)

    # For connectivity use ends only. For dangling ends reject contacts
    # even at an interior vertex, including contacts outside the boxes.
    nodes = defaultdict(set)
    occurrences = Counter()
    names, ends, tips = {}, {}, []
    old_limit = csv.field_size_limit(64 * 1024**2)
    try:
        with path.open(encoding="utf-8-sig", newline="") as f:
            for row in csv.DictReader(f, delimiter="\t"):
                fid = int(row["fid"])
                if fid in (14768, 14769):
                    continue  # Temporary ferries
                line = [tuple(map(float, p.split(","))) for p in row["points"].split()]
                a, b = ends[fid] = line[0], line[-1]
                nodes[a].add(fid)
                nodes[b].add(fid)
                occurrences.update(set(line))
                if not any(map(inside, line)):
                    continue
                names[fid] = " ".join(row["name"].casefold().split())
                if a != b:
                    for end, sequence in [(a, line), (b, reversed(line))]:
                        if inside(end):
                            prev = next((p for p in sequence if distance(p, end) > 3), b if a == end else a)
                            tips.append((fid, end, prev))
    finally:
        csv.field_size_limit(old_limit)

    def components(ids):
        left = set(ids)
        while left:
            part = {left.pop()}
            todo = list(part)
            while todo:
                for point in ends[todo.pop()]:
                    found = nodes[point] & left
                    todo.extend(found)
                    part.update(found)
                    left.difference_update(found)
            yield part

    groups = defaultdict(list)
    for fid, name in names.items():
        if name:
            groups[name].append(fid)
    network = {i: n for n, part in enumerate(components(ends)) for i in part}
    split = compared = linked = 0
    for ids in groups.values():
        parts = list(components(ids))
        split += len(parts) > 1
        for u, v in itertools.combinations(parts, 2):
            compared += 1
            linked += network[min(u)] == network[min(v)]
    print(f"Itiner-e sample: {len(names)} strokes, {len(groups)} names, {split} split, "
          f"{linked}/{compared} component pairs connected in the whole archive")
    tips = [t for t in tips if occurrences[t[1]] == 1]
    count = same = 0
    for (i, a, prev), (j, b, last) in itertools.combinations(tips, 2):
        if i == j or distance(a, b) > 120:
            continue
        count += 1
        same += bool(names[i]) and names[i] == names[j]
        if facing(prev, a, b) and facing(last, b, a):
            print(f"Facing ends {i} {j}, {distance(a, b):.2f} km, {a} to {b}")
    print(f"Archive: {len(tips)} open ends, {count} pairs within 120 km, {same} with the same name")


def road_archive(routes, path):
    """Reconstruct three study lines from their original vertices, leaving uncertain dates open."""
    import csv

    from shapely.geometry import LineString

    groups = [
        (
            "ca-melitene",
            [
                6318,
                6319,
                6320,
                6322,
                6321,
                6329,
                6330,
                6331,
                6364,
                6365,
                6332,
                6333,
                6400,
            ],
        ),
        ("ca-euphrates-bank", [6349, 6350, 6351]),
        ("ca-dascusa", [6248, 6399, 6362]),
    ]
    ids = {n for _, ff in groups for n in ff}
    old = csv.field_size_limit(64 * 1024**2)
    try:
        with path.open(encoding="utf-8-sig", newline="") as f:
            rows = {
                int(r["fid"]): r
                for r in csv.DictReader(f, delimiter="\t")
                if int(r["fid"]) in ids
            }
    finally:
        csv.field_size_limit(old)
    check(rows.keys() == ids, "Missing Itiner-e sections")
    dated = {
        n: (int(r["start"]), int(r["end"]))
        for n, r in rows.items()
        if int(r["start"]) or int(r["end"])
    }
    check(dated == {6329: (79, 0), 6330: (79, 0)}, "Review the road chronology")
    for name, ff in groups:
        coords = []
        for n in ff:
            p = [tuple(map(float, s.split(","))) for s in rows[n]["points"].split()]
            q = list(LineString(p).simplify(0.0008).coords)
            check(not coords or coords[-1] == q[0], "Original Itiner-e junction")
            coords.extend(q[1:] if coords else q)
        check(tuple(coords) == routes[name].legs[0], f"Archive mismatch {name}")
    one = routes["ca-melitene"].legs[0]
    two = routes["ca-euphrates-bank"].legs[0]
    check(
        two[0] in one and two[-1] in one and one[-1] == routes["ca-dascusa"].legs[0][0],
        "Junctions below Perre and near the later city",
    )
    print(
        f"{len(ids)} archive sections checked. Two have only a start date. The others are undated."
    )


CROPS = [
    ("Habbaniyah", (43.185, 33.180, 43.710, 33.495), 5, 4, 0),
    ("Hawr al Malih", (44.265, 32.772, 44.405, 32.856), 2, 1, 0),
    ("Parishan", (51.635, 29.410, 51.935, 29.596), 3, 2, 1),
    ("Hazar", (39.140, 38.300, 39.640, 38.580), 5, 4, 2),
    ("Marmara", (27.790, 38.490, 28.150, 38.700), 4, 3, 3),
    ("Burdur", (30.060, 37.626, 30.440, 37.860), 4, 3, 2),
]
INSETS = SOURCE.parent / "road_water.inc"


def lake_capture(spec, occurrence):
    """Bin observed area means, without resampling the road or dating a shore."""
    import numpy as np
    import rasterio
    from rasterio.windows import from_bounds

    name, bounds, dx, dy, _ = spec
    with rasterio.open(occurrence) as src:
        check(
            src.crs.to_epsg() == 4326 and src.res == (0.00025,) * 2,
            "JRC 1.4 geographic grid expected",
        )
        region = from_bounds(*bounds, src.transform).round_lengths().round_offsets()
        check(
            np.allclose(src.window_bounds(region), bounds, rtol=0, atol=1e-8),
            "JRC tile alignment",
        )
        cells = src.read(1, window=region)
    grid_w, grid_h = (
        round((bounds[2] - bounds[0]) * 4000),
        round((bounds[3] - bounds[1]) * 4000),
    )
    check(
        cells.shape == (grid_h, grid_w)
        and grid_h % dy == grid_w % dx == 0
        and cells.max() <= 100,
        f"Missing or invalid input for {name}",
    )
    cols, rows = grid_w // dx, grid_h // dy
    values = cells.reshape(rows, dy, cols, dx).mean(axis=(1, 3))
    bands = np.digitize(values, [0.0, 25.0, 50.0, 75.0])
    bands[values == 0] = 0
    encoded = [f"// {name} - {dx} by {dy} source cells per display sample."]
    for line in bands:
        packed = ""
        for value, same in itertools.groupby(line):
            length = len(list(same))
            while length:
                take = min(length, 255)
                packed += f"{value}{take:02X}"
                length -= take
        encoded.append(f'    "{packed}",')
    fields = ", ".join(str(num) for num in (cols, rows, *bounds))
    return fields, encoded


def lake_excerpts(tiles):
    lines = [
        "// Source: EC JRC/Google. Global Surface Water 1.4, 1984-2021.",
        "// Derived from occurrence tiles. Pekel et al. (2016), doi:10.1038/nature20584.",
        "// Rebuild with tools/audit_eastern_routes.py --lake-insets. Runs: palette, length in hex.",
    ]
    meta = []
    for i, spec in enumerate(CROPS):
        fields, encoded = lake_capture(spec, tiles[spec[-1]])
        lines.extend([f"static constexpr const char* raster{i}[] = {{", *encoded, "};"])
        meta.append("    {" + fields + f", raster{i}" + "},")
    lines.extend(["static constexpr ObservedWater rasters[] = {", *meta, "};"])
    return "\n".join(lines) + "\n"


def water_checks(routes, atlas, occurrence, worldcover):
    # The sample is tied to distance along a single drawn geometry. Counts show
    # overlaps with today's rasters, never kilometres of ancient inundation.
    import numpy as np
    import rasterio

    def samples(path, points):
        with rasterio.open(path) as ds:
            check(ds.crs.is_geographic, "Expected longitude/latitude coverage")
            for x, y in points:
                check(
                    ds.bounds.left <= x < ds.bounds.right
                    and ds.bounds.bottom < y <= ds.bounds.top,
                    "Wrong raster tile",
                )
            return np.array([item[0] for item in ds.sample(points, indexes=1)])

    line = np.asarray(routes["mes-narmalcha"].legs[0])
    diff = np.diff(line, axis=0)
    n = np.ceil(np.linalg.norm(diff, axis=1) * 112 / 0.2).astype(int)
    points = np.concatenate(
        [np.linspace(p, q, t, endpoint=False) for p, q, t in zip(line, line[1:], n)]
        + [line[-1:]]
    )
    grid = np.memmap(atlas, np.uint8, "r", shape=(7200, 14400))
    x = np.floor((180 + points[:, 0]) * 40).astype(int)
    y = np.floor((90 - points[:, 1]) * 40).astype(int)
    mask = grid[y, x] == 2
    n_cells = len(np.unique(np.column_stack((x[mask], y[mask])), axis=0))
    print(
        f"Hit toward Seleucia: {n_cells} inland-water cells before reservoir screening, {mask.sum()} sampled positions."
    )
    if not mask.any():
        return
    jrc = samples(occurrence, points[mask])
    esa = samples(worldcover, points[mask])
    print(
        f"JRC occurrence above zero {((jrc > 0) & (jrc <= 100)).sum()}, 50–100% {((jrc >= 50) & (jrc <= 100)).sum()}, no data {(jrc == 255).sum()}"
    )
    print(f"WorldCover open water {(esa == 80).sum()} of {len(esa)}")
    path = atlas.parent / "waterways" / "waterways.u8"
    if path.exists():
        screened = np.memmap(path, np.uint8, "r", shape=grid.shape)
        classes = Counter(map(int, screened[y[mask], x[mask]]))
        print(f"Reservoir-screened classes for the same samples: {dict(classes)}")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--source", type=Path, default=SOURCE)
    p.add_argument(
        "--compare-source", type=Path,
        help="Earlier eastern_routes.inc with the same stroke order and control points",
    )
    p.add_argument("--terrain", type=Path, help="ETOPO 2022 N45E045 15s surface tile")
    p.add_argument(
        "--water",
        nargs=3,
        type=Path,
        metavar=("EARTH", "JRC", "ESA"),
        help="Atlas earth.u8, JRC 40E 40N occurrence and WorldCover N33E042",
    )
    p.add_argument(
        "--surface-log", type=Path, help="Desktop --verify-transport checks.txt"
    )
    p.add_argument(
        "--southern-tile",
        type=Path,
        help="ETOPO 2022 15s N30E045, adds the southern approaches to --terrain",
    )
    for mode, verb in [("--lake-insets", "Regenerate"), ("--check-insets", "Check")]:
        p.add_argument(
            mode,
            nargs=4,
            type=Path,
            metavar=("40E_40N", "50E_30N", "30E_40N", "20E_40N"),
            help=f"{verb} src/road_water.inc using four JRC occurrence 1.4 tiles",
        )
    p.add_argument(
        "--anatolia",
        nargs=2,
        type=Path,
        metavar=("N45E030", "N45E015"),
        help="Add Anatolian ETOPO 15s relief and JRC sensitivity tests",
    )
    p.add_argument(
        "--archive",
        type=Path,
        help="Check the approaches to Melitene against road-network.tsv",
    )
    p.add_argument(
        "--inner-gaps", action="store_true",
        help="List disjoint forward pairs and exact spans, even if both far ends join other roads",
    )
    p.add_argument(
        "--review-gaps", action="store_true",
        help="Check every stroke pair in Mesopotamian and Iranian studies and screen facing neighbours",
    )
    p.add_argument(
        "--four-regions", action="store_true",
        help="Screen Asia Minor, the Caucasus, Egypt and Arabia, including Hellenistic approaches",
    )
    args = p.parse_args()
    if args.lake_insets:
        INSETS.write_text(
            lake_excerpts(args.lake_insets), encoding="ascii", newline="\n"
        )
    if args.check_insets:
        check(
            lake_excerpts(args.check_insets) == INSETS.read_text(encoding="ascii"),
            "Display excerpts disagree with JRC",
        )
        print(f"{len(CROPS)} modern insets verified")
    rows = read_routes(args.source)
    check_branches(rows)
    check_palmyra(rows)
    check_internal_links(rows)
    if args.review_gaps:
        review_gaps(rows)
    if args.four_regions:
        review_gaps(rows, four_regions=True)
    if args.inner_gaps:
        for km, key, i, spans in sorted(inner_gaps(rows), reverse=True):
            state = ", ".join(spans) or "no exact span"
            print(f"Inner pair {key}[{i}:{i + 1}] {km:.1f} km / {state}")
    contacts = contact_totals(rows)
    print(contacts)
    if args.compare_source:
        compare_branches(read_routes(args.compare_source), rows)
    if args.archive:
        road_archive(rows, args.archive)
        if args.four_regions:
            regional_archive(args.archive)
    water = args.check_insets or args.lake_insets
    if args.anatolia and not (args.terrain and water):
        p.error("--anatolia requires --terrain and --check-insets or --lake-insets")
    if args.terrain:
        terrain_checks(
            rows,
            args.terrain,
            args.southern_tile,
            water[1] if water else None,
            args.anatolia,
            water[2:] if water else None,
        )
    elif args.southern_tile:
        p.error("--southern-tile requires --terrain")
    if args.surface_log:
        counts = [s for s in args.surface_log.read_text(encoding="utf-8-sig").splitlines()
                  if s.startswith("Contacts ")]
        check(counts == [contacts, contacts], "Check both languages against the route archive")
        surface_log(rows, args.surface_log)
    if args.water:
        water_checks(rows, *args.water)


if __name__ == "__main__":
    main()
