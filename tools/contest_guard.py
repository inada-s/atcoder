#!/usr/bin/env python3
"""AtCoder のコンテスト開催中は、このリポジトリで Claude Code を使えなくする。

.claude/settings.json のフックから呼ばれる (入力を送る前と、ツールを実行する前)。
開催中なら理由を stderr に出して終了コード 2 で終わる。Claude Code はそれを見て入力やツール実行を止める。

  contest_guard.py            フックとして動く (開催中なら 2、そうでなければ 0)
  contest_guard.py status     いまの判定と、手元にある対象コンテストの予定を表示する

止める対象は下の TARGETS で決める (いまは ABC だけ)。

AtCoder は開催中のコンテストで生成 AI を使うことを禁じている。うっかり使わないよう、
モデルの判断に任せず、ここで機械的に止める。

予定は https://atcoder.jp/contests/ から取り、log/.cache/contests.json に貯める。予定は何週間も
先まで載るので、取り直せないときは手元の予定で判定する。手元の予定が古すぎて、かつ取り直せない
ときは、開催中でないと言い切れないので止める。
"""
import datetime as dt
import json
import os
import re
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CACHE = ROOT / "log" / ".cache" / "contests.json"
URL = "https://atcoder.jp/contests/?lang=ja"
JST = dt.timezone(dt.timedelta(hours=9))

# 止める対象のコンテスト。コンテスト ID (URL の atcoder.jp/contests/<ID>) 全体に当てる正規表現。
# 出るコンテストが増えたら足す。例: r"arc\d+"、r"agc\d+"、r"awc\d+"
TARGETS = [
    r"abc\d+",
]

REFRESH = 6 * 3600        # 予定を取り直す間隔
RETRY = 600               # 取り直しに失敗したあと、次に試すまでの間隔
STALE = 7 * 86400         # これより古い予定しか無く、取り直せもしないなら止める


def is_target(cid):
    return any(re.fullmatch(pattern, cid) for pattern in TARGETS)


def now():
    fake = os.environ.get("CONTEST_GUARD_TEST_NOW")  # 動作確認用。例: 2026-12-20T21:30:00+09:00
    return dt.datetime.fromisoformat(fake) if fake else dt.datetime.now(JST)


def fetch():
    for attempt in range(3):
        try:
            req = urllib.request.Request(URL, headers={"User-Agent": "practice-log"})
            with urllib.request.urlopen(req, timeout=8) as res:
                return res.read().decode("utf-8", errors="replace")
        except urllib.error.HTTPError:
            raise
        except OSError:
            if attempt == 2:
                raise
            time.sleep(1)


def parse(page):
    """開催中・予定・デイリーの表から {コンテスト ID: [開始, 終了]} を作る。"""
    found = {}
    for table in re.findall(r'id="contest-table-(?:action|upcoming|daily)".*?</table>', page, flags=re.S):
        for row in re.findall(r"<tr>.*?</tr>", table, flags=re.S):
            start = re.search(r"<time[^>]*>([^<]+)</time>", row)
            cid = re.search(r'href="/contests/([^"/?]+)"', row)
            length = re.search(r'<td class="text-center">(\d+):(\d\d)</td>', row)
            if not (start and cid and length):
                continue
            begin = dt.datetime.strptime(start.group(1).strip(), "%Y-%m-%d %H:%M:%S%z")
            seconds = int(length.group(1)) * 3600 + int(length.group(2)) * 60
            end = begin + dt.timedelta(seconds=seconds)
            found[cid.group(1)] = [begin.isoformat(), end.isoformat()]
    return found


def load():
    try:
        return json.loads(CACHE.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {"fetched": 0, "tried": 0, "contests": {}}


def schedule():
    """手元の予定。古ければ取り直す。"""
    data = load()
    t = time.time()
    if t - data["fetched"] > REFRESH and t - data.get("tried", 0) > RETRY:
        data["tried"] = t
        try:
            fresh = parse(fetch())
            if fresh:  # 表を読めなかったとき (ページの作りが変わったなど) は手元の予定を残す
                current = now()
                kept = {c: w for c, w in data["contests"].items() if dt.datetime.fromisoformat(w[1]) > current}
                data = {"fetched": t, "tried": t, "contests": {**kept, **fresh}}
        except OSError:
            pass
        try:
            CACHE.parent.mkdir(parents=True, exist_ok=True)
            CACHE.write_text(json.dumps(data, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
        except OSError:
            pass
    return data


def verdict():
    """(止めるか, 理由)"""
    data = schedule()
    current = now()
    running = [
        (cid, dt.datetime.fromisoformat(end))
        for cid, (begin, end) in data["contests"].items()
        if is_target(cid) and dt.datetime.fromisoformat(begin) <= current < dt.datetime.fromisoformat(end)
    ]
    if running:
        names = "、".join(cid for cid, _ in running)
        until = max(end for _, end in running).astimezone(JST).strftime("%H:%M")
        return True, f"AtCoder のコンテスト ({names}) が開催中です。{until} に終わるまで、このリポジトリでは Claude Code を使えません。"
    if time.time() - data["fetched"] > STALE:
        return True, "AtCoder のコンテスト予定を 7 日以上取れていないので、開催中でないと確かめられません。ネットワークを確かめてからやり直してください (python3 tools/contest_guard.py status で様子を見られます)。"
    return False, ""


def main():
    if sys.argv[1:] == ["status"]:
        blocked, reason = verdict()
        data = load()
        print("判定:", reason if blocked else "開催中のコンテストは無い")
        fetched = dt.datetime.fromtimestamp(data["fetched"], JST).strftime("%Y-%m-%d %H:%M") if data["fetched"] else "なし"
        print("予定を取った時刻:", fetched)
        print("対象:", " ".join(TARGETS))
        for cid, (begin, end) in sorted(data["contests"].items(), key=lambda kv: kv[1]):
            if is_target(cid):
                print(f"  {begin[:16].replace('T', ' ')} 〜 {end[11:16]}  {cid}")
        return 2 if blocked else 0
    blocked, reason = verdict()
    if blocked:
        print(reason, file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
