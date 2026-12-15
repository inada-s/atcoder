#!/usr/bin/env python3
"""練習の記録 (log/) を扱う。/done などのスキルから呼ぶ。標準ライブラリだけで動く。

  practice.py current [名前]    記録する対象 (省略時は最後に保存したルートの .cpp) の情報を JSON で出す
  practice.py statement [名前]  その問題の問題文を出す
  practice.py editorial [名前]  その問題の公式解説を本文だけにして出す
  practice.py record < JSON     1 回分の記録を attempts.jsonl に足し、コードを log/code/ に移す
  practice.py due               復習期限が来ている問題を JSON で出す
  practice.py next              次に解く問題を選ぶ材料 (期限が来た復習、最近の出来) を JSON で出す
  practice.py candidates 文字   まだ解いていない ABC の問題を出す (文字は a〜g。--tag で分野を優先)
  practice.py tag 問題 タグ...  問題の分野タグを覚える (log/tags.json)
  practice.py assign 問題 元    問題を、元の問題の復習 (類題) として割り当てる
  practice.py archive 名前...   記録を付けずに解答を log/code/ へ片づける (--all で AtCoder の解答すべて)
  practice.py remind            起動時のフック用。復習期限が来ていれば知らせる
  practice.py vocab             使えるタグ・つまずきの種類・結果を出す
"""
import argparse
import datetime as dt
import gzip
import html
import json
import re
import shutil
import math
import sys
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

import contest_guard

ROOT = Path(__file__).resolve().parent.parent
LOG = ROOT / "log"
ATTEMPTS = LOG / "attempts.jsonl"
TAGS_DB = LOG / "tags.json"  # 問題ごとの分野タグ。記録したときと、/next が問題文から見立てたときに貯まる
ASSIGNED = LOG / "assigned.json"  # /next が類題として出した問題 → 復習の元になった問題
PROBLEMS = LOG / "problems.json"  # 問題名と配点。AtCoder の問題ページから取ったものを貯める
# AtCoder Problems から取れたときだけ使う diff と提出履歴。無くても全部動く。コミットしない
CACHE = LOG / ".cache"
CONFIG = LOG / "config.json"  # {"user": "AtCoder のユーザー ID"}
AP = "https://kenkoooo.com/atcoder"
JST = dt.timezone(dt.timedelta(hours=9))

RESULTS = {
    "self_ac": "自力 AC",
    "self_ac_slow": "自力 AC だが時間がかかった",
    "editorial_ac": "解説やヒントを見て AC",
    "unsolved": "未解決",
}

# 解くまでに AI から受けた考察のヒントのうち、一番深いもの
HINT_LEVELS = {
    0: "ヒントなし",
    1: "問いかけ (見落としている制約や観点に目を向けさせる)",
    2: "着眼点 (使う性質や言い換えを伝える)",
    3: "解法 (アルゴリズムの骨子を伝える)",
}

STUMBLES = ["知識不足", "考察", "実装", "バグ", "誤読"]

# 集計の軸になるので、ここにあるものだけを使う。足りなければここに足す。
TAGS = [
    "実装", "全探索", "bit全探索", "再帰・バックトラック", "半分全列挙", "貪欲", "ソート",
    "二分探索", "尺取り法", "累積和・imos", "座標圧縮", "グリッド",
    "DP", "bitDP", "桁DP", "区間DP", "木DP", "確率・期待値",
    "グラフ探索", "最短経路", "UnionFind", "最小全域木", "トポロジカルソート・DAG", "木", "LCA・ダブリング", "フロー",
    "スタック・キュー・deque", "優先度付きキュー", "set・map", "セグメント木・BIT", "遅延セグメント木", "平方分割",
    "文字列", "ハッシュ",
    "数学", "整数・素数", "mod演算", "組合せ・数え上げ", "包除原理", "行列累乗", "幾何",
    "主客転倒・寄与", "周期性", "構築", "ゲーム",
]


def today():
    return contest_guard.now().date()


def read_json(path, default):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        return default


def write_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, ensure_ascii=False, indent=1, sort_keys=True) + "\n", encoding="utf-8")


def out(data):
    json.dump(data, sys.stdout, ensure_ascii=False, indent=2)
    print()


def die(msg):
    sys.exit(f"practice.py: {msg}")


def attempts():
    if not ATTEMPTS.exists():
        return []
    return [json.loads(l) for l in ATTEMPTS.read_text(encoding="utf-8").splitlines() if l.strip()]


# ---- current ----

def atcoder_get(url):
    """atcoder.jp のページ。WSL では名前解決が続けて失敗することがあるので、間を空けてやり直す。"""
    for attempt in range(5):
        try:
            req = urllib.request.Request(url, headers={"User-Agent": "practice-log"})
            with urllib.request.urlopen(req, timeout=20) as res:
                return res.read().decode("utf-8", errors="replace")
        except urllib.error.HTTPError:
            raise  # 404 などはやり直しても変わらない
        except OSError:
            if attempt == 4:
                raise
            time.sleep(1 + attempt)


def refuse_if_running(url):
    """対象のコンテスト (contest_guard.TARGETS) で、まだ終わっていないものの問題なら断る。"""
    m = re.search(r"/contests/([^/]+)/", url or "")
    if not m:
        return
    cid = m.group(1)
    if not contest_guard.is_target(cid):
        return
    path = CACHE / "ended.json"
    ended = read_json(path, [])
    if cid in ended:
        return
    try:
        page = atcoder_get(f"https://atcoder.jp/contests/{cid}")
        times = re.findall(r'(?:startTime|endTime) = moment\("([^"]+)"\)', page)
        begin, end = (dt.datetime.fromisoformat(t) for t in times[:2])
    except (OSError, ValueError):
        # 確かめられないときは、コンテスト予定からの判定に従う
        blocked, reason = contest_guard.verdict()
        if blocked:
            die(reason)
        return
    if contest_guard.now() < end:
        die(f"{cid} はまだ終わっていない ({end.strftime('%Y-%m-%d %H:%M')} まで)。開催中のコンテストの問題は扱わない")
    write_json(path, sorted(ended + [cid]))


def problem_info(pid, url):
    """問題名と配点。難しさの目安の基本は配点 (AtCoder 公式の値で、いつでも取れる)。"""
    known = read_json(PROBLEMS, {})
    if pid in known or not url:
        return known.get(pid, {})
    try:
        page = atcoder_get(url)
    except OSError as e:
        print(f"問題ページを取れなかった ({e})。配点なしで続ける", file=sys.stderr)
        return {}
    info = {}
    m = re.search(r"<title>(.*?)</title>", page, re.S)
    if m:
        info["title"] = html.unescape(m.group(1)).strip()
    m = re.search(r"配点\s*[:：]\s*<var>\s*(\d+)\s*</var>", page)
    if m:
        info["points"] = int(m.group(1))
    if info:
        known[pid] = info
        write_json(PROBLEMS, known)
    return info


def ap_fetch(url):
    req = urllib.request.Request(url, headers={"Accept-Encoding": "gzip", "User-Agent": "practice-log"})
    with urllib.request.urlopen(req, timeout=10) as res:
        body = res.read()
        if res.headers.get("Content-Encoding") == "gzip":
            body = gzip.decompress(body)
    return json.loads(body)


def ap_sync():
    """AtCoder Problems から diff と自分の提出履歴を取る。取れなければ黙って手元の分で続ける。

    止まったり更新が遅れたりするサービスなので、ここで取ったものは「あれば使う」補助の情報に留める。
    """
    try:
        path = CACHE / "problem-models.json"
        if not path.exists() or time.time() - path.stat().st_mtime > 86400:
            write_json(path, ap_fetch(f"{AP}/resources/problem-models.json"))
        user = read_json(CONFIG, {}).get("user")
        if not user:
            return
        path = CACHE / "submissions.json"
        subs = read_json(path, [])
        while True:
            q = urllib.parse.urlencode({"user": user, "from_second": subs[-1]["epoch_second"] + 1 if subs else 0})
            page = ap_fetch(f"{AP}/atcoder-api/v3/user/submissions?{q}")
            subs += sorted(page, key=lambda s: s["epoch_second"])
            if len(page) < 500:
                break
            time.sleep(1)
        write_json(path, subs)
    except (OSError, ValueError) as e:
        print(f"AtCoder Problems から取れなかった ({e})。diff と提出履歴は手元にある分だけ使う", file=sys.stderr)


def ap_info(pid):
    """diff と提出履歴。無ければ None と空。"""
    diff = read_json(CACHE / "problem-models.json", {}).get(pid, {}).get("difficulty")
    if diff is not None and diff < 400:  # AtCoder Problems の表示と同じ補正
        diff = 400 / math.exp((400 - diff) / 400)
    subs = read_json(CACHE / "submissions.json", [])
    return {
        "difficulty": round(diff) if diff is not None else None,
        "submissions": [
            {"at": dt.datetime.fromtimestamp(s["epoch_second"], JST).strftime("%Y-%m-%d %H:%M"), "result": s["result"]}
            for s in subs if s["problem_id"] == pid
        ],
        "submissions_synced_until": dt.datetime.fromtimestamp(subs[-1]["epoch_second"], JST).strftime("%Y-%m-%d %H:%M") if subs else None,
    }


def solution_files():
    files = [p for p in ROOT.glob("*.cpp") if p.name != "template.cpp"]
    return sorted(files, key=lambda p: p.stat().st_mtime, reverse=True)


def prob_for(src):
    """CPH が保存した問題情報 (.cph/*.prob) のうち、このファイルのもの。"""
    for p in (ROOT / ".cph").glob(f".{src.name}_*.prob"):
        try:
            return json.loads(p.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            pass
    return {}


def task_id(url):
    m = re.search(r"/tasks/([A-Za-z0-9_]+)", url or "")
    return m.group(1) if m else None


def find_source(name):
    files = solution_files()
    if not name:
        if not files:
            die("ルートに解答 (.cpp) が無い")
        return files[0]
    stem = name.removesuffix(".cpp")
    for p in files:
        if p.stem == stem:
            return p
    for p in files:  # abc482_d のような問題 ID での指定
        if task_id(prob_for(p).get("url")) == stem or p.stem == stem.replace("_", ""):
            return p
    die(f"{name} に当たる解答がルートに無い")


def describe(src):
    text = src.read_text(encoding="utf-8", errors="replace")
    head = "\n".join(text.splitlines()[:3])
    prob = prob_for(src)
    url = prob.get("url")
    if not url:
        m = re.search(r"https://atcoder\.jp/contests/\S+/tasks/\S+", head)
        url = m.group(0) if m else None
    pid = task_id(url)
    if not pid:
        m = re.fullmatch(r"([a-z]+\d+)([a-z]\d?)", src.stem)
        if m:
            pid = f"{m.group(1)}_{m.group(2)}"
            url = f"https://atcoder.jp/contests/{m.group(1)}/tasks/{pid}"

    mtime = dt.datetime.fromtimestamp(src.stat().st_mtime, JST)
    started = minutes = None
    m = re.search(r"開始 (\d{4}-\d\d-\d\d \d\d:\d\d(?::\d\d)?) JST", head)
    if m:
        s = m.group(1)
        started = dt.datetime.strptime(s, "%Y-%m-%d %H:%M:%S" if s.count(":") == 2 else "%Y-%m-%d %H:%M").replace(tzinfo=JST)
        gap = (mtime - started).total_seconds() / 60
        if 0 <= gap <= 600:
            minutes = round(gap)

    refuse_if_running(url)
    info = problem_info(pid, url)
    return {
        "file": src.name,
        "problem": pid,
        "title": info.get("title") or prob.get("name"),
        "url": url,
        "editorial": f"{url}/editorial" if url else None,
        "points": info.get("points"),
        **ap_info(pid),
        "started": started.strftime("%Y-%m-%d %H:%M") if started else None,
        "last_saved": mtime.strftime("%Y-%m-%d %H:%M"),
        "minutes_until_last_save": minutes,
        "previous_attempts": [a for a in attempts() if a["problem"] == pid],
    }


def cmd_current(args):
    src = find_source(args.name)
    ap_sync()
    info = describe(src)
    info["other_recent_files"] = [p.name for p in solution_files() if p != src][:3]
    out(info)


# ---- editorial ----

def page_text(page, start='<h2 class="mt-1">', end="投稿日時:"):
    """ページのうち start から end までの本文。タグを外す。既定は解説ページ用。"""
    i = page.find(start)
    j = page.find(end, i)
    body = page[i if i >= 0 else 0 : j if j >= 0 else len(page)]
    body = re.sub(r"<(script|style)\b.*?</\1>", "", body, flags=re.S)
    body = re.sub(r"<(br|/p|/li|/h\d|/pre|/div|/tr)\b[^>]*>", "\n", body)
    body = html.unescape(re.sub(r"<[^>]+>", "", body))
    return re.sub(r"\n\s*\n+", "\n\n", body).strip()


def problem_url(name):
    stem = (name or "").removesuffix(".cpp")
    m = re.fullmatch(r"([a-z0-9]+)_([a-z0-9]+)", stem)
    if m and not any(p.stem == stem for p in solution_files()):  # 記録済みなどでルートに無い問題
        url = f"https://atcoder.jp/contests/{m.group(1)}/tasks/{stem}"
        refuse_if_running(url)
        return url
    url = describe(find_source(name))["url"]
    if not url:
        die("問題の URL がわからない")
    return url


def cmd_statement(args):
    url = problem_url(args.name)
    try:
        page = atcoder_get(f"{url}?lang=ja")
    except OSError as e:
        die(f"問題文を取れなかった ({e})")
    print(f"# {url}\n")
    print(page_text(page, start='<span class="h2">', end='<span class="lang-en">'))


def cmd_editorial(args):
    url = problem_url(args.name)
    contest = re.search(r"/contests/([^/]+)/", url).group(1)
    try:
        listing = atcoder_get(f"{url}/editorial?lang=ja")
        # 問題ごとの節 (コンテスト全体の解説より前) にある、公式のテキスト解説
        section = listing.split("コンテスト全体の解説")[0]
        links = re.findall(rf'label-default">公式</span>\s*<a href="(/contests/{contest}/editorial/\d+)"', section)
        if not links:
            die(f"公式のテキスト解説が見つからない ({url}/editorial)")
    except OSError as e:
        die(f"解説を取れなかった ({e})")
    got = 0
    for link in links[:2]:
        time.sleep(1)
        try:
            text = page_text(atcoder_get(f"https://atcoder.jp{link}?lang=ja"))
        except OSError as e:
            print(f"https://atcoder.jp{link} を取れなかった ({e})", file=sys.stderr)
            continue
        print(f"# https://atcoder.jp{link}\n\n{text}\n")
        got += 1
    if not got:
        die("解説を取れなかった")


# ---- record ----

def schedule(result, date, previous):
    """次の復習日と形 (resolve: 同じ問題を解き直す / similar: 類題を解く)。"""
    if result in ("editorial_ac", "unsolved"):
        return date + dt.timedelta(days=3), "resolve"
    if result == "self_ac_slow":
        return date + dt.timedelta(days=14), "similar"
    if previous and previous[-1].get("review_kind") == "resolve":
        return date + dt.timedelta(days=21), "similar"  # 解き直しに通った
    return None, None


def check_tags(tags):
    bad = [t for t in tags if t not in TAGS]
    if bad:
        die(f"知らないタグ {bad} (practice.py vocab で一覧。必要なら TAGS に足す)")


def archive(src, pid, date):
    """解答を log/code/<問題>/<日付>.cpp に移す。"""
    dest = LOG / "code" / pid / f"{date}.cpp"
    n = 2
    while dest.exists():
        dest = dest.with_name(f"{date}-{n}.cpp")
        n += 1
    dest.parent.mkdir(parents=True, exist_ok=True)
    shutil.move(src, dest)
    return dest


def cmd_record(args):
    rec = json.load(sys.stdin)
    for key in ("file", "problem", "result"):
        if not rec.get(key):
            die(f"{key} が無い")
    if rec["result"] not in RESULTS:
        die(f"result は {list(RESULTS)} のどれか")
    check_tags(rec.get("tags", []))
    bad = [t for t in rec.get("stumbles", []) if t not in STUMBLES]
    if bad:
        die(f"知らないつまずきの種類 {bad} ({STUMBLES} のどれか)")
    if rec.get("hint_level", 0) not in HINT_LEVELS:
        die(f"hint_level は {list(HINT_LEVELS)} のどれか")

    src = ROOT / rec["file"]
    if src.parent != ROOT or not src.is_file():
        die(f"{rec['file']} がルートに無い")
    refuse_if_running(describe(src)["url"])
    date = dt.date.fromisoformat(rec["date"]) if rec.get("date") else today()
    pid = rec["problem"]
    previous = [a for a in attempts() if a["problem"] == pid]

    if rec.get("next_review"):
        nxt, kind = dt.date.fromisoformat(rec["next_review"]), rec.get("review_kind") or "resolve"
    else:
        nxt, kind = schedule(rec["result"], date, previous)

    dest = archive(src, pid, date)
    if rec.get("tags"):
        db = read_json(TAGS_DB, {})
        db[pid] = rec["tags"]
        write_json(TAGS_DB, db)
    assigned = read_json(ASSIGNED, {})
    if pid in assigned:  # /next が類題として出した問題
        rec.setdefault("reviews", assigned.pop(pid))
        write_json(ASSIGNED, assigned)

    row = {
        "problem": pid,
        "title": rec.get("title"),
        "points": rec.get("points"),
        "difficulty": rec.get("difficulty"),
        "date": str(date),
        "result": rec["result"],
        "minutes": rec.get("minutes"),
        "tags": rec.get("tags", []),
        "stumbles": rec.get("stumbles", []),
        "hint_level": rec.get("hint_level", 0),
        "lessons": rec.get("lessons", []),
        "note": rec.get("note", ""),
        "analysis": rec.get("analysis", ""),
        "code": dest.relative_to(LOG).as_posix(),
        "next_review": str(nxt) if nxt else None,
        "review_kind": kind,
    }
    if rec.get("reviews"):  # この問題を類題として解いたことで復習が済む問題の ID
        row["reviews"] = rec["reviews"]
    with ATTEMPTS.open("a", encoding="utf-8") as f:
        f.write(json.dumps(row, ensure_ascii=False) + "\n")
    out(row)


# ---- due / next ----

def task_url(pid):
    return f"https://atcoder.jp/contests/{pid.rsplit('_', 1)[0]}/tasks/{pid}"


def due_reviews(day):
    rows = attempts()
    latest = {}
    for a in rows:
        latest[a["problem"]] = a
    due = []
    for a in latest.values():
        if not a.get("next_review") or dt.date.fromisoformat(a["next_review"]) > day:
            continue
        if a["review_kind"] == "similar" and any(
            b.get("reviews") == a["problem"] and b["date"] >= a["date"] for b in rows
        ):
            continue
        item = {k: a.get(k) for k in ("problem", "title", "points", "difficulty", "tags", "result", "hint_level", "date", "next_review", "review_kind")}
        item["url"] = task_url(a["problem"])
        item["days_overdue"] = (day - dt.date.fromisoformat(a["next_review"])).days
        due.append(item)
    return sorted(due, key=lambda a: a["next_review"])


def cmd_due(args):
    out(due_reviews(dt.date.fromisoformat(args.date) if args.date else today()))


def tried():
    """手を付けたことのある問題の ID (記録したもの、片づけたもの、解いている最中のもの、AC 済みのもの)。"""
    done = {a["problem"] for a in attempts()}
    code = LOG / "code"
    if code.is_dir():
        done |= {p.name for p in code.iterdir() if p.is_dir()}
    for src in solution_files():
        m = re.search(r"/tasks/([A-Za-z0-9_]+)", "\n".join(src.read_text(encoding="utf-8", errors="replace").splitlines()[:3]))
        pid = m.group(1) if m else task_id(prob_for(src).get("url"))
        if pid:
            done.add(pid)
    done |= {s["problem_id"] for s in read_json(CACHE / "submissions.json", []) if s["result"] == "AC"}
    done |= set(read_json(ASSIGNED, {}))
    return done


def latest_abc():
    """終わっている ABC のうち一番新しい回。コンテスト予定から、無ければ手元の記録から見立てる。"""
    upcoming = [int(c[3:]) for c in contest_guard.load()["contests"] if re.fullmatch(r"abc\d+", c)]
    if upcoming:
        return min(upcoming) - 1
    known = [int(m.group(1)) for p in tried() if (m := re.fullmatch(r"abc(\d+)_[a-z]", p))]
    return max(known, default=None)


def cmd_next(args):
    day = today()
    rows = attempts()
    by_letter, by_tag = {}, {}
    for a in rows[-60:]:
        m = re.fullmatch(r"abc\d+_([a-z])", a["problem"])
        if m:
            c = by_letter.setdefault(m.group(1), {"attempts": 0, "self_ac": 0, "self_ac_slow": 0, "editorial_ac": 0, "unsolved": 0})
            c["attempts"] += 1
            c[a["result"]] += 1
        for t in a.get("tags", []):
            c = by_tag.setdefault(t, {"attempts": 0, "clean": 0})
            c["attempts"] += 1
            c["clean"] += a["result"] == "self_ac"
    letters = {}
    for pid in tried():
        m = re.fullmatch(r"abc\d+_([a-z])", pid)
        if m:
            letters[m.group(1)] = letters.get(m.group(1), 0) + 1
    out({
        "today": str(day),
        "due": due_reviews(day),
        "recent_by_letter": dict(sorted(by_letter.items())),
        "recent_by_tag": by_tag,
        "tried_by_letter": dict(sorted(letters.items())),
        "recorded_attempts": len(rows),
        "latest_abc": latest_abc(),
    })


def cmd_candidates(args):
    import random
    if args.tag:
        check_tags([args.tag])
    last = latest_abc()
    if last is None:
        die("ABC の最新回がわからない (python3 tools/contest_guard.py status で予定を取ってから)")
    done, db = tried(), read_json(TAGS_DB, {})
    pool = [f"abc{n}_{args.letter}" for n in range(max(last - args.span + 1, 126), last + 1)]
    pool = [p for p in pool if p not in done]
    random.shuffle(pool)
    if args.tag:  # 分野がわかっていて合うものを先に、わかっていないものを後に。合わないとわかっているものは出さない
        pool = [p for p in pool if args.tag in db.get(p, [])] + [p for p in pool if p not in db]
    out([{"problem": p, "url": task_url(p), "tags": db.get(p)} for p in pool[: args.count]])


def cmd_tag(args):
    check_tags(args.tags)
    db = read_json(TAGS_DB, {})
    db[args.problem] = args.tags
    write_json(TAGS_DB, db)


def cmd_assign(args):
    assigned = read_json(ASSIGNED, {})
    assigned[args.problem] = args.reviews
    write_json(ASSIGNED, assigned)


def cmd_archive(args):
    if not args.all and not args.names:
        die("片づける解答の名前か --all を指定する")
    moved = []
    for src in solution_files() if args.all else [find_source(n) for n in args.names]:
        head = "\n".join(src.read_text(encoding="utf-8", errors="replace").splitlines()[:3])
        m = re.search(r"https://atcoder\.jp/contests/\S+/tasks/([A-Za-z0-9_]+)", head)
        pid = m.group(1) if m else task_id(prob_for(src).get("url"))
        if not pid:
            print(f"{src.name}: AtCoder の問題とわからないので残す", file=sys.stderr)
            continue
        date = dt.datetime.fromtimestamp(src.stat().st_mtime, JST).date()
        name = src.name
        moved.append({"file": name, "to": archive(src, pid, date).relative_to(ROOT).as_posix()})
    out(moved)


def cmd_remind(args):
    """起動時のフック。期限が来た復習があれば、ユーザーと Claude の両方に知らせる。何があっても起動は邪魔しない。"""
    try:
        due = due_reviews(today())
        if not due:
            return
        names = "、".join(a["problem"] for a in due[:5]) + (" ほか" if len(due) > 5 else "")
        msg = f"復習期限が来ている問題: {len(due)} 問 ({names})。/next で今日のメニューを出せます。"
        print(json.dumps({
            "systemMessage": msg,
            "hookSpecificOutput": {"hookEventName": "SessionStart", "additionalContext": msg},
        }, ensure_ascii=False))
    except Exception:
        pass


def cmd_vocab(args):
    out({"results": RESULTS, "hint_levels": HINT_LEVELS, "stumbles": STUMBLES, "tags": TAGS})


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("current"); p.add_argument("name", nargs="?"); p.set_defaults(fn=cmd_current)
    p = sub.add_parser("statement"); p.add_argument("name", nargs="?"); p.set_defaults(fn=cmd_statement)
    p = sub.add_parser("editorial"); p.add_argument("name", nargs="?"); p.set_defaults(fn=cmd_editorial)
    p = sub.add_parser("record"); p.set_defaults(fn=cmd_record)
    p = sub.add_parser("due"); p.add_argument("--date"); p.set_defaults(fn=cmd_due)
    p = sub.add_parser("next"); p.set_defaults(fn=cmd_next)
    p = sub.add_parser("candidates"); p.add_argument("letter", choices=list("abcdefg")); p.add_argument("--tag")
    p.add_argument("--count", type=int, default=6); p.add_argument("--span", type=int, default=200); p.set_defaults(fn=cmd_candidates)
    p = sub.add_parser("tag"); p.add_argument("problem"); p.add_argument("tags", nargs="+"); p.set_defaults(fn=cmd_tag)
    p = sub.add_parser("assign"); p.add_argument("problem"); p.add_argument("reviews"); p.set_defaults(fn=cmd_assign)
    p = sub.add_parser("archive"); p.add_argument("names", nargs="*"); p.add_argument("--all", action="store_true"); p.set_defaults(fn=cmd_archive)
    p = sub.add_parser("remind"); p.set_defaults(fn=cmd_remind)
    p = sub.add_parser("vocab"); p.set_defaults(fn=cmd_vocab)
    args = ap.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
