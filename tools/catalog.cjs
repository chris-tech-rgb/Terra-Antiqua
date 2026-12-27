'use strict';

// Convert a trusted v1 web edition to the native viewer's external tables.
// No dependencies or network requests. See docs/catalog.md for the schema.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');

const HEADERS = {
  records: ['id', 'lon', 'lat', 'span', 'start', 'end', 'direct', 'region',
    'title', 'period', 'kind', 'text', 'location', 'source', 'url'],
  windows: ['id', 'start', 'end'],
  details: ['id', 'start', 'end', 'text']
};
const cjk = /[\p{Script=Han}\p{Script=Hiragana}\p{Script=Katakana}\p{Script=Hangul}\u3000-\u303f\uff00-\uffef]/u;
const inputs = ['data/local.js', 'data/proxies.js', 'data/names.js', 'catalog.js'];

function loadCatalog(root) {
  // Run only the four expected scripts in their original order, without the UI.
  // A vm context isolates globals. Treat the chosen scripts as trusted code.
  const context = vm.createContext(Object.create(null), {
    codeGeneration: {strings: false, wasm: false}
  });
  function run(source, filename) {
    return vm.runInContext(source, context, {filename, timeout: 15000});
  }
  run('globalThis.window = globalThis; window.records = []; window.innerWidth = 0;', 'init');
  for (const name of inputs) {
    const input = fs.realpathSync(path.join(root, name));
    assert.equal(path.relative(root, input).split(path.sep).join('/'), name);
    run(fs.readFileSync(input, 'utf8'), name);
  }
  // The web UI supplies these three labels after catalog initialisation.
  // Keep original dates, field translations, links, and per-row age conversion.
  return JSON.parse(run([
    "regionNames[zone(70,43)] = 'Central Asia';",
    "regionNames[zone(0,-80)] = 'Antarctica';",
    "regionNames[zone(0,75)] = 'Arctic';",
    "const catalogRows = records.map(r => {",
    "  const entry = {id:r.id, lon:r.lon, lat:r.lat, span:r.span, direct:r.direct,",
    "    start:r.start ?? 0, end:r.end ?? 0, type:r.type, key:r.key,",
    "    variants:r.versions, rows:r.rows, intervals:r.rangeRows, more:r.more};",
    "  for (zh of [false, true]) {",
    "    const d = explain(r);",
    "    entry[zh ? 'zh' : 'en'] = {title:d.name, period:d.period, kind:d.kind,",
    "      text:d.text, location:d.loc, source:d.source, url:d.url,",
    "      region:zh ? r.region : regionNames[r.region]};",
    "  }",
    "  return entry;",
    "});",
    "JSON.stringify({rows:catalogRows, tyre:maps.tyre.sources, regions:regionNames});"
  ].join('\n'), 'extract'));
}

function splitTyre(catalog) {
  const index = catalog.rows.findIndex(r => r.id === 'tyre');
  assert(index >= 0);
  const original = catalog.rows[index];
  const editions = ['brocard', 'marriner'].map(version => {
    const edition = structuredClone(original);
    if (version === 'marriner') edition.id = 'tyre-old';
    const ref = catalog.tyre.find(s => s.version === version);
    for (const lang of ['en', 'zh']) {
      const d = edition[lang];
      d.title += ' · ' + (version === 'brocard' ? 'Brocard 2024' : 'Marriner 2008');
      d.text = edition.variants[version][lang === 'en' ? 1 : 0] + ' ' + d.text;
      if (lang === 'zh') d.source = ref.attribution;
      else if (version === 'marriner') d.source = 'Marriner, Goiran & Morhange (2008), Fig. 18';
      d.url = ref.link;
    }
    return edition;
  });
  catalog.rows.splice(index, 1, ...editions);
}

function number(v) {
  assert(Number.isFinite(v));
  return String(v);
}

function cell(value, lang) {
  assert(value !== null && value !== undefined);
  let s = String(value).replace(/[\u0000-\u001f\u007f-\u009f\u2028\u2029]+/g, ' ').trim();
  if (lang !== 'zh') {
    s = s.replace(/\uff0b/g, '+');
    assert(!cjk.test(s), 'Unexpected non-English field in primary catalog');
  }
  assert(s && !s.includes('\ufffd'), 'Empty or damaged text field');
  return s;
}

function checkDate([start, end]) {
  assert(Number.isInteger(start) && Number.isInteger(end));
  assert(start && end && start <= end, 'Invalid BCE/CE interval');
}

function makeTable(schema, lang) {
  const lines = [HEADERS[schema].join('\t')];
  return {
    add(fields) {
      assert.equal(fields.length, HEADERS[schema].length);
      lines.push(fields.map(f => cell(f, lang)).join('\t'));
    },
    finish() { return lines.join('\n') + '\n'; }
  };
}

// A few stations fall through gaps in the original rectangular region lookup.
// These adjustments affect the browse filters only. Coordinates stay unchanged.
function fixGroups(catalog) {
  const labels = new Map(Object.entries(catalog.regions).map(([key, label]) => [label, key]));
  const byStation = {
    'West Asia': ['AnNafud', 'Palmyra'],
    'Europe': ['Krasnokamsk', 'Laksa', 'Osintsevo'],
    'East Asia': ['Qaidam', 'ChaerhanSaltLake', 'ZhangzangChaka', 'BanggeLake',
      'Gounongcuo', 'WulanwulaLake', 'ZabuyeLake', 'ZhacangCaka'],
    'Central Asia': ['AidingLake', 'BalikunLake', 'BeilikekuleLake', 'LopBasin'],
    'Southeast Asia': ['Liang Luar']
  };
  for (const [region, names] of Object.entries(byStation)) {
    for (const row of catalog.rows) {
      if (row.intervals && names.includes(row.en.title)) {
        row.en.region = region;
        row.zh.region = labels.get(region);
      }
    }
  }
}

// Use publication links when the original file host blocks direct downloads.
// Cite the authors for non-English or garbled titles in the source metadata.
function citations(catalog) {
  const alternate = new Map([
    ['bengal', 'https://doi.org/10.1016/S0037-0738(02)00185-9'],
    ['huanghe', 'https://doi.org/10.11821/xb199406008'],
    ['chad-ch62', 'https://pmc.ncbi.nlm.nih.gov/articles/PMC4507243/']
  ]);
  const authors = new Map([
    ['10.3406/rao.1995.1026', 'Billard et al. (1995)'],
    ['10.1016/S0367-2530(17)32221-1', 'Hahne (1992)'],
    ['10.5169/seals-593919', 'Rösch (1995)'],
    ['10.1023/A:1026088914129', 'Wick et al. (2003)'],
    ['10.1111/j.1502-3885.2007.00006.x', 'Bjune & Birks (2008)'],
    ['10.1007/BF02852857', 'Rybníčková et al. (1975)']
  ]);
  for (const row of catalog.rows) {
    if (alternate.has(row.id)) row.en.url = row.zh.url = alternate.get(row.id);
    if (row.type === 'hydro' && authors.has(row.more[2])) {
      row.en.source = row.zh.source = authors.get(row.more[2]) + ' · ' + row.key;
    }
  }
}

const english = {
  "bce": "{0} BCE",
  "ce": "{0} CE",
  "dated": "{0} BP (about {1})",
  "ageRange": "{0} to {1}",
  "bin": "{0}–{1} cal BP",
  "seaAge": "{0} (age range {1})",
  "seriesRange": "{0} samples, {1}–{2} BP",
  "singleAge": "{0} BP",
  "summary": "Dated examples",
  "overview": "Readings",
  "hydroKind": "Hydroclimate",
  "seaKind": "Relative sea level",
  "precipitation": "Precipitation",
  "rainfallAnomaly": "Precipitation anomaly",
  "isotope": "δ¹⁸O",
  "isotopeAnomaly": "δ¹⁸O anomaly",
  "proxyNames": {
    "pollen": "pollen",
    "TRW": "tree-ring width",
    "d18O": "δ¹⁸O",
    "macrofossils": "macrofossils",
    "dDwax": "leaf wax δD"
  },
  "unspecified": "The archive gives no reference level. This value may be a difference from a baseline.",
  "anomaly": "This is a difference from the study baseline.",
  "abs": "The archive reports an absolute value.",
  "hydroLimit": "These samples alone cannot locate a shoreline.",
  "hydroGaps": "Each date refers to a sample. The series has no interpolated values.",
  "hydrosingle": "A single sample cannot show a trend.",
  "hydroObs": "{0} · {1} {2} {3}. {4} {5}",
  "datumUnknown": "Reference level unspecified.",
  "datumAnomaly": "Difference from study baseline.",
  "datumAbs": "Site-specific estimate.",
  "lakeLevel": [
    "level unclassified",
    "relatively high",
    "intermediate level",
    "relatively low or dry"
  ],
  "lakeTrend": [
    "no trend reported",
    "rising",
    "stable",
    "falling"
  ],
  "lakeLimit": "The classifications apply to this basin over broad time intervals. They cannot show the water height or shoreline in any one year.",
  "lakeObs": "{0} · {1}, {2}.",
  "lakeDetail": "{0} Categories refer to this basin only. {1}",
  "pairObs": "{0} · local lake-level index {1}. This is a category on the basin’s own scale, without an elevation in metres. {2}",
  "pairPeriod": "{0} and {1} cal BP",
  "pairSummary": "Local lake-level indices were {0} at {1} cal BP and {2} at {3} cal BP.",
  "seaLimit": "Heights are relative to the local reference level. Each age range belongs to one indicator and cannot locate a coastline.",
  "seaSummary": "{0} · {1} m",
  "seaDetail": "{0} · {1}. Local relative sea level {2} m (reported range {3} to {4} m). {5} · #{6}",
  "seaRef": "Kopp et al. (2016) · NOAA/WDS",
  "seaRange": "{0} indicators centred on dates from {1} to {2}",
  "stop": ".",
  "separator": " · ",
  "periodBin": "{0} intervals, {1}–{2} cal BP"
};

function fill(pattern, ...items) {
  assert(typeof pattern === 'string' && pattern.length > 0, 'Missing catalog phrase');
  return pattern.replace(/\{(\d+)\}/g, (_, n) => {
    assert(items[n] !== undefined, 'Missing catalog argument');
    return items[n];
  });
}

function proxy(r, lang) {
  const d = {...r[lang]};
  const L = lang === 'en' ? english : translations;
  const date = y => fill(y < 0 ? L.bce : L.ce, Math.abs(y));
  const range = ([a, b]) => a === b ? date(a) : fill(L.ageRange, date(a), date(b));
  const dated = (age, year) => fill(L.dated, age, date(year));
  const all = r.rows.map((data, i) => ({data, interval: r.intervals[i]}));
  all.sort((a, b) => r.type === 'sea' ? a.data[0] - b.data[0] : b.data[0] - a.data[0]);
  const n = all.length;
  const last = n - 1;
  const signed = v => v > 0 ? '+' + number(v) : number(v);
  const sample = n <= 3 ? all : [all[0], all[Math.floor(last / 2)], all[last]];
  function examples(format) {
    return [n > sample.length ? L.summary : L.overview, ...sample.map(format)].join(L.separator) + L.stop;
  }

  if (lang === 'zh' && d.title !== r.en.title) d.title += ' (' + r.en.title + ')';

  if (r.type === 'hydro') {
    const [field, proxyName, , , datum] = r.more;
    const rain = field === 'precipitation';
    const variable = rain
      ? (datum === 'anom' ? L.rainfallAnomaly : L.precipitation)
      : (datum === 'anom' ? L.isotopeAnomaly : L.isotope);
    const unit = rain ? 'mm' : '‰';
    const qualifier = datum === 'abs' ? L.abs : datum === 'anom' ? L.anomaly : L.unspecified;
    const note = datum === 'abs' ? L.datumAbs : datum === 'anom' ? L.datumAnomaly : L.datumUnknown;
    assert(rain || field === 'd18O');
    assert(L.proxyNames[proxyName]);
    d.kind = L.hydroKind + L.separator + L.proxyNames[proxyName];
    d.period = n === 1 ? fill(L.singleAge, all[0].data[0])
      : fill(L.seriesRange, n, all[0].data[0], all[last].data[0]);
    const readings = examples(({data: [age, v]}) => age + ' BP ' + variable + ' ' + number(v) + ' ' + unit);
    d.text = [readings, qualifier, n > 1 ? L.hydroGaps : L.hydrosingle, L.hydroLimit].join(' ');
    for (const row of all) {
      const [age, value] = row.data;
      row.text = fill(L.hydroObs, dated(age, row.interval[0]), variable, number(value), unit, note, r.key);
    }
  } else if (r.type === 'paired') {
    assert.equal(n, 2);
    const [[past, a], [later, b]] = r.rows;
    d.period = fill(L.pairPeriod, past, later);
    d.text = fill(L.pairSummary, a, past, b, later) + ' ' + d.text;
    for (const row of all) {
      row.text = fill(L.pairObs, dated(row.data[0], row.interval[0]), row.data[1], d.source);
    }
  } else if (r.type === 'lakes') {
    const oldest = Math.max(...r.rows.map(x => x[0]));
    const youngest = Math.min(...r.rows.map(x => x[1]));
    d.period = n === 1 ? fill(L.bin, oldest, youngest) : fill(L.periodBin, n, oldest, youngest);
    const summary = [];
    for (const row of all) {
      const [old, young, level, trend] = row.data;
      const reading = fill(L.lakeObs, fill(L.bin, old, young), L.lakeLevel[level], L.lakeTrend[trend]);
      summary.push(reading);
      row.text = fill(L.lakeDetail, reading, d.source);
    }
    d.text = [...summary, L.lakeLimit].join(' ');
  } else if (r.type === 'sea') {
    const material = d.kind.replace('foramininifera', 'foraminifera');
    assert.equal(new Set(r.rows.map(x => x[6])).size, 1);
    d.kind = L.seaKind + L.separator + material;
    d.period = n === 1 ? fill(L.seaAge, date(all[0].data[0]), range(all[0].interval))
      : fill(L.seaRange, n, date(all[0].data[0]), date(all[last].data[0]));
    d.text = examples(({data}) => fill(L.seaSummary, date(data[0]), signed(data[3]))) + ' ' + L.seaLimit;
    d.source = [L.seaRef, ...new Set(all.map(x => x.data[7]))].join(L.separator);
    for (const row of all) {
      const [age, , , height, down, up, , ref, idx] = row.data;
      const when = fill(L.seaAge, date(age), range(row.interval));
      row.text = fill(L.seaDetail, when, material, signed(height), (height - down).toFixed(2),
        (height + up).toFixed(2), ref, idx);
    }
  } else throw Error('Unknown proxy type ' + r.type);
  return {d, all};
}

// Phalasarna ages and interpretations come from the studies linked below.
const crete = [
  {
    "id": "phalasarna",
    "lon": 23.567,
    "lat": 35.5,
    "span": 0.18,
    "start": 341,
    "end": 439,
    "direct": false,
    "url": "https://www.ancientportsantiques.com/wp-content/uploads/Documents/PLACES/Crete-Cyprus/Phalasarna-Pirazzoli1992.pdf#page=3",
    "en": {
      "title": "Phalasarna · raised shore marks",
      "period": "341–439 CE · uppermost shore mark",
      "kind": "Marine encrustations and radiocarbon",
      "location": "Phalasarna, western Crete. The paper gives the locality to the nearest arcminute.",
      "text": "Six former shore marks stand 5.9 to 6.6 m above present mean sea level. They belong to different times. The 1992 calibration places the emergence of the highest mark in 341–439 CE. The interval includes 365 CE but cannot establish whether the full rise occurred in one earthquake. These local heights cannot define a regional surface.",
      "source": "Pirazzoli et al. (1992), Table I and Fig. 1b"
    }
  },
  {
    "id": "crete-shaw",
    "lon": 23.66,
    "lat": 35.24,
    "span": 1.5,
    "start": 365,
    "end": 365,
    "direct": false,
    "url": "https://doi.org/10.1038/ngeo151",
    "en": {
      "title": "Western Crete · single uplift model",
      "period": "365 CE · proposed event",
      "kind": "Coastal fossils and fault modelling",
      "location": "Paleochora coast, rounded from site Pa in Ott et al. (2021). The positions of Shaw’s individual samples are unresolved here.",
      "text": "Shaw and colleagues trace a raised shoreline from Phalasarna to southern Crete. Their table places it at 6.6 m at Phalasarna and 9 m at Paleochora. They link the pattern and coral dates to one earthquake on a reverse fault in 365 CE. The dates also allow other timings. Ott and colleagues test a sequence of shocks instead.",
      "source": "Shaw et al. (2008), Fig. 1 and Table 1, PHA 1–3 and PAL 8"
    }
  },
  {
    "id": "phalasarna-ott",
    "lon": 23.57041,
    "lat": 35.51433,
    "span": 0.18,
    "start": 66,
    "end": 365,
    "direct": true,
    "url": "https://doi.org/10.1029/2020AV000315",
    "en": {
      "title": "Phalasarna · staged uplift model",
      "period": "66 CE and 365 CE · proposed events",
      "kind": "Dated marine fossils and fault modelling",
      "location": "Phalasarna, western Crete. Eight samples share the published position of transect Ph.",
      "text": "A former shoreline stands 6.6 m above the sea here. Ott and colleagues combine coral and vermetid dates with sediment changes in the nearby basin. They model at least two offshore normal-fault earthquakes, possibly in 66 and 365 CE, with further uplift after rupture. The fossil dates alone cannot distinguish this sequence from Shaw’s single event.",
      "source": "Ott et al. (2021), Table 1, transect Ph, Figs. 2–4",
      "observations": [
        "66 CE · A shift from marine to terrestrial sediments in the nearby basin suggests possible early uplift. This is the first event tested by Ott et al. (2021).",
        "365 CE · Ott et al. (2021) model a second rupture and subsequent deformation. Their dates cannot isolate how much uplift occurred in this year."
      ]
    }
  }
];

function addCrete(catalog, phrases) {
  const example = catalog.rows.find(r => r.id === 'miletus');
  for (const row of crete) {
    row.en.region = example.en.region;
    row.en.url = row.url;
    if (phrases) row.zh = {...phrases.crete[row.id], region: example.zh.region, url: row.url};
    catalog.rows.push(row);
  }
}

function render(catalog, lang) {
  const records = makeTable('records', lang);
  const windows = makeTable('windows', lang);
  const details = makeTable('details', lang);
  const counts = {sites: 0, proxy: 0, cores: 0, readings: 0, modelDates: 0};
  const seen = new Set();
  for (const r of catalog.rows) {
    const {id, lon, lat, span, start, end, direct} = r;
    assert(!seen.has(id) && /^[\w-]+$/.test(id), 'Invalid or duplicate identifier ' + id);
    seen.add(id);
    assert(Math.abs(lon) <= 180 && Math.abs(lat) <= 90 && span > 0);
    assert.equal(typeof direct, 'boolean');
    if (r.type === 'core') {
      assert(start === 0 && end === 0);
      counts.cores++;
    } else checkDate([start, end]);

    let d = r[lang];
    if (r.intervals) {
      assert.equal(r.rows.length, r.intervals.length);
      assert.equal(start, Math.min(...r.intervals.map(v => v[0])));
      assert.equal(end, Math.max(...r.intervals.map(v => v[1])));
      counts.proxy++;
      const record = proxy(r, lang);
      d = record.d;
      for (const {interval, text} of record.all) {
        checkDate(interval);
        windows.add([id, ...interval]);
        details.add([id, ...interval, text]);
        counts.readings++;
      }
    } else if (r.type !== 'core') {
      counts.sites++;
      if (d.observations) {
        // Two candidate shocks, with no inference about the intervening years.
        assert.equal(d.observations.length, 2);
        [start, end].forEach((year, i) => {
          windows.add([id, year, year]);
          details.add([id, year, year, d.observations[i]]);
          counts.modelDates++;
        });
      }
    }
    const url = new URL(d.url);
    assert.equal(url.protocol, 'https:');
    records.add([id, number(lon), number(lat), number(span), start, end, direct ? 1 : 0, d.region,
      d.title, d.period, d.kind, d.text, d.location, d.source, url.href]);
  }
  return {records: records.finish(), windows: windows.finish(), details: details.finish(), counts};
}

function save(dir, filename, data) {
  const target = path.join(dir, filename);
  const temp = target + '.' + process.pid + '.tmp';
  fs.writeFileSync(temp, data, {encoding: 'utf8', flag: 'wx'});
  try {
    fs.renameSync(temp, target);
  } finally {
    fs.rmSync(temp, {force: true});
  }
}


// Published data extracts under CC BY. See docs/catalog.md for credits, units,
// age fields, selections and the meaning of the elevation columns.
const samples = {
  dead: [
    ["Zeelim","1.640","0.095","-404.0"],
    ["David","2.040","0.095","-394.0"],
    ["Nahal-Darga","2.310","0.164","-395.0"],
    ["Zeelim","2.370","0.000","-406.0"],
    ["Zeelim","2.470","0.135","-407.0"],
    ["Zeelim","2.750","0.060","-408.0"],
    ["Nahal-Darga","2.770","0.259","-402.0"],
    ["Zeelim","2.900","0.085","-408.0"]
  ],
  dali: [
    ["DaliLake_R9","43.4380","116.7440","R9","0.50","2.3","0.2","1.8","0.1","1.8","0.1"],
    ["DaliLake_R10","43.4340","116.7470","R10","0.60","1.8","0.1","1.5","0.1","1.6","0.1"],
    ["DaliLake_R12","43.4320","116.7450","R12","0.60","2.0","0.2","1.5","0.1","1.6","0.1"]
  ],
  ridges: [
    ["DaliLake_R9","43.4380","116.7440","R9","1242.1"],
    ["DaliLake_R10","43.4340","116.7470","R10","1240.1"],
    ["DaliLake_R12","43.4320","116.7450","R12","1238.2"]
  ],
  tibet: [
    ["UIC3498",31.37958,86.63845,4584,"2.100","0.250"],
    ["UIC3518",30.29105,86.47455,4722,"1.680","0.100"]
  ],
  corals: [
    ["BOB-52","-16.44108","-151.76182","0.270","0.57","2.87","0.04"],
    ["BOB-214","","","0.250","0.55","2.90","0.04"],
    ["BOB-70","-16.54452","-151.70220","0.070","#0.27","1.47","0.03"],
    ["BOB-71","-16.54452","-151.70225","0.120","#0.32","1.60","0.03"],
    ["BOB-76","-16.54413","-151.70087","0.220","#0.42","1.93","0.03"],
    ["BOB-87","-16.54418","-151.69952","0.390","#0.59","2.52","0.02"],
    ["BOB-92","-16.54440","-151.69898","0.380","#0.58","2.76","0.06"],
    ["BOB-101","-16.54430","-151.69913","0.370","#0.57","2.50","0.05"],
    ["BOB-102","-16.54435","-151.69907","0.340","#0.54","2.70","0.07"],
    ["BOB-106","-16.54438","-151.69915","0.250","#0.45","2.73","0.04"],
    ["BOB-109","-16.54440","-151.69913","0.370","#0.57","2.53","0.03"],
    ["BOB-110","-16.54455","-151.69905","0.350","#0.55","2.43","0.04"],
    ["BOB-239","-16.46412","-151.71372","0.530","0.57","2.72","0.04"],
    ["BOB-240","-16.46408","-151.71375","0.510","0.55","2.82","0.04"],
    ["TIK-68","-15.03150","-148.28378","0.040","0.23","1.66","0.04"],
    ["TIK-71","-15.03133","-148.28478","0.100","0.29","1.92","0.03"]
  ]
};
const observations = {
  "age": "{0} ± {1} {2}",
  "noError": "{0} ka BP · reported age error 0.000",
  "deadTitle": "Dead Sea · {0} · {1} BP",
  "deadLoc": "Published site coordinate for {0}. Several readings can share a position.",
  "deadKind": [
    "Shore deposit and radiocarbon",
    "Beach sediment and radiocarbon"
  ],
  "deadText": "The deposit indicates a local lake level of {0} m relative to sea level. This is one estimate, with the same value after the study’s subsidence correction. The compilation derives age uncertainty from the nearest dated organic matter in the section.{1} No shoreline is drawn between sites.",
  "deadCaution": " A zero in the error column does not establish an exact year.",
  "daliTitle": "Lake Dali · ridge {0}",
  "daliKind": "Beach ridge · luminescence dating",
  "daliLoc": "Inner Mongolia. OSL sample {0}, {1} m below the surface.",
  "daliText": "Ridge elevation {0} m above sea level. The age uses the sediment’s measured water content. Assuming dry and saturated sediment gives {1} and {2} respectively. The archive reports elapsed ages, so dates on the timeline are approximate. A crest can stand above the water that formed it.",
  "tangra": [
    "Tangra Yumco",
    "Xuru Co"
  ],
  "tibetLoc": "Southern Tibetan Plateau · sample {0}",
  "tibetKind": "Lake sediment · luminescence dating",
  "tibetText": "Sample {0} lies at {1} m above sea level. Its relation to carbonate beds suggests the lake was rising past this point. The elevation describes the sampled deposit. It cannot establish the size of the rise or the position of the entire shore.",
  "chadTitle": "Lake Chad · {0}",
  "chadLoc": "Ngelewa Ridge, southern basin. Sand sampled at {0} m depth.",
  "chadKind": "Beach sand · luminescence dating",
  "chadText": "The study lists a site elevation of {0} m above sea level. {1} This date records a former margin of the southern basin. It cannot establish that the lake stayed high, or determine the level of the northern basin.",
  "chadFeatures": [
    "The borehole sampled a sandspit.",
    "The borehole sampled a beach ridge."
  ],
  "taupo": "Lake Taupō · blocked outlet",
  "taupoTime": "222–242 CE · eruption only",
  "taupoLoc": "Lake-wide marker on North Island, New Zealand.",
  "taupoKind": "Volcanic deposits and an elevated shoreline",
  "taupoText": "Eruptive deposits blocked the Waikato outlet. As the lake refilled, its surface rose roughly 34 m above the modern level before the barrier breached and water drained away. The dated interval applies to the eruption. The peak level and breach cannot be assigned to a particular year.",
  "bora": "Bora Bora",
  "tikehau": "Tikehau",
  "coralKind": "Porites microatoll · uranium-series dating",
  "coralSite": "In-place fossil coral at the published sample coordinates.",
  "coralRegion": "No sample coordinates listed. The archive’s Bora Bora reference position is shown.",
  "coralText": "Coral elevation {0} ± 0.14 m in the local NGPF datum. {1} Neither elevation reflects a correction for uplift or subsidence. This evidence is local to the reef.",
  "coralDiff": [
    "Difference from comparable modern microatolls {0} ± 0.02 m.",
    "Estimated difference from comparable modern microatolls {0} ± 0.10 m."
  ],
  "deadNames": [
    "Zeelim",
    "David",
    "Nahal Darga"
  ]
};

function addObservations(catalog, translations, saharaPath) {
  const regions = new Map(Object.entries(catalog.regions).map(([key, label]) => [label, key]));
  function addSite(id, region, lon, lat, span, direct, interval, url, source, localized) {
    const [start, end] = interval;
    const entry = {id, lon, lat, span, direct, start, end};
    for (const lang of translations ? ['en','zh'] : ['en']) {
      const [title, period, kind, location, text] = localized(lang === 'en' ? observations : translations.observations);
      entry[lang] = {title, period, kind, location, text, source, url,
        region: lang === 'en' ? region : regions.get(region)};
    }
    catalog.rows.push(entry);
  }
  const event = year => year <= 0 ? year - 1 : year;
  const ageInterval = (ka, error, epoch = 1950) => {
    const age = Math.round(1000 * ka), radius = Math.round(1000 * error);
    return [event(epoch - age - radius), event(epoch - age + radius)];
  };
  const pangaea = value => 'https://doi.org/10.1594/PANGAEA.' + value;
  const deadSites = {
    'Zeelim': [0,35.40833,31.34167],
    'David': [1,35.4,31.46667],
    'Nahal-Darga': [2,35.4,31.575]
  };
  for (const [site, age, error, elevation] of samples.dead) {
    const [i, lon, lat] = deadSites[site];
    const ref = i === 2 ? 'Bartov et al. (2007)' : 'Bookman et al. (2004)';
    const key = Math.round(1000 * age);
    addSite('dead-' + site.toLowerCase() + '-' + key, 'West Asia', lon, lat, 0.74, true,
      ageInterval(age, error), pangaea(964546),
      'Guillerm et al. (2024), PANGAEA.964546 · ' + ref + ' · ' + site,
      L => [fill(L.deadTitle, L.deadNames[i], key),
        +error === 0 ? fill(L.noError, age) : fill(L.age, age, error, 'ka BP'),
        L.deadKind[Number(i === 2)], fill(L.deadLoc, L.deadNames[i]),
        fill(L.deadText, elevation, +error === 0 ? L.deadCaution : '')]);
  }
  const elevations = new Map(samples.ridges.map(r => [r[0], r]));
  for (const data of samples.dali) {
    const [key,lat,lon,name,depth,wet,wetError,dry,dryError,age,error] = data;
    const ridge = elevations.get(key);
    assert.deepEqual(data.slice(0,4), ridge.slice(0,4));
    addSite('dali-' + name.toLowerCase(), 'East Asia', +lon, +lat, 0.38, true,
      ageInterval(age, error, 2000), pangaea(905825),
      'Han (2019), PANGAEA.905824 and .905823 · ' + key + ' · Jiang et al. (2020)',
      L => [fill(L.daliTitle, name), fill(L.age, age, error, 'ka'), L.daliKind,
        fill(L.daliLoc, name, depth), fill(L.daliText, ridge[4],
          fill(L.age, dry, dryError, 'ka'), fill(L.age, wet, wetError, 'ka'))]);
  }
  for (const [key,lat,lon,elevation,age,error] of samples.tibet) {
    addSite('tibet-' + key.toLowerCase(), 'East Asia', lon, lat, 1.7, true,
      ageInterval(age, error), pangaea(869941), 'Ahlborn et al. (2016), PANGAEA.869941 · ' + key,
      L => [L.tangra[Number(key === 'UIC3518')] + ' · ' + key, fill(L.age, age, error, 'ka BP'),
        L.tibetKind, fill(L.tibetLoc, key), fill(L.tibetText, key, elevation)]);
  }
  for (const [key,lat,lon,h,diff,age,error] of samples.corals) {
    const direct = Boolean(lon && lat);
    const bora = key.startsWith('BOB-');
    assert(direct || key === 'BOB-214');
    assert(!h.includes('#'));
    addSite('coral-' + key.toLowerCase(), 'Oceania', direct ? +lon : -151.7298,
      direct ? +lat : -16.479, 0.26, direct, ageInterval(age, error), pangaea(883844),
      'Hallmann et al. (2017), PANGAEA.883844 · Table S1 · ' + key,
      L => [(bora ? L.bora : L.tikehau) + ' · ' + key, fill(L.age, age, error, 'ka BP'),
        L.coralKind, direct ? L.coralSite : L.coralRegion,
        fill(L.coralText, h, fill(L.coralDiff[Number(diff.startsWith('#'))], diff.replace('#','')))]);
  }
  for (const [key,lat,lon,age,depth,height] of [
    ['NG32',13.079361,13.611917,'3.0','1.75',295],
    ['NG29',13.000722,13.64875,'2.8','2.25',294]
  ]) {
    addSite('chad-' + key.toLowerCase(), 'Africa', lon, lat, 1.4, true, ageInterval(age, 0.2, 2000),
      'https://pmc.ncbi.nlm.nih.gov/articles/PMC4507243/',
      'Armitage et al. (2015), supplement, Table S1 and p. 22 · ' + key,
      L => [fill(L.chadTitle, key), fill(L.age, age, '0.2', 'ka'), L.chadKind, fill(L.chadLoc, depth),
        fill(L.chadText, height, L.chadFeatures[Number(key === 'NG32')])]);
  }
  addSite('taupo', 'Oceania', 175.917, -38.783, 1.2, false, [222,242],
    'https://doi.org/10.1080/00288300709509826',
    'Manville et al. (2007), Fig. 6 · Piva et al. (2023), doi:10.1038/s41598-023-42602-3',
    L => [L.taupo, L.taupoTime, L.taupoKind, L.taupoLoc, L.taupoText]);

  if (saharaPath) {
    // This optional NOAA archive uses fixed-width, Latin-1 text. Retain only
    // records whose full calibrated range falls in 2950 to 1500 years BP.
    const contents = fs.readFileSync(saharaPath,'latin1');
    assert(contents.startsWith('Sahara-Sahel Holocene Paleohydrological Database'));
    const classes = {L:'lake conditions', P:'marshland', LY:'a playa', A:'arid conditions', F:'a river terrace'};
    const methods = {C14:'radiocarbon', 'C14 AMS':'AMS radiocarbon', TL:'thermoluminescence',
      OSL:'optically stimulated luminescence'};
    const exclude = new Set(['Hv6923','Hv7373','Hv2876','Hv3762','AA17651']);
    for (const line of contents.split(/\r?\n/)) {
      const status = line.slice(210).trim();
      if (!Object.hasOwn(classes,status)) continue;
      const young = +line.slice(191,201).trim(), old = +line.slice(201,210).trim();
      if (!(young >= 1500 && old <= 2950 && old >= young)) continue;
      const site = line.slice(0,30).trim(), lat = +line.slice(30,38), lon = +line.slice(38,48);
      const material = line.slice(108,143).trim(), method = line.slice(158,173).trim();
      const lab = line.slice(173,191).trim();
      if (exclude.has(lab) || site === 'Serir Tibesti') continue;
      const id = 'sahel-' + site.normalize('NFD').replace(/\p{M}/gu,'').toLowerCase()
        .replace(/[^a-z0-9]+/g,'-') + '-' + old;
      const reference = 'Lézine et al. (2011), NOAA/WDS 2011-112' + (lab ? ' · ' + lab : '');
      const item = material === 'charcoal, plant remains, total orga' ? 'charcoal and plant remains' : material;
      addSite(id, 'Africa', lon, lat, 3.4, false,
        [event(1950 - old),event(1950 - young)], 'https://doi.org/10.25921/qg69-f575', reference,
        L => {
          const title = site + ' · ' + (lab || old + ' BP');
          const period = old + '–' + young + ' cal BP';
          if (L === observations) return [title, period, classes[status] + ' · ' + methods[method],
            'Published locality at ' + site + '. The site coordinates are approximate.',
            'The archive classifies this sample (' + item + ') as evidence of ' + classes[status]
            + '. The age interval applies to the dated material. It cannot determine how long these conditions lasted or trace a river or shoreline.'];
          return [title,period,L.saharaCodes[status] + ' · ' + L.saharaMethods[method],
            fill(L.saharaLoc,site),fill(L.saharaObs, L.saharaMaterials[material], L.saharaCodes[status],
              L.saharaMethods[method])];
        });
    }
  }
}


// Standalone English catalog. Read only the documented public indexes.
function publicCatalog(destination) {
  const directory = path.resolve(__dirname, '..', 'docs');
  function readIndex(name) {
    const [header, ...lines] = fs.readFileSync(path.join(directory, name), 'utf8')
      .trimEnd().split(/\r?\n/).map(line => line.split('\t'));
    const items = new Map();
    for (const fields of lines) {
      assert.equal(fields.length, header.length);
      assert(!items.has(fields[0]));
      items.set(fields[0], Object.fromEntries(header.map((key,i) => [key, fields[i]])));
    }
    return items;
  }
  const evidence = readIndex('evidence.tsv');
  const anchors = readIndex('locations.tsv');
  const catalog = {rows:[],regions:{}};
  for (const [id, anchor] of anchors) {
    const citation = evidence.get(id);
    assert(citation);
    catalog.rows.push({id, lon:+anchor.lon, lat:+anchor.lat, span:+anchor.span,
      start:+anchor.start, end:+anchor.end, direct:false,
      en:{...citation,text:anchor.note,location:'Approximate regional marker. Refer to the publication for individual sample locations.'}});
  }
  addCrete(catalog, null);
  addObservations(catalog, null);
  for (const row of catalog.rows) {
    const entry = evidence.get(row.id);
    assert(entry && entry.url === row.en.url);
  }
  const tables = render(catalog,'en');
  fs.mkdirSync(destination, {recursive:true});
  const out = fs.realpathSync(destination);
  const relative = path.relative(path.resolve(__dirname, '..'), out);
  assert(path.isAbsolute(relative) || relative.startsWith('..' + path.sep),
    'Use a separate external data directory');
  assert(!fs.existsSync(path.join(out, 'records.zh.tsv')),
    'Choose a separate data folder to keep the full localized edition intact');
  for (const name of ['records','details','windows']) save(out, name + '.tsv', tables[name]);
  console.log({entries:catalog.rows.length, ...tables.counts, languages:'en'});
}

if (process.argv[2] === '--public') {
  assert.equal(process.argv.length,4,'Usage: node tools/catalog.cjs --public DATA_DIRECTORY');
  publicCatalog(process.argv[3]);
  process.exit(0);
}

const [source, target, dictionary, saharaPath] = process.argv.slice(2);
if (!source || !target || process.argv.length > 6) {
  console.error('Usage: node tools/catalog.cjs WEB_EDITION DATA_DIRECTORY [ZH_PHRASES_JSON] [SAHARA_TXT]');
  process.exit(2);
}
const root = fs.realpathSync(source);
fs.mkdirSync(target, {recursive: true});
const out = fs.realpathSync(target);
for (const input of [root, path.resolve(__dirname, '..')]) {
  const relative = path.relative(input, out);
  assert(path.isAbsolute(relative) || relative.startsWith('..' + path.sep),
    'Use a separate external data directory');
}
const catalog = loadCatalog(root);
const translations = dictionary ? JSON.parse(fs.readFileSync(dictionary, 'utf8').replace(/^\uFEFF/, '')) : null;
fixGroups(catalog);
citations(catalog);
splitTyre(catalog);
addCrete(catalog, translations);
addObservations(catalog, translations, saharaPath);
const en = render(catalog, 'en');
const zh = translations && render(catalog, 'zh');
if (zh) assert.equal(en.windows, zh.windows);
save(out, 'records.tsv', en.records);
save(out, 'details.tsv', en.details);
save(out, 'windows.tsv', en.windows);
if (zh) {
  save(out, 'records.zh.tsv', zh.records);
  save(out, 'details.zh.tsv', zh.details);
}
console.log({entries: catalog.rows.length, ...en.counts, languages: zh ? 'en + zh' : 'en'});
