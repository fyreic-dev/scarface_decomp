// The script of index.html, kept in its own file so the site's Content-Security-Policy can refuse inline scripts.
(function () {
  'use strict';

  // Where the numbers come from, in order:
  //   1. data/ next to this page, if there is one (local tests and `python -m http.server`; the live site has none);
  //   2. the repository itself on raw.githubusercontent.com: the live site reads its numbers from GitHub
  //      (tools/pages_build.sh deploys only the site, see docs/README.md).
  // The chart of matches over time reads functions.json (made by portal/tools/registry_outputs.py) beside this page
  // if it is there, or else from the repository's docs/ folder, as the live site does. The code itself is only on GitHub. On a *.github.io address the repository is taken from the
  // address. For local testing only, ?data=<base url> is honoured on localhost and replaces all of them.
  var CFG = (function () {
    var owner = 'scarface-decomp', repo = 'scarface_decomp', branch = 'main';
    var host = location.hostname;
    if (/\.github\.io$/i.test(host)) {
      owner = host.split('.')[0];
      var seg = location.pathname.split('/').filter(Boolean)[0];
      if (seg) repo = seg;
    }
    var raw = 'https://raw.githubusercontent.com/' + owner + '/' + repo + '/' + branch + '/';
    var sources = ['data/', raw + 'reports/'], site = ['', raw + 'docs/'];
    // On the live site the data is read from GitHub only: Cloudflare's network can keep an old copy of a file the
    // site no longer deploys for days, and a page reading that would show stale numbers.
    if (!/^(localhost|127\.0\.0\.1|\[::1\]|)$/.test(location.hostname)) { sources = [raw + 'reports/']; site = [raw + 'docs/']; }
    var q = new URLSearchParams(location.search).get('data');
    if (host === 'localhost' && q) sources = site = [q.replace(/\/?$/, '/')];
    return { owner: owner, repo: repo, branch: branch, sources: sources, site: site, repoUrl: 'https://github.com/' + owner + '/' + repo };
  })();

  var $ = function (id) { return document.getElementById(id); };
  var fmt = function (n) { return Number(n || 0).toLocaleString('en-US'); };
  var pct = function (a, b) { return b > 0 ? (a / b) * 100 : 0; };
  var fmtPct = function (p) { return p === 0 ? '0' : p >= 10 ? p.toFixed(1) : p.toFixed(2); };
  var BIN_LABEL = { pc: 'PC', xb: 'Xbox', proto: 'Proto', ps2: 'PS2' };
  // The PS2 program's code overlays (ps2pause, ps2exotics, ...) count as the PS2 version.
  var PS2_BINS = ['ps2', 'ps2pause', 'ps2exotics', 'ps2modals', 'ps2modals1', 'ps2modals2', 'ps2games'];
  PS2_BINS.forEach(function (b) { if (!BIN_LABEL[b]) BIN_LABEL[b] = 'PS2'; });

  function applyRepoLinks() {
    document.querySelectorAll('a[data-repo-link]').forEach(function (a) {
      a.href = CFG.repoUrl + (a.getAttribute('data-repo-link') || '');
    });
    document.querySelectorAll('[data-repo-text="clone"]').forEach(function (el) { el.textContent = CFG.repoUrl + '.git'; });
  }

  function fetchJson(url) {
    return fetch(url, { cache: 'no-cache' }).then(function (r) {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      return r.text();
    }).then(function (text) {
      return JSON.parse(text);      // an HTML fallback page (single-page-app routing) fails here
    });
  }

  // Try each source in turn.
  var activeSource = null;
  function getJson(name, sources) {
    var list = sources || CFG.sources;
    var i = 0;
    function next(err) {
      if (i >= list.length) return Promise.reject(err || new Error(name + ' not found'));
      var base = list[i++];
      return fetchJson(base + name).then(function (data) { if (!sources) activeSource = base; return data; }, next);
    }
    return next();
  }

  function setBar(id, p) {
    var el = $(id);
    if (el) el.style.width = Math.max(0, Math.min(100, p)).toFixed(2) + '%';
  }

  // ------------------------------------------------------------------ progress
  // ------------------------------------------------------------------ matched over time
  // Drawn from the registry itself: every match carries the time it was verified, so the line for a day is
  // how many of today's matches had been verified by its end. Lines: the PC game (the main target, the
  // headline colour), the Xbox game, the PS2 and the prototype, each only once it has a match. Colours are fixed per line.
  var HISTORY_LINES = [
    { id: 'pc', label: 'PC', bins: ['pc'], color: 'var(--s-released)' },
    { id: 'xb', label: 'Xbox', bins: ['xb'], color: 'var(--s-xb)' },
    { id: 'ps2', label: 'PS2', bins: PS2_BINS, color: 'var(--s-ps2)' },
    { id: 'proto', label: 'Xbox prototype', bins: ['proto'], color: 'var(--s-proto)' }
  ];
  var MONTHS = ['Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec'];
  function dayOf(stamp) {
    var m = /^(\d{4})-(\d\d)-(\d\d)/.exec(stamp || '');
    return m ? Date.UTC(+m[1], +m[2] - 1, +m[3]) / 86400000 : null;
  }
  function dayLabel(day, withYear) {
    var d = new Date(day * 86400000);
    return d.getUTCDate() + ' ' + MONTHS[d.getUTCMonth()] + (withYear ? ' ' + d.getUTCFullYear() : '');
  }
  // The top of the scale: four equal steps of a whole, round number (1, 2, 5, 10, 20, 25, 50, ...).
  function niceStep(top) {
    var raw = Math.max(1, top / 4), p = Math.pow(10, Math.floor(Math.log10(raw))), f = raw / p;
    return Math.max(1, (f <= 1 ? 1 : f <= 2 ? 2 : f <= 2.5 ? 2.5 : f <= 5 ? 5 : 10) * p);
  }
  function historySeries(reg) {
    var entries = Object.values((reg && reg.entries) || {});
    var start = dayOf(reg && reg.reset && reg.reset.date);
    var days = entries.map(function (e) { return dayOf(e.verified_at || e.reverified_at); }).filter(function (d) { return d !== null; });
    var today = Math.floor(Date.now() / 86400000);
    if (start === null) start = days.length ? Math.min.apply(null, days) : today;
    var end = Math.max(today, days.length ? Math.max.apply(null, days) : start, start);
    var lines = HISTORY_LINES.map(function (l) {
      var perDay = {}, total = 0;
      entries.forEach(function (e) {
        if (l.bins.indexOf(e.bin) < 0) return;
        var d = dayOf(e.verified_at || e.reverified_at);
        d = d === null ? start : Math.max(d, start);
        perDay[d] = (perDay[d] || 0) + 1;
        total++;
      });
      var run = 0, values = [];
      for (var d = start; d <= end; d++) { run += perDay[d] || 0; values.push(run); }
      return { line: l, values: values, total: total };
    }).filter(function (s) { return s.total > 0; });
    return { start: start, end: end, lines: lines };
  }

  function svgEl(name, attrs, parent) {
    var e = document.createElementNS('http://www.w3.org/2000/svg', name);
    Object.keys(attrs || {}).forEach(function (k) { e.setAttribute(k, attrs[k]); });
    if (parent) parent.appendChild(e);
    return e;
  }

  var historyReg = null, historyWidth = 0;
  window.addEventListener('resize', function () {
    var w = $('history-plot') && $('history-plot').clientWidth;
    if (historyReg && w && Math.abs(w - historyWidth) > 8) renderHistory(historyReg);
  });

  function renderHistory(reg) {
    historyReg = reg;
    var h = historySeries(reg);
    if (!h.lines.length) return;                       // the chart starts with the first match
    $('history').hidden = false;
    historyWidth = $('history-plot').clientWidth;
    var n = h.end - h.start + 1;
    var multi = h.lines.length > 1;
    $('history-sub').textContent = (multi ? 'Functions matched in each version' : 'Functions matched in the ' + h.lines[0].line.label + ' game') +
      ', counted from the day each was verified, since the checks started again from scratch on ' + dayLabel(h.start, true) + '.';

    // the legend: only when there are two or more lines (one line is named by the text above)
    var legend = $('history-legend');
    legend.textContent = '';
    legend.hidden = !multi;
    h.lines.forEach(function (s) {
      var li = document.createElement('li');
      var key = document.createElement('span');
      key.className = 'h-key';
      key.style.background = s.line.color;
      li.appendChild(key);
      li.appendChild(document.createTextNode(s.line.label));
      legend.appendChild(li);
    });

    // drawn at the size it is shown, so the text stays readable on a phone (redrawn when that changes)
    var svg = $('history-svg');
    var W = Math.max(300, Math.round($('history-plot').clientWidth || 1040));
    var narrow = W < 640;
    var H = narrow ? 240 : 300, M = { t: 14, r: narrow ? 74 : 150, b: 34, l: narrow ? 40 : 52 };
    svg.setAttribute('viewBox', '0 0 ' + W + ' ' + H);
    svg.setAttribute('width', W);
    svg.setAttribute('height', H);
    svg.textContent = '';
    var top = Math.max.apply(null, h.lines.map(function (s) { return s.values[s.values.length - 1]; }));
    var ystep = niceStep(top), ymax = ystep * 4;
    var x = function (i) { return M.l + (n > 1 ? i * (W - M.l - M.r) / (n - 1) : (W - M.l - M.r) / 2); };
    var y = function (v) { return H - M.b - v / ymax * (H - M.t - M.b); };

    // recessive grid: hairlines, four steps, clean numbers
    for (var k = 0; k <= 4; k++) {
      var val = ystep * k;
      svgEl('line', { x1: M.l, x2: W - M.r, y1: y(val), y2: y(val), stroke: k ? 'var(--grid)' : 'var(--axis)', 'stroke-width': 1 }, svg);
      var t = svgEl('text', { x: M.l - 10, y: y(val) + 4, 'text-anchor': 'end', class: 'tick' }, svg);
      t.textContent = val >= 10000 ? fmt(val / 1000) + 'K' : fmt(val);
    }
    // dates along the bottom: about five, never crowded
    var step = Math.max(1, Math.ceil((n - 1) / (narrow ? 3 : 5)));
    for (var i = 0; i < n; i += step) {
      var dt = svgEl('text', { x: x(i), y: H - 10, 'text-anchor': n === 1 ? 'middle' : i === 0 ? 'start' : 'middle', class: 'tick' }, svg);
      dt.textContent = dayLabel(h.start + i, i === 0);
    }
    if ((n - 1) % step !== 0 && n > 1) {
      var last = svgEl('text', { x: x(n - 1), y: H - 10, 'text-anchor': 'end', class: 'tick' }, svg);
      last.textContent = dayLabel(h.end, false);
    }

    // the lines (2px, round), then an end dot with a surface ring and a direct label
    var ends = [];
    h.lines.forEach(function (s) {
      var d = s.values.map(function (v, i) { return (i ? 'L' : 'M') + x(i).toFixed(1) + ' ' + y(v).toFixed(1); }).join(' ');
      if (n > 1) svgEl('path', { d: d, fill: 'none', stroke: s.line.color, 'stroke-width': 2, 'stroke-linejoin': 'round', 'stroke-linecap': 'round' }, svg);
      var v = s.values[n - 1];
      svgEl('circle', { cx: x(n - 1), cy: y(v), r: 5, fill: s.line.color, stroke: '#121212', 'stroke-width': 2 }, svg);
      ends.push({ s: s, y: y(v), v: v });
    });
    // direct labels at the line ends, unless two would collide (then the legend and the tooltip carry them)
    ends.sort(function (a, b) { return a.y - b.y; });
    var clash = ends.some(function (e, i) { return i && e.y - ends[i - 1].y < 30; });
    if (!clash) {
      ends.forEach(function (e) {
        var tv = svgEl('text', { x: x(n - 1) + 12, y: e.y - 1, class: 'end' }, svg);
        tv.textContent = fmt(e.v);
        var tn = svgEl('text', { x: x(n - 1) + 12, y: e.y + 14, class: 'end-sub' }, svg);
        tn.textContent = multi ? e.s.line.label.replace(' (Xbox + PC)', '').replace('Xbox prototype', 'Prototype') : 'functions';
      });
    }

    // hover and keyboard: a crosshair that snaps to the nearest day, one tooltip with every line
    var cross = svgEl('line', { y1: M.t, y2: H - M.b, stroke: 'var(--grey)', 'stroke-width': 1, visibility: 'hidden' }, svg);
    var dots = h.lines.map(function (s) {
      return svgEl('circle', { r: 4, fill: s.line.color, stroke: '#121212', 'stroke-width': 2, visibility: 'hidden' }, svg);
    });
    var hit = svgEl('rect', { x: M.l - 8, y: 0, width: W - M.l - M.r + 16, height: H, fill: 'transparent' }, svg);
    var tip = $('history-tip');
    var at = n - 1;
    function show(i) {
      at = Math.max(0, Math.min(n - 1, i));
      cross.setAttribute('x1', x(at)); cross.setAttribute('x2', x(at)); cross.setAttribute('visibility', 'visible');
      h.lines.forEach(function (s, j) {
        dots[j].setAttribute('cx', x(at)); dots[j].setAttribute('cy', y(s.values[at])); dots[j].setAttribute('visibility', 'visible');
      });
      tip.textContent = '';
      var head = document.createElement('div');
      head.className = 'd';
      head.textContent = dayLabel(h.start + at, true);
      tip.appendChild(head);
      var spoken = [head.textContent];
      h.lines.forEach(function (s) {
        var r = document.createElement('div');
        r.className = 'r';
        var key = document.createElement('span');
        key.className = 'h-key';
        key.style.background = s.line.color;
        var b = document.createElement('b');
        b.textContent = fmt(s.values[at]);
        var name = document.createElement('span');
        name.textContent = s.line.label;
        r.appendChild(key); r.appendChild(b); r.appendChild(name);
        tip.appendChild(r);
        spoken.push(s.line.label + ': ' + fmt(s.values[at]));
      });
      tip.hidden = false;
      var box = svg.getBoundingClientRect(), scale = box.width / W;
      var px = x(at) * scale, tw = tip.offsetWidth;
      tip.style.left = Math.max(0, Math.min(box.width - tw, px + (px + 14 + tw > box.width ? -tw - 14 : 14))) + 'px';
      tip.style.top = (M.t * scale) + 'px';
      $('history-live').textContent = spoken.join(', ');
    }
    function hide() {
      cross.setAttribute('visibility', 'hidden');
      dots.forEach(function (d) { d.setAttribute('visibility', 'hidden'); });
      tip.hidden = true;
    }
    function nearest(ev) {
      var box = svg.getBoundingClientRect();
      var px = (ev.clientX - box.left) / box.width * W;
      return n > 1 ? Math.round((px - M.l) / ((W - M.l - M.r) / (n - 1))) : 0;
    }
    hit.addEventListener('pointermove', function (ev) { show(nearest(ev)); });
    hit.addEventListener('pointerleave', hide);
    svg.addEventListener('focus', function () { show(at); });
    svg.addEventListener('blur', hide);
    svg.addEventListener('keydown', function (ev) {
      var moves = { ArrowLeft: -1, ArrowRight: 1, Home: -n, End: n };
      if (!(ev.key in moves)) return;
      ev.preventDefault();
      show(at + moves[ev.key]);
    });
    svg.setAttribute('aria-label', 'Line chart of functions matched over time. ' + h.lines.map(function (s) {
      return s.line.label + ': ' + fmt(s.values[n - 1]);
    }).join('; ') + '. Use the left and right arrow keys to read each day.');

    // the same numbers as a table: the first day, every day something changed, and today
    var table = $('history-table');
    table.textContent = '';
    var thead = document.createElement('thead'), hr = document.createElement('tr');
    ['Day'].concat(h.lines.map(function (s) { return s.line.label; })).forEach(function (t) {
      var th = document.createElement('th'); th.scope = 'col'; th.textContent = t; hr.appendChild(th);
    });
    thead.appendChild(hr); table.appendChild(thead);
    var tbody = document.createElement('tbody');
    for (var di = n - 1; di >= 0; di--) {
      var changed = di === 0 || di === n - 1 || h.lines.some(function (s) { return s.values[di] !== s.values[di - 1]; });
      if (!changed) continue;
      var tr = document.createElement('tr');
      var td0 = document.createElement('th'); td0.scope = 'row'; td0.textContent = dayLabel(h.start + di, true); tr.appendChild(td0);
      h.lines.forEach(function (s) { var td = document.createElement('td'); td.textContent = fmt(s.values[di]); tr.appendChild(td); });
      tbody.appendChild(tr);
    }
    table.appendChild(tbody);
  }

  // Small functions with a head start, picked by portal/tools/good_first.py from the work queue.
  function renderGoodFirst(prog) {
    var picks = (prog && prog.good_first) || [];
    var list = $('good-first');
    if (!list) return;
    list.textContent = '';
    $('good-first-box').hidden = !picks.length;
    if (!picks.length) return;
    picks.slice(0, 8).forEach(function (p) {
      var li = document.createElement('li');
      var code = document.createElement('code');
      code.textContent = p.symbol;
      var size = document.createElement('span');
      size.className = 's';
      size.textContent = (BIN_LABEL[p.bin] || p.bin) + ', ' + fmt(p.size) + (p.size === 1 ? ' byte' : ' bytes');
      var why = document.createElement('span');
      why.className = 'w';
      why.textContent = p.why;
      li.appendChild(code); li.appendChild(size); li.appendChild(why);
      list.appendChild(li);
    });
  }

  function renderProgress(prog, reg) {
    var entries = reg ? Object.values(reg.entries || {}) : [];
    var v = (prog && prog.verified) || { pc: 0, xb: 0, total: entries.length, bytes: 0 };
    var q = (prog && prog.queue) || null;
    var total = v.total + (q ? q.total : 0);
    // The PC game is the main target: when the progress file has its own totals (pc_game), the headline is
    // the PC game alone; the Xbox, prototype and PS2 counts follow in the lines under it.
    var pcg = (prog && prog.pc_game && prog.pc_game.functions) ? prog.pc_game : null;
    $('sb-verified').textContent = fmt(pcg ? pcg.verified : v.total);
    $('sb-total').textContent = pcg ? fmt(pcg.functions) + ' PC' : (q ? fmt(total) : 'about 21,000');
    // The headline is the share of the code by size: a function can be 6 bytes or 6,000, so the share of
    // functions by count runs far ahead of the work that is done while the small ones go first. Both are
    // shown under the line at one size. A progress file without sizes falls back to the count.
    var byCount = pcg ? pct(pcg.verified, pcg.functions) : (q ? pct(v.total, total) : 0);
    var bySize = pcg && pcg.bytes ? pct(pcg.verified_bytes || 0, pcg.bytes)
      : (q && q.bytes ? pct(v.bytes || 0, (v.bytes || 0) + q.bytes) : null);
    var p = bySize === null ? byCount : bySize;
    $('sb-measures').hidden = bySize === null;
    if (bySize !== null) {
      $('sb-size-pct').textContent = fmtPct(bySize) + '%';
      $('sb-count-pct').textContent = fmtPct(byCount) + '%';
    }
    if ((q || pcg) && p < 100) {
      // A fallback headline has no percentage span. Restore it on the next successful read.
      var share = document.createElement('span');
      share.id = 'sb-pct';
      share.textContent = fmtPct(p) + '%';
      $('claim').replaceChildren('The world is ', share, ' yours.');
    } else {
      $('claim').textContent = p >= 100 ? 'The world is yours.' : 'The world is becoming yours.';
    }
    $('claim').classList.add('on');
    // let the browser paint the empty line first, so it visibly fills (the page's one animation)
    requestAnimationFrame(function () { requestAnimationFrame(function () { setBar('sb-bar', p); }); });
    $('sb-bar-outer').setAttribute('aria-valuenow', p.toFixed(2));
    $('sb-pc').textContent = fmt(v.pc);
    $('sb-xb').textContent = fmt(v.xb);
    $('sb-bytes').textContent = fmt(v.bytes);
    if (prog && prog.compiler) {
      var m = String(prog.compiler).match(/Version\s+([\d.]+)/);
      $('sb-compiler').textContent = m ? 'cl.exe ' + m[1] : prog.compiler;
    }

    // The compiler writes a one-line start-up or shutdown stub for many global objects; they are real code and
    // count, but the line under the headline says how many there are, the share without them, and the share
    // by size, so the headline can't be read as more than it is.
    var stubsAll = (v.stubs || 0) + (q && q.stubs ? q.stubs : 0);
    $('sb-stubs').hidden = !(pcg ? pcg.bytes : (q && (stubsAll || q.bytes)));
    if (pcg) {                           // the PC game alone: its share by size, in bytes
      if (pcg.bytes) $('sb-stubs').textContent = 'By size that is ' + fmt(pcg.verified_bytes || 0) + ' of ' + fmt(pcg.bytes)
        + ' bytes of the PC game\'s code: the small functions went first and the large ones are still to come.';
    } else if (q && (stubsAll || q.bytes)) {
      var rest = total - stubsAll, restDone = v.total - (v.stubs || 0);
      $('sb-stubs').textContent = (stubsAll ? fmt(v.stubs || 0) + ' of the ' + fmt(stubsAll)
          + ' start-up and shutdown stubs are among them (one-liners the compiler writes for global objects); without them, '
          + fmt(restDone) + ' of ' + fmt(rest) + ' (' + fmtPct(pct(restDone, rest)) + '%). ' : '')
        + (q.bytes ? 'By size that is ' + fmt(v.bytes) + ' of ' + fmt(v.bytes + q.bytes) + ' bytes, '
          + fmtPct(pct(v.bytes, v.bytes + q.bytes))
          + '% of the released game\'s code: the small functions went first and the large ones are still to come.' : '');
    }
    // The prototype (unreleased code) has its own row once it is in the queue; the headline is the released game.
    $('proto-row').hidden = !((v.proto || 0) + (q && q.proto ? q.proto : 0));
    // ...and a line under the headline, so its number and the chart's two lines visibly add up
    $('sb-proto').hidden = !(v.proto || (pcg && v.xb));
    if (pcg && v.xb) {                   // PC and Xbox are counted apart: the Xbox game is said beside the PC headline
      $('sb-proto').textContent = 'Plus ' + fmt(v.xb) + ' in the Xbox game' + (v.proto ? ' and ' + fmt(v.proto)
        + ' in the unreleased 2006 Xbox prototype, each counted on its own.' : ', counted on its own.');
    } else if (v.proto) {
      $('sb-proto').textContent = 'Plus ' + fmt(v.proto) + ' in the unreleased 2006 Xbox prototype, counted on its own: '
        + fmt(v.total + v.proto) + ' in all.';
    }
    // "Rebuilt" means it compiles to the same bytes. How much of it reads like source yet is a smaller number,
    // and the page says so next to the headline.
    var src = prog && prog.source;
    $('sb-source').hidden = !src;
    if (src) {
      var done0 = (prog.readable && prog.readable.total) || 0;
      $('sb-source').textContent = 'Rebuilt means it compiles to the same bytes; most of it still has placeholder names. '
        + fmt(src.shared_class.total) + ' functions share one class declaration, ' + fmt(src.named.total)
        + ' have a real name, and ' + fmt(done0) + (done0 === 1 ? ' is' : ' are') + ' fully named.';
    }
    // Third measure, after rebuilt and named: how many say in a sentence what they do. The ones a rule wrote
    // from the code's shape alone (destructors, class records) are counted apart, so boilerplate isn't
    // mistaken for understanding.
    var des = prog && prog.described;
    $('sb-described').hidden = !(des && des.total);
    if (des && des.total) {
      var how = des.how || {}, shape = how.shape || 0, twin = how.twin || 0, real = (how.human || 0) + (how.read || 0)
        + (how.bound || 0);
      $('sb-described').textContent = fmt(des.total) + ' of the rebuilt functions have a one-line description of what they do'
        + (shape || twin ? ': ' + fmt(real) + ' written by someone who read the code, ' + fmt(shape)
          + ' worked out from the shape of the code alone (destructors, class records and the like)'
          + (twin ? ', ' + fmt(twin) + ' copied from the same code in another version' : '') + '.' : '.');
    }
    ['pc', 'xb', 'proto', 'ps2'].forEach(function (b) {
      var done = v[b] || 0, left = q ? (q[b] || 0) : 0, all = done + left;
      $(b + '-big').textContent = q ? fmtPct(pct(done, all)) + '%' : fmt(done);
      setBar(b + '-bar', pct(done, all));
      $(b + '-sub').textContent = fmt(done) + ' rebuilt' + (q ? ', ' + fmt(left) + ' to go' : '');
    });

    // The project works on the PC game only for now: the other versions' matches are archived (reports/archive/),
    // so their rows are hidden and one line under the headline says what is kept.
    var arch = (prog && prog.archived) || null;
    if (arch && Object.keys(arch).length) {
      var label = { xb: 'the Xbox game', proto: 'the 2006 Xbox prototype', ps2: 'the PS2 game' };
      var kept = ['xb', 'proto', 'ps2'].filter(function (g) { return g in arch; })
        .map(function (g) { return label[g] + ' (' + fmt(arch[g]) + ')'; });
      if ('xb' in arch) $('xb-row').hidden = true;
      if ('proto' in arch) $('proto-row').hidden = true;
      if ('ps2' in arch) $('ps2-row').hidden = true;
      if ('xb' in arch) $('fact-xb').hidden = true;
      $('sb-proto').hidden = false;
      $('sb-proto').textContent = 'The project works on the PC game only for now. The matches already made of '
        + (kept.length > 1 ? kept.slice(0, -1).join(', ') + ' and ' + kept[kept.length - 1] : kept[0])
        + ' are archived, unchanged, and still help the PC work.';
    }

    var buckets = (prog && prog.size_buckets) || {};
    var max = Math.max.apply(null, Object.values(buckets).concat([1]));
    var box = $('buckets');
    box.textContent = '';
    Object.keys(buckets).forEach(function (name) {
      var row = document.createElement('div'); row.className = 'bucket';
      var l = document.createElement('span'); l.className = 'lbl';
      l.textContent = name.replace(/^(\d+)-(\d+)/, '$1\u2013$2').replace(/ B$/, ' bytes');
      var t = document.createElement('span'); t.className = 'track';
      var s = document.createElement('span'); s.style.width = pct(buckets[name], max).toFixed(1) + '%'; t.appendChild(s);
      var n = document.createElement('span'); n.className = 'val'; n.textContent = fmt(buckets[name]);
      row.appendChild(l); row.appendChild(t); row.appendChild(n); box.appendChild(row);
    });

    // People, by the bytes of machine code they matched (a long function is more work than a short one), with
    // how many functions under the name. An older progress.json has only the counts: then those order the list.
    var leaders = $('leaders');
    leaders.textContent = '';
    var counts = (prog && prog.contributors) || {};
    var sizes = prog && prog.contributor_bytes;
    // Numeric handles are enumerated first by JS even when the generator sorts by bytes.
    var people = Object.entries(sizes || counts).sort(function (a, b) { return b[1] - a[1]; });
    people.forEach(function (kv) {
      var li = document.createElement('li');
      var w = document.createElement('span'); w.className = 'who';
      var nm = document.createElement('span'); nm.className = 'nm'; nm.textContent = kv[0]; w.appendChild(nm);
      var n = document.createElement('span'); n.className = 'n';
      if (sizes) {
        var fns = counts[kv[0]] || 0;
        var sub = document.createElement('span'); sub.className = 'fns';
        sub.textContent = fmt(fns) + (fns === 1 ? ' function' : ' functions');
        w.appendChild(sub);
        n.textContent = fmt(kv[1]) + ' bytes';
      } else {
        n.textContent = fmt(kv[1]);
      }
      li.appendChild(w); li.appendChild(n); leaders.appendChild(li);
    });
    var un = (prog && prog.unattributed) || 0;
    $('contrib-note').textContent = people.length
      ? 'Matches published on GitHub across all versions' + (sizes ? ', ranked by the bytes rebuilt.' : '.') +
        ' The portal also counts work saved locally.' + (un ? ' ' + fmt(un) + ' early matches have no recorded author.' : '')
      : 'Nobody yet. Your name could be first.';
    if (prog && prog.updated_at) $('updated').textContent = 'Numbers updated ' + prog.updated_at.replace('T', ' ').replace('Z', ' UTC');
  }

  // ------------------------------------------------------------------ contents
  // Mark the section being read, and keep its link in view in the phone-width scrolling row.
  (function () {
    var links = Array.prototype.slice.call(document.querySelectorAll('#toc a'));
    var byId = {};
    links.forEach(function (a) { byId[a.getAttribute('href').slice(1)] = a; });
    var current = null;
    function mark(id) {
      if (id === current) return;
      current = id;
      links.forEach(function (a) { a.removeAttribute('aria-current'); });
      var a = byId[id];
      if (!a) return;
      a.setAttribute('aria-current', 'true');
      var toc = $('toc');
      if (toc.scrollWidth > toc.clientWidth) {
        var left = a.offsetLeft - (toc.clientWidth - a.offsetWidth) / 2;
        toc.scrollTo({ left: Math.max(0, left), behavior: 'smooth' });
      }
    }
    var sections = Object.keys(byId).map(function (id) { return document.getElementById(id); }).filter(Boolean);
    function update() {
      var line = window.innerHeight * 0.35, best = null;
      sections.forEach(function (sec) { if (sec.getBoundingClientRect().top <= line) best = sec.id; });
      if (window.innerHeight + window.scrollY >= document.documentElement.scrollHeight - 2) best = sections[sections.length - 1].id;
      mark(best);
    }
    var queued = false;
    window.addEventListener('scroll', function () {
      if (queued) return;
      queued = true;
      requestAnimationFrame(function () { queued = false; update(); });
    }, { passive: true });
    window.addEventListener('resize', update);
    update();
  })();

  // ------------------------------------------------------------------ load
  applyRepoLinks();
  // haveNumbers: the scoreboard loaded, only the list of functions didn't.
  function showUnavailable(err, haveNumbers) {
    var status = $('data-status');
    status.className = 'status-line err';
    status.textContent = (haveNumbers ? 'The chart of matches over time' : 'The latest numbers') + ' could not be loaded (' +
      (err && err.message ? err.message : 'network error') + '). Try again in a minute.';
    if (!haveNumbers) $('claim').textContent = 'The world is yours.';
  }

  // ------------------------------------------------------------------ for the curious
  // Rage mode: the classic code (up up down down left right left right B A), or five quick taps on
  // the name in the top bar on a phone.
  (function () {
    var seq = ['ArrowUp', 'ArrowUp', 'ArrowDown', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'ArrowLeft', 'ArrowRight', 'b', 'a'];
    var pos = 0, busy = false, taps = [];
    function rage() {
      if (busy) return;
      busy = true;
      var veil = document.createElement('div'); veil.className = 'rage-veil';
      var sign = document.createElement('div'); sign.className = 'rage-sign'; sign.setAttribute('role', 'status');
      sign.innerHTML = 'RAGE<small>Unlimited ammo for four seconds. Spend it on a function.</small>';
      document.body.appendChild(veil); document.body.appendChild(sign);
      requestAnimationFrame(function () { veil.classList.add('on'); sign.classList.add('on'); document.querySelector('main').classList.add('shake'); });
      setTimeout(function () { veil.classList.remove('on'); sign.classList.remove('on'); document.querySelector('main').classList.remove('shake'); }, 4000);
      setTimeout(function () { veil.remove(); sign.remove(); busy = false; }, 4600);
    }
    document.addEventListener('keydown', function (e) {
      var t = e.target;
      if (t && (t.isContentEditable || /^(INPUT|TEXTAREA|SELECT)$/.test(t.tagName))) return;   // not while typing a search
      var k = e.key.length === 1 ? e.key.toLowerCase() : e.key;
      pos = k === seq[pos] ? pos + 1 : (k === seq[0] ? 1 : 0);
      if (pos === seq.length) { pos = 0; rage(); }
    });
    document.querySelector('.brand').addEventListener('click', function () {
      var now = Date.now();
      taps = taps.filter(function (t) { return now - t < 1600; }).concat(now);
      if (taps.length >= 5) { taps = []; rage(); }
    });
    if (window.console && console.log) {
      console.log('%cThe world is yours.', 'font: 28px Anton, Impact, sans-serif; color: #EA444D; text-transform: uppercase;');
      console.log('Reading the source? You would be good at this. Pick a function: ' + CFG.repoUrl + '/blob/main/docs/CONTRIBUTING.md' +
                  '\n(And try the old up-up-down-down code on this page.)');
    }
  })();

  // Check the small public summary again on demand or when a tab has been away for five minutes.
  // A credit correction can leave both the overall count and latest match timestamp unchanged.
  var refresh = $('refresh-progress'), result = $('refresh-result'), lastCheck = Date.now();
  var hasSummary = false, historyError = null;
  function showSummary(prog) {
    if (!prog || !prog.verified || !prog.contributors) throw new Error('Incomplete summary');
    renderProgress(prog, null);
    renderGoodFirst(prog);
    hasSummary = true;
  }
  function showStatus() {
    if (historyError) return showUnavailable(historyError, hasSummary);
    $('data-status').textContent = 'Live numbers from ' + CFG.owner + '/' + CFG.repo +
      (!hasSummary || activeSource === 'data/' ? ' (latest deploy)' : ' on GitHub') +
      (hasSummary ? '' : '; the summary file is missing, so only the chart is shown') + '.';
  }
  function refreshProgress() {
    if (refresh.disabled) return;
    refresh.disabled = true;
    lastCheck = Date.now();
    result.textContent = 'Checking GitHub…';
    getJson('progress.json?refresh=' + lastCheck).then(function (prog) {
      showSummary(prog);
      showStatus();
      result.textContent = 'Checked at ' + new Date().toLocaleTimeString() + '.';
    }).catch(function () {
      result.textContent = 'Could not refresh totals. Try again later.';
    }).finally(function () { refresh.disabled = false; });
  }
  if (refresh) {
    refresh.addEventListener('click', refreshProgress);
    document.addEventListener('visibilitychange', function () {
      if (!document.hidden && Date.now() - lastCheck >= 5 * 60 * 1000) refreshProgress();
    });
  }

  // The scoreboard first (a small file), then the chart of matches over time, which doesn't hold it up.
  var progress = getJson('progress.json').then(showSummary).catch(function () {
    // The chart can still supply the count if the summary is missing.
  }).finally(function () { if (refresh) refresh.disabled = false; });
  getJson('functions.json', CFG.site).then(function (reg) {
    return progress.then(function () {
      if (!hasSummary) renderProgress(null, reg);
      renderHistory(reg);
      showStatus();
    });
  }, function (err) {
    historyError = err;
    progress.then(showStatus);
  });
})();
