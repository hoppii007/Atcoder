// 精進表 — problems/ のノートを走査して、AtCoder Problems の表のように「どこを解いたか」を一覧する。
// エディタ領域のタブ（WebviewPanel）に出す。行がコンテスト、列が C〜G、色が最新回の solved。
//
// 読むもの（すべて手元のファイル。通信しない）:
//   problems/<contest>/<task>.md      … frontmatter の title / difficulty と、「### 第N回 — 日時」ごとの solved / time_spent_min
//   honban/.sessions/<task_id>.json   … 記録済みでレビュー待ちの回（まだノートに入っていない）
//   globalStorage/problem-models.json … ノートの無い問題の difficulty（精進パネルが取得したキャッシュがあれば）
const vscode = require("vscode");
const fs = require("fs");
const path = require("path");
const crypto = require("crypto");
const picker = require("./picker");
const difficulty = require("./difficulty");

const LETTERS = ["c", "d", "e", "f", "g"]; // ノート化の対象は C 以降（CLAUDE.md §1）

let ctx = null;
let panel = null;
let begin_problem = null; // 精進パネルで解き始める関数（shojin から受け取る）

/** frontmatter 値の行末コメント（「 # …」）を落とす。 */
function strip_comment(v) {
  return String(v || "").replace(/\s+#.*$/, "").trim();
}

/** solved 欄を 自力AC / 解説AC / 未AC のどれかに揃える（空・不明は null）。 */
function norm_solved(v) {
  const s = strip_comment(v);
  return ["自力AC", "解説AC", "未AC"].includes(s) ? s : null;
}

/**
 * @brief ノート1件を読む
 * @return { title, difficulty, attempts: [{ n, date, solved, time }] }（読めなければ null）
 */
function parse_note(file) {
  let text;
  try {
    text = fs.readFileSync(file, "utf8");
  } catch {
    return null;
  }
  const lines = text.split(/\r?\n/);
  const note = { title: "", difficulty: null, attempts: [] };
  let i = 0;
  if (lines[0] === "---") {
    for (i = 1; i < lines.length && lines[i] !== "---"; i++) {
      const m = lines[i].match(/^(\w+):\s*(.*)$/);
      if (!m) continue;
      if (m[1] === "title") note.title = strip_comment(m[2]).replace(/^<.*>$/, "");
      if (m[1] === "difficulty") {
        const d = parseInt(strip_comment(m[2]), 10);
        note.difficulty = Number.isFinite(d) ? d : null;
      }
    }
  }
  let cur = null;
  for (; i < lines.length; i++) {
    const line = lines[i];
    const h = line.match(/^###\s*第(\d+)回\s*(?:—|-)?\s*(.*)$/);
    if (h) {
      const date = h[2].trim().match(/^\d{4}-\d{2}-\d{2}(?: \d{2}:\d{2})?/);
      cur = { n: Number(h[1]), date: date ? date[0] : "", solved: null, time: null };
      note.attempts.push(cur);
      continue;
    }
    if (/^##\s/.test(line)) {
      cur = null; // 「問題全体のメモ」など、挑戦履歴の外
      continue;
    }
    if (!cur) continue;
    const s = line.match(/^-\s*solved:\s*(.*)$/);
    if (s) cur.solved = norm_solved(s[1]);
    const t = line.match(/^-\s*time_spent_min:\s*(.*)$/);
    if (t) {
      const v = parseInt(strip_comment(t[1]), 10);
      cur.time = Number.isFinite(v) ? v : null;
    }
  }
  // テンプレートのまま（日付が YYYY-MM-DD のまま・solved も空）の回は数えない
  note.attempts = note.attempts.filter((a) => a.date || a.solved);
  return note;
}

/** レビュー待ちの session（task_id → { solved, time, date }）。 */
function read_sessions(root) {
  const map = new Map();
  const dir = path.join(root, "honban", ".sessions");
  let files = [];
  try {
    files = fs.readdirSync(dir).filter((f) => f.endsWith(".json")).map((f) => path.join(dir, f));
  } catch {
    // まだ1件も記録していない
  }
  const legacy = path.join(root, "honban", ".session.json");
  if (fs.existsSync(legacy)) files.push(legacy);
  for (const f of files) {
    try {
      const s = JSON.parse(fs.readFileSync(f, "utf8"));
      if (!s.task_id) continue;
      map.set(s.task_id, {
        solved: norm_solved(s.solved),
        time: typeof s.time_spent_min === "number" ? s.time_spent_min : null,
        date: String(s.date || "").replace("T", " ").slice(0, 16),
        difficulty: typeof s.difficulty === "number" ? s.difficulty : null,
      });
    } catch {
      // 書きかけ・壊れたファイルは飛ばす
    }
  }
  return map;
}

/** 精進パネルが取得済みの problem-models.json（無ければ空）。ここでは通信しない。 */
function read_models() {
  try {
    const data = JSON.parse(fs.readFileSync(difficulty.cache_path(ctx.globalStorageUri.fsPath), "utf8"));
    return data.models || {};
  } catch {
    return {};
  }
}

/** AtCoder Problems の表示と同じ補正（400 未満を丸める）。 */
function clip(d) {
  return Math.round(d >= 400 ? d : 400 / Math.exp((400 - d) / 400));
}

/**
 * @brief 表に出すデータを作る
 * @return { rows: [{ contest_id, num, cells: [...] }], range: { from, to }, generated_at }
 */
function build_data(root) {
  const cfg = vscode.workspace.getConfiguration("atcoderPicker");
  const from = cfg.get("from", 212);
  const to = cfg.get("to", 318);
  const sessions = read_sessions(root);
  const models = read_models();

  // ノートのあるコンテスト（設定の範囲外も含める）
  const contests = new Set();
  for (let c = from; c <= to; c++) contests.add(c);
  const problems_dir = path.join(root, "problems");
  for (const d of fs.readdirSync(problems_dir)) {
    const m = d.match(/^abc(\d+)$/);
    if (m) contests.add(Number(m[1]));
  }
  for (const id of sessions.keys()) {
    const m = id.match(/^abc(\d+)_/);
    if (m) contests.add(Number(m[1]));
  }

  const rows = [...contests].sort((a, b) => b - a).map((num) => {
    const contest_id = `abc${num}`;
    const cells = LETTERS.map((l) => {
      const task_id = `${contest_id}_${l}`;
      const file = path.join(problems_dir, contest_id, `${task_id}.md`);
      const note = fs.existsSync(file) ? parse_note(file) : null;
      const session = sessions.get(task_id) || null;
      const model = models[task_id];
      let diff = note && note.difficulty != null ? note.difficulty
        : session && session.difficulty != null ? session.difficulty
        : model && typeof model.difficulty === "number" ? clip(model.difficulty) : null;
      const attempts = note ? note.attempts.slice() : [];
      if (session) attempts.push({ n: attempts.length + 1, date: session.date, solved: session.solved, time: session.time, pending: true });
      const last = attempts[attempts.length - 1] || null;
      return {
        task_id,
        letter: l.toUpperCase(),
        title: note ? note.title : "",
        difficulty: diff,
        has_note: !!note,
        pending: !!session,
        status: last ? last.solved || "記録のみ" : null,
        first: attempts[0] ? attempts[0].solved : null,
        attempts,
      };
    });
    return { contest_id, num, in_range: num >= from && num <= to, cells };
  });
  return { rows, range: { from, to }, generated_at: Date.now() };
}

function post() {
  if (!panel) return;
  const root = picker.find_root();
  if (!root) return;
  panel.webview.postMessage({ type: "data", data: build_data(root) });
}

let post_timer = null;
/** ノートの書き換えが続いても1回だけ描き直す。 */
function schedule_post() {
  clearTimeout(post_timer);
  post_timer = setTimeout(post, 300);
}

async function on_message(msg) {
  const root = picker.find_root();
  if (!root) return;
  switch (msg.type) {
    case "ready":
      post();
      break;
    case "open": {
      // ノートがあればノートを、無ければ問題ページを開く
      const p = picker.parse_problem(msg.task_id);
      if (!p) return;
      const file = picker.note_path(root, p);
      if (fs.existsSync(file)) {
        await vscode.window.showTextDocument(vscode.Uri.file(file), { preview: true, viewColumn: vscode.ViewColumn.Beside });
      } else {
        await vscode.env.openExternal(vscode.Uri.parse(p.url));
      }
      break;
    }
    case "open_url": {
      const p = picker.parse_problem(msg.task_id);
      if (p) await vscode.env.openExternal(vscode.Uri.parse(p.url));
      break;
    }
    case "begin": {
      const p = picker.parse_problem(msg.task_id);
      if (!p || !begin_problem) return;
      await vscode.commands.executeCommand("atcoderShojin.open");
      await begin_problem(p);
      break;
    }
  }
}

function open() {
  if (panel) {
    panel.reveal(vscode.ViewColumn.One);
    post();
    return;
  }
  panel = vscode.window.createWebviewPanel("atcoderShojin.progress", "精進表", vscode.ViewColumn.One, {
    enableScripts: true,
    retainContextWhenHidden: true,
  });
  panel.webview.html = render_html(panel.webview);
  panel.webview.onDidReceiveMessage(on_message);
  panel.onDidChangeViewState(() => {
    if (panel && panel.visible) post();
  });
  panel.onDidDispose(() => {
    panel = null;
  });
}

function render_html(webview) {
  const nonce = crypto.randomBytes(16).toString("hex");
  const csp = `default-src 'none'; style-src ${webview.cspSource} 'unsafe-inline'; script-src 'nonce-${nonce}';`;
  return /* html */ `<!doctype html>
<html lang="ja">
<head>
<meta charset="utf-8">
<meta http-equiv="Content-Security-Policy" content="${csp}">
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
  :root {
    --ac-self: rgba(40, 167, 69, 0.38);
    --ac-edit: rgba(230, 180, 0, 0.38);
    --ac-none: rgba(220, 53, 69, 0.32);
    --pending: rgba(80, 140, 230, 0.32);
    --line: var(--vscode-panel-border, rgba(128,128,128,.3));
  }
  body { padding: 12px 20px 32px; font-family: var(--vscode-font-family); font-size: var(--vscode-font-size);
    color: var(--vscode-foreground); }
  h1 { font-size: 1.4em; margin: 4px 0 12px; }
  h2 { font-size: 1.05em; margin: 22px 0 8px; }
  .muted { color: var(--vscode-descriptionForeground); font-size: 0.92em; }
  .num { font-variant-numeric: tabular-nums; }

  /* 集計 */
  .summary { display: grid; grid-template-columns: repeat(auto-fill, minmax(190px, 1fr)); gap: 10px; }
  .card { border: 1px solid var(--line); border-radius: 4px; padding: 8px 10px; }
  .card .head { display: flex; justify-content: space-between; align-items: baseline; }
  .card .lv { font-weight: 700; font-size: 1.1em; }
  .bar { display: flex; height: 8px; border-radius: 4px; overflow: hidden; margin: 6px 0 4px;
    background: var(--vscode-input-background, rgba(128,128,128,.15)); }
  .bar > span { display: block; height: 100%; }
  .legend { display: flex; flex-wrap: wrap; gap: 14px; margin: 10px 0 0; align-items: center; }
  .legend .sw { display: inline-block; width: 12px; height: 12px; border-radius: 2px; vertical-align: -1px; margin-right: 4px; }

  /* ヒートマップ */
  .heat-wrap { overflow-x: auto; }
  .heat { display: grid; grid-auto-flow: column; grid-template-rows: repeat(7, 12px); gap: 3px; }
  .heat div { width: 12px; height: 12px; border-radius: 2px; background: var(--vscode-input-background, rgba(128,128,128,.15)); }

  /* 表 */
  .toolbar { display: flex; gap: 14px; align-items: center; flex-wrap: wrap; margin-bottom: 8px; }
  .toolbar label { display: inline-flex; gap: 4px; align-items: center; cursor: pointer; }
  table { border-collapse: collapse; width: 100%; table-layout: fixed; }
  th, td { border: 1px solid var(--line); padding: 5px 7px; text-align: left; vertical-align: top; }
  th { font-weight: 600; background: var(--vscode-editorWidget-background, rgba(128,128,128,.08)); }
  th.contest, td.contest { width: 74px; }
  td.contest a { font-weight: 600; }
  td.cell { cursor: pointer; overflow: hidden; }
  td.cell:hover { outline: 2px solid var(--vscode-focusBorder); outline-offset: -2px; }
  td.自力AC { background: var(--ac-self); }
  td.解説AC { background: var(--ac-edit); }
  td.未AC { background: var(--ac-none); }
  td.記録のみ { background: rgba(128,128,128,.18); }
  td.pending { box-shadow: inset 0 0 0 2px var(--pending); }
  td.pending.none { background: var(--pending); }
  tr.complete td.contest { background: var(--ac-self); }
  .p-head { display: flex; align-items: center; gap: 5px; white-space: nowrap; }
  .p-letter { font-weight: 700; }
  .p-title { display: block; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; font-size: 0.92em; }
  .p-meta { display: block; font-size: 0.85em; color: var(--vscode-descriptionForeground); white-space: nowrap; }
  .p-diff { font-size: 0.85em; }
  .badge { font-size: 0.78em; padding: 0 4px; border-radius: 3px; border: 1px solid currentColor; opacity: 0.85; }
  .circle { display: inline-block; width: 10px; height: 10px; border-radius: 50%; border: 1px solid; box-sizing: border-box; flex: none; }
  a { color: var(--vscode-textLink-foreground); text-decoration: none; cursor: pointer; }
  a:hover { text-decoration: underline; }
  #tip { position: fixed; z-index: 10; pointer-events: none; padding: 6px 9px; border-radius: 3px; font-size: 0.92em;
    background: var(--vscode-editorHoverWidget-background); color: var(--vscode-editorHoverWidget-foreground);
    border: 1px solid var(--vscode-editorHoverWidget-border, var(--line)); white-space: pre; display: none; }
</style>
</head>
<body>
<h1>精進表</h1>

<div class="summary" id="summary"></div>
<div class="legend muted">
  <span><span class="sw" style="background:var(--ac-self)"></span>自力AC</span>
  <span><span class="sw" style="background:var(--ac-edit)"></span>解説AC</span>
  <span><span class="sw" style="background:var(--ac-none)"></span>未AC</span>
  <span><span class="sw" style="box-shadow:inset 0 0 0 2px var(--pending)"></span>レビュー待ち（まだノートに無い）</span>
  <span>色は各問題の最新回の solved。↑ は初回より改善</span>
</div>

<h2>日ごとの挑戦数 <span class="muted" id="heat-total"></span></h2>
<div class="heat-wrap"><div class="heat" id="heat"></div></div>

<h2>コンテスト別</h2>
<div class="toolbar">
  <label><input type="radio" name="scope" value="range" checked> 設定の範囲 <span class="muted" id="range-label"></span></label>
  <label><input type="radio" name="scope" value="touched"> 挑戦のある回だけ</label>
  <label><input type="radio" name="scope" value="all"> すべて</label>
  <span class="muted">クリック: ノートを開く（無ければ問題ページ）／ Shift+クリック: 精進パネルで解き始める</span>
</div>
<table>
  <thead><tr><th class="contest">Contest</th><th>C</th><th>D</th><th>E</th><th>F</th><th>G</th></tr></thead>
  <tbody id="tbody"></tbody>
</table>
<div id="tip"></div>

<script nonce="${nonce}">
  const vscode = acquireVsCodeApi();
  const $ = (id) => document.getElementById(id);
  let data = null;
  let scope = (vscode.getState() || {}).scope || "range";

  // AtCoder Problems と同じ difficulty の色
  const COLORS = ["#808080", "#804000", "#008000", "#00C0C0", "#0000FF", "#C0C000", "#FF8000", "#FF0000"];
  function diff_color(d) { return COLORS[Math.min(7, Math.max(0, Math.floor(d / 400)))]; }
  function circle(d) {
    const el = document.createElement("span");
    el.className = "circle";
    if (d == null) { el.style.borderColor = "var(--vscode-descriptionForeground)"; return el; }
    const c = diff_color(d);
    const fill = d >= 3200 ? 100 : Math.round(((d % 400) / 400) * 100);
    el.style.borderColor = c;
    el.style.background = "linear-gradient(to top, " + c + " " + fill + "%, transparent " + fill + "%)";
    return el;
  }

  const RANK = { "未AC": 0, "記録のみ": 0, "解説AC": 1, "自力AC": 2 };

  function render_summary() {
    const box = $("summary");
    box.textContent = "";
    const levels = ["C", "D", "E", "F", "G"];
    const all = { label: "合計", self: 0, edit: 0, none: 0, pend: 0, total: 0 };
    const stats = levels.map((l) => ({ label: l, self: 0, edit: 0, none: 0, pend: 0, total: 0 }));
    for (const row of data.rows) {
      if (!row.in_range && !row.cells.some((c) => c.status)) continue;
      row.cells.forEach((c, i) => {
        for (const s of [stats[i], all]) {
          if (row.in_range) s.total++;
          if (c.status === "自力AC") s.self++;
          else if (c.status === "解説AC") s.edit++;
          else if (c.status) s.none++;
          if (c.pending) s.pend++;
        }
      });
    }
    for (const s of [all, ...stats]) {
      const card = document.createElement("div");
      card.className = "card";
      const tried = s.self + s.edit + s.none;
      const denom = Math.max(s.total, tried, 1);
      card.innerHTML =
        '<div class="head"><span class="lv"></span><span class="num"></span></div>' +
        '<div class="bar"><span style="background:var(--ac-self)"></span><span style="background:var(--ac-edit)"></span><span style="background:var(--ac-none)"></span></div>' +
        '<div class="muted num"></div>';
      card.querySelector(".lv").textContent = s.label;
      card.querySelector(".head .num").textContent = tried + " / " + s.total;
      const spans = card.querySelectorAll(".bar span");
      [s.self, s.edit, s.none].forEach((v, i) => { spans[i].style.width = (v / denom * 100) + "%"; });
      card.querySelector("div.muted").textContent =
        "自力 " + s.self + " ・ 解説 " + s.edit + " ・ 未 " + s.none + (s.pend ? " （うちレビュー待ち " + s.pend + "）" : "");
      box.appendChild(card);
    }
    $("range-label").textContent = "ABC" + data.range.from + "–" + data.range.to;
  }

  function ymd(d) {
    return d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0") + "-" + String(d.getDate()).padStart(2, "0");
  }

  function render_heat() {
    const count = new Map();
    let total = 0;
    for (const row of data.rows) for (const c of row.cells) for (const a of c.attempts) {
      const day = (a.date || "").slice(0, 10);
      if (!/^\\d{4}-\\d{2}-\\d{2}$/.test(day)) continue;
      count.set(day, (count.get(day) || 0) + 1);
    }
    const box = $("heat");
    box.textContent = "";
    const WEEKS = 26;
    const today = new Date();
    const start = new Date(today);
    start.setDate(today.getDate() - today.getDay() - (WEEKS - 1) * 7); // 日曜はじまり
    let active = 0;
    for (let d = new Date(start); d <= today; d.setDate(d.getDate() + 1)) {
      const key = ymd(d);
      const n = count.get(key) || 0;
      total += n;
      if (n) active++;
      const cell = document.createElement("div");
      if (n) {
        const a = [0, 0.3, 0.5, 0.7, 0.9][Math.min(4, n)];
        cell.style.background = "rgba(40, 167, 69, " + a + ")";
      }
      cell.dataset.tip = key + "  " + n + " 問";
      box.appendChild(cell);
    }
    $("heat-total").textContent = "（直近 " + WEEKS + " 週: " + total + " 回・" + active + " 日）";
  }

  function fmt_attempt(a) {
    return "第" + a.n + "回  " + (a.date || "日付なし") + "  " + (a.solved || "solved なし") +
      (a.time != null ? "  " + a.time + "分" : "") + (a.pending ? "  （レビュー待ち）" : "");
  }

  function render_table() {
    const tbody = $("tbody");
    tbody.textContent = "";
    for (const row of data.rows) {
      const touched = row.cells.some((c) => c.status || c.pending);
      if (scope === "range" && !row.in_range && !touched) continue;
      if (scope === "touched" && !touched) continue;
      const tr = document.createElement("tr");
      if (row.cells.every((c) => c.status === "自力AC")) tr.className = "complete";
      const th = document.createElement("td");
      th.className = "contest";
      const a = document.createElement("a");
      a.textContent = "ABC" + row.num;
      a.onclick = () => vscode.postMessage({ type: "open_url", task_id: row.contest_id + "_c" });
      th.appendChild(a);
      tr.appendChild(th);
      for (const c of row.cells) {
        const td = document.createElement("td");
        td.className = "cell" + (c.status ? " " + c.status : "") + (c.pending ? " pending" + (c.status ? "" : " none") : "");
        const head = document.createElement("div");
        head.className = "p-head";
        head.appendChild(circle(c.difficulty));
        const letter = document.createElement("span");
        letter.className = "p-letter";
        letter.textContent = c.letter;
        head.appendChild(letter);
        if (c.difficulty != null) {
          const dd = document.createElement("span");
          dd.className = "p-diff num";
          dd.style.color = diff_color(c.difficulty);
          dd.textContent = c.difficulty;
          head.appendChild(dd);
        }
        if (c.attempts.length >= 2) {
          const b = document.createElement("span");
          b.className = "badge";
          b.textContent = "×" + c.attempts.length + (RANK[c.status] > RANK[c.first] ? " ↑" : "");
          head.appendChild(b);
        }
        td.appendChild(head);
        if (c.title) {
          const t = document.createElement("span");
          t.className = "p-title";
          t.textContent = c.title;
          td.appendChild(t);
        }
        const last = c.attempts[c.attempts.length - 1];
        if (last) {
          const m = document.createElement("span");
          m.className = "p-meta num";
          m.textContent = (last.time != null ? last.time + "分" : "") + (last.date ? "  " + last.date.slice(0, 10) : "");
          td.appendChild(m);
        }
        td.dataset.tip = [c.task_id + (c.title ? "  " + c.title : ""),
          "difficulty " + (c.difficulty != null ? c.difficulty : "不明"),
          ...(c.attempts.length ? c.attempts.map(fmt_attempt) : ["未挑戦"])].join("\\n");
        td.onclick = (e) => vscode.postMessage({ type: e.shiftKey ? "begin" : "open", task_id: c.task_id });
        tr.appendChild(td);
      }
      tbody.appendChild(tr);
    }
  }

  function render() {
    if (!data) return;
    render_summary();
    render_heat();
    render_table();
  }

  for (const r of document.querySelectorAll('input[name="scope"]')) {
    r.checked = r.value === scope;
    r.onchange = () => { scope = r.value; vscode.setState({ scope }); render_table(); };
  }

  // ホバーで挑戦履歴を出す
  const tip = $("tip");
  document.addEventListener("mouseover", (e) => {
    const el = e.target.closest("[data-tip]");
    if (!el) { tip.style.display = "none"; return; }
    tip.textContent = el.dataset.tip;
    tip.style.display = "block";
  });
  document.addEventListener("mousemove", (e) => {
    if (tip.style.display !== "block") return;
    const x = Math.min(e.clientX + 14, window.innerWidth - tip.offsetWidth - 8);
    const y = e.clientY + 16 + tip.offsetHeight > window.innerHeight ? e.clientY - tip.offsetHeight - 10 : e.clientY + 16;
    tip.style.left = x + "px";
    tip.style.top = y + "px";
  });

  window.addEventListener("message", (e) => {
    if (e.data.type === "data") { data = e.data.data; render(); }
  });
  vscode.postMessage({ type: "ready" });
</script>
</body>
</html>`;
}

/**
 * @param context 拡張のコンテキスト
 * @param begin 精進パネルで問題を解き始める関数（problem を受け取る）
 */
function activate(context, begin) {
  ctx = context;
  begin_problem = begin;
  context.subscriptions.push(
    vscode.commands.registerCommand("atcoderShojin.progress", open),
    // ノート・レビュー待ちが変わったら描き直す
    ...["**/problems/**/*.md", "**/honban/.sessions/*.json"].map((glob) => {
      const w = vscode.workspace.createFileSystemWatcher(glob);
      w.onDidCreate(schedule_post);
      w.onDidChange(schedule_post);
      w.onDidDelete(schedule_post);
      return w;
    })
  );
}

module.exports = { activate, open, parse_note };
