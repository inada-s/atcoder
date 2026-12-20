#!/usr/bin/env python3
"""問題ページの「入力」の書式とサンプルから、入力を読むコードを作って解答ファイルに差し込む。

  python3 tools/gen_input.py <解答の .cpp>     # solve の中に差し込む (古いテンプレートの解答は main の中)
  python3 tools/gen_input.py <問題の URL>      # 標準出力に出すだけ

- 問題の URL は .cpp の 1 行目のコメント (テンプレートが書く) から取る。
- 変数名は問題文の書式のまま (N は N、query の中の u は u)。C++ の予約語などと重なるときだけ末尾に _ を付ける。
- 型はサンプルと問題文から決める。整数は ll、小数は double、問題文に「文字列」とある変数やサンプルに数字以外が来る変数は string。
- 読めない書式に当たったら、そこから下は書式をコメントで残す (推測では書かない)。
- 生成 AI は使わない。ページを決まった規則で読むだけなので、コンテスト中にも使える。
"""
import hashlib
import html
import json
import re
import sys
import time
import urllib.request
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


# ---------------------------------------------------------------- ページを取る


def fetch(url: str) -> str:
    """WSL では名前解決がときどき失敗するので、間を空けてやり直す。"""
    for attempt in range(4):
        try:
            req = urllib.request.Request(url, headers={"User-Agent": "gen-input"})
            with urllib.request.urlopen(req, timeout=20) as res:
                return res.read().decode("utf-8")
        except Exception as e:  # noqa: BLE001
            if attempt == 3:
                raise SystemExit(f"error: {url} を取れませんでした ({e})")
            time.sleep(2)
    raise AssertionError


def japanese_part(page: str) -> str:
    if '<span class="lang-ja">' in page:
        return page.split('<span class="lang-ja">', 1)[1].split('<span class="lang-en">', 1)[0]
    return page


def input_pres(ja: str) -> list[str]:
    m = re.search(r"<h3>\s*入力\s*</h3>(.*?)</section>", ja, re.S)
    if not m:
        raise SystemExit("error: 問題ページに「入力」の節が見つかりません")
    return re.findall(r"<pre[^>]*>(.*?)</pre>", m.group(1), re.S)


def samples(ja: str) -> list[str]:
    pres = re.findall(r"<h3>\s*入力例\s*\d*\s*</h3>\s*<pre[^>]*>(.*?)</pre>", ja, re.S)
    return [html.unescape(re.sub(r"<[^>]+>", "", p)) for p in pres]


def string_names(ja: str) -> set[str]:
    """問題文で「X は…文字列」と書かれている変数 X (「は」の直前の変数) を集める。"""
    text = re.sub(r"<var>(.*?)</var>", lambda m: "\x01" + m.group(1) + "\x02", ja, flags=re.S)
    text = html.unescape(re.sub(r"<[^>]+>", "\n", text))
    names = set()
    for sentence in re.split(r"[。\n]", text):
        if "文字列" not in sentence:
            continue
        for m in re.finditer(r"\x01(.*?)\x02\s*は", sentence):
            a = parse_atoms(m.group(1))
            if a and a[0][0] == "var":
                names.add(a[0][1])
    return names


# ---------------------------------------------------------------- 書式を読む

SEP = ("sep",)
DOTS = ("dots",)
VDOTS_WORDS = {".", ":", "⋮", "︙", "…", "...", "\\vdots"}


def normalize(tex: str) -> str:
    tex = html.unescape(tex)
    # \mathrm{query} → query など (書体の指定を外す)
    for _ in range(3):
        tex = re.sub(r"\\(?:mathrm|text|rm|mathit|textrm|textit|operatorname|texttt|mathtt|mathsf)\s*\{([^{}]*)\}", r"\1", tex)
    tex = re.sub(r"\{\\rm\s+([^{}]*)\}", r"\1", tex)
    return tex


ATOM_RE = re.compile(
    r"""
      (?P<ws>\s+)
    | (?P<sep>\x00)
    | (?P<dots>\\[lcv]?dots\b|\\ddots\b|\.\.\.|…|⋮|︙)
    | (?P<var>(?:\\(?!dots|ldots|cdots|vdots|ddots)[A-Za-z]+|[A-Za-z][A-Za-z0-9]*)'*)
      (?:_\{(?P<i1>[^{}]*)\}|_(?P<i2>[A-Za-z0-9])|(?P<br>(?:\[[^\]]*\])+))?
    | (?P<num>\d+)
    | (?P<other>.)
    """,
    re.X,
)


def parse_atoms(tex: str) -> list[tuple]:
    """<var> の中身を ('var', 名前, 添字のリスト) / ('num', n) / DOTS / SEP / ('other', 文字) に分ける。"""
    tex = normalize(tex)
    tex = re.sub(r"\\[ ,;:!]|~|\\q?quad\b", "\x00", tex)  # 明示した空白は区切り
    out = []
    for m in ATOM_RE.finditer(tex):
        kind = m.lastgroup if m.group("var") is None else "var"
        if m.group("ws"):
            continue
        if m.group("sep") is not None:
            out.append(SEP)
        elif m.group("dots"):
            out.append(DOTS)
        elif m.group("var") is not None:
            name = m.group("var").lstrip("\\")
            if m.group("i1") is not None:
                idx = [s.strip() for s in m.group("i1").split(",")]
            elif m.group("i2") is not None:
                idx = [m.group("i2")]
            elif m.group("br"):
                idx = [s.strip() for s in re.findall(r"\[([^\]]*)\]", m.group("br"))]
            else:
                idx = None
            out.append(("var", name, idx))
        elif m.group("num"):
            out.append(("num", int(m.group("num"))))
        else:
            out.append(("other", m.group(0)))
        del kind
    return out


@dataclass
class Item:
    kind: str  # scalar / elem / concat / lit / dots / unknown
    name: str = ""
    idx: list = field(default_factory=list)  # elem: 添字, concat: 添字のリストのリスト
    value: int = 0


def group_to_item(atoms: list[tuple]) -> Item:
    if atoms == [DOTS]:
        return Item("dots")
    if len(atoms) == 1:
        a = atoms[0]
        if a[0] == "num":
            return Item("lit", value=a[1])
        if a[0] == "var":
            return Item("scalar", a[1]) if a[2] is None else Item("elem", a[1], a[2])
        if a[0] == "other" and a[1] in VDOTS_WORDS:
            return Item("dots")
        return Item("unknown")
    vars_ = [a for a in atoms if a[0] == "var"]
    if vars_ and all(a[0] == "var" or a == DOTS for a in atoms) and DOTS in atoms:
        names = {a[1] for a in vars_}
        if len(names) == 1 and all(a[2] is not None for a in vars_):
            return Item("concat", vars_[0][1], [a[2] for a in vars_])
    return Item("unknown")


def line_items(line: str) -> list[Item]:
    line = line.replace("</var><var>", "")
    items = []
    for part in re.split(r"(<var>.*?</var>)", line, flags=re.S):
        if part.startswith("<var>"):
            cur = []
            for a in parse_atoms(part[5:-6]):
                if a == SEP:
                    if cur:
                        items.append(group_to_item(cur))
                    cur = []
                else:
                    cur.append(a)
            if cur:
                items.append(group_to_item(cur))
        else:
            text = html.unescape(re.sub(r"<[^>]+>", "", part))
            for w in text.split():
                items.append(Item("dots") if w in VDOTS_WORDS else group_to_item(parse_atoms(w)))
    return items


# 1 行の中身 (fields)。kind は scalar / str (1 文字ずつ書かれた文字列) / lit / harr (横に並ぶ配列)
# / elem / row (2 次元の 1 行、空白区切り) / rowstr (2 次元の 1 行、空白なし)
@dataclass
class Field:
    kind: str
    name: str = ""
    row: str = ""  # elem / row / rowstr: 縦に動く添字
    first: str = ""  # harr / row: 横に動く添字の最初と最後
    last: str = ""
    value: int = 0


class Unsupported(Exception):
    pass


def line_fields(items: list[Item]) -> list[Field]:
    fields = []
    i = 0
    while i < len(items):
        it = items[i]
        if it.kind == "scalar":
            fields.append(Field("scalar", it.name))
        elif it.kind == "lit":
            fields.append(Field("lit", value=it.value))
        elif it.kind == "concat":
            if all(len(x) == 1 for x in it.idx):
                fields.append(Field("str", it.name))
            elif all(len(x) == 2 for x in it.idx) and len({x[0] for x in it.idx}) == 1:
                fields.append(Field("rowstr", it.name, row=it.idx[0][0]))
            else:
                raise Unsupported
        elif it.kind == "elem":
            j = i
            while j + 1 < len(items) and (
                items[j + 1].kind == "dots"
                or (items[j + 1].kind == "elem" and items[j + 1].name == it.name and len(items[j + 1].idx) == len(it.idx))
            ):
                j += 1
            run = items[i : j + 1]
            elems = [x for x in run if x.kind == "elem"]
            if run[-1].kind == "dots":
                raise Unsupported
            if len(run) == 1:
                if len(it.idx) != 1:
                    raise Unsupported
                fields.append(Field("elem", it.name, row=it.idx[0]))
            elif len(it.idx) == 1:
                fields.append(Field("harr", it.name, first=elems[0].idx[0], last=elems[-1].idx[0]))
            elif len(it.idx) == 2 and len({x.idx[0] for x in elems}) == 1:
                fields.append(Field("row", it.name, row=it.idx[0], first=elems[0].idx[1], last=elems[-1].idx[1]))
            else:
                raise Unsupported
            i = j
        else:
            raise Unsupported
        i += 1
    return fields


@dataclass
class Stmt:
    kind: str  # line / vgroup / loop
    fields: list = field(default_factory=list)
    length: dict = field(default_factory=dict)  # vgroup / loop: 行数 (多項式)
    subs: list = field(default_factory=list)  # loop: [(種類の番号 or None, [Stmt])]
    src: list = field(default_factory=list)  # 元の書式の行 (コメント用)


def strip_tags(s: str) -> str:
    s = s.replace("</var><var>", "")
    s = re.sub(r"</?var>", "", s)
    return html.unescape(re.sub(r"<[^>]+>", "", s)).strip()


def parse_format(pre: str, extra: list[str], sub: bool = False) -> tuple[list[Stmt], list[str]]:
    """書式の <pre> を文の並びにする。読めなかった行から下は 2 つ目の戻り値 (元の書式) に入る。"""
    raw = [ln for ln in pre.split("\n") if ln.strip()]
    lines = []
    for ln in raw:
        items = line_items(ln)
        if items and all(x.kind == "dots" for x in items):
            lines.append(("vdots", None, ln))
        else:
            try:
                lines.append(("fields", line_fields(items), ln))
            except Unsupported:
                lines.append(("bad", None, ln))
    stmts: list[Stmt] = []
    i = 0
    while i < len(lines):
        kind, fields, src = lines[i]
        rest = [strip_tags(x[2]) for x in lines[i:]]
        if kind != "fields":
            return stmts, rest
        lit_ok = sub and not stmts  # クエリの書式の先頭の種類番号 (1 x y の 1)
        if all(f.kind in ("scalar", "str", "harr") or (f.kind == "lit" and lit_ok and j == 0) for j, f in enumerate(fields)):
            stmts.append(Stmt("line", fields, src=[src]))
            i += 1
            continue
        if not all(f.kind in ("elem", "row", "rowstr") for f in fields) or len({f.row for f in fields}) != 1:
            return stmts, rest
        sig = [(f.kind, f.name, f.first, f.last) for f in fields]
        rows, k, dots = [fields[0].row], i + 1, False
        while k < len(lines):
            if lines[k][0] == "vdots":
                dots = True
                k += 1
                continue
            if lines[k][0] == "fields" and [(f.kind, f.name, f.first, f.last) for f in lines[k][1]] == sig and len({f.row for f in lines[k][1]}) == 1:
                rows.append(lines[k][1][0].row)
                k += 1
                continue
            break
        while lines[k - 1][0] == "vdots":  # 末尾の ⋮ は含めない
            k -= 1
        if len(rows) == 1 and not dots:
            return stmts, rest
        length = poly_add(poly_sub(parse_poly(rows[-1]), parse_poly(rows[0])), {(): 1})
        group = Stmt("vgroup", fields, length=length, src=[x[2] for x in lines[i:k]])
        if len(fields) == 1 and fields[0].kind == "elem" and len(fields[0].name) > 1 and extra:
            # query_i, case_i: 中身の書式は後ろの <pre> にある
            subs = []
            for p in extra:
                sub, rest2 = parse_format(p, [], sub=True)
                if rest2 or not sub:
                    return stmts, rest
                head = sub[0]
                if head.kind == "line" and head.fields and head.fields[0].kind == "lit":
                    head = Stmt("line", head.fields[1:], src=head.src)
                    subs.append((sub[0].fields[0].value, ([head] if head.fields else []) + sub[1:]))
                else:
                    subs.append((None, sub))
            if any(t is None for t, _ in subs) and len(subs) != 1:
                return stmts, rest
            group = Stmt("loop", fields, length=length, subs=subs, src=group.src)
        stmts.append(group)
        i = k
    return stmts, []


# ---------------------------------------------------------------- 添字の式 (N-1, 2N, NM など)


def parse_poly(s: str) -> dict:
    """添字の式を {(変数, ...): 係数} にする。読めなければ Unsupported。"""
    s = normalize(s).replace(" ", "").replace("\\times", "*").replace("\\cdot", "*")
    toks = re.findall(r"\d+|[A-Za-z]+|[+\-*]", s)
    if "".join(toks) != s or not toks:
        raise Unsupported
    poly: dict = {}
    sign, coef, names, empty = 1, 1, [], True
    for t in toks + ["+"]:
        if t in "+-":
            if not empty:
                key = tuple(sorted(names))
                poly[key] = poly.get(key, 0) + sign * coef
            elif t == "+" and poly:
                raise Unsupported
            sign, coef, names, empty = (1 if t == "+" else -1), 1, [], True
        elif t == "*":
            continue
        elif t.isdigit():
            coef *= int(t)
            empty = False
        else:
            names += [t] if len(t) == 1 or t in KNOWN_NAMES else list(t)
            empty = False
    poly = {k: v for k, v in poly.items() if v}
    for k in poly:
        LENGTH_NAMES.update(k)
    return poly


def poly_add(a: dict, b: dict) -> dict:
    r = dict(a)
    for k, v in b.items():
        r[k] = r.get(k, 0) + v
    return {k: v for k, v in r.items() if v}


def poly_sub(a: dict, b: dict) -> dict:
    return poly_add(a, {k: -v for k, v in b.items()})


def poly_eval(p: dict, env: dict) -> int:
    total = 0
    for k, v in p.items():
        for n in k:
            if n not in env:
                raise SimError(f"{n} の値がわからない")
            v *= env[n]
        total += v
    return total


def poly_cpp(p: dict, names: dict) -> str:
    terms = sorted(p.items(), key=lambda kv: (len(kv[0]) == 0, kv[0]))
    out = ""
    for k, v in terms:
        body = " * ".join([str(abs(v))] * (abs(v) != 1 or not k) + [names.get(n, n) for n in k])
        if not out:
            out = ("-" if v < 0 else "") + body
        else:
            out += (" - " if v < 0 else " + ") + body
    return out or "0"


KNOWN_NAMES: set[str] = set()
LENGTH_NAMES: set[str] = set()  # 長さに使われる変数 (必ず整数)


# ---------------------------------------------------------------- サンプルで型を決める


class SimError(Exception):
    pass


RANK = {"ll": 0, "double": 1, "string": 2}


def classify(tok: str) -> str:
    if re.fullmatch(r"[+-]?\d+", tok):
        digits = tok.lstrip("+-")
        return "string" if (len(digits) > 1 and digits[0] == "0") or len(digits) > 19 else "ll"
    if re.fullmatch(r"[+-]?\d*\.\d+", tok):
        return "double"
    return "string"


def simulate(stmts: list[Stmt], toks: list[str], pos: int, env: dict, types: dict) -> int:
    def take() -> str:
        nonlocal pos
        if pos >= len(toks):
            raise SimError("サンプルの入力が足りない")
        pos += 1
        return toks[pos - 1]

    def see(name: str, tok: str) -> None:
        t = classify(tok)
        if RANK[t] > RANK[types.get(name, "ll")]:
            types[name] = t
        if t == "ll":
            env[name] = int(tok)

    for s in stmts:
        if s.kind == "line":
            for f in s.fields:
                if f.kind == "scalar":
                    see(f.name, take())
                elif f.kind == "str":
                    take()
                elif f.kind == "harr":
                    for _ in range(poly_eval(hlen(f), env)):
                        see(f.name, take())
        elif s.kind == "vgroup":
            for _ in range(poly_eval(s.length, env)):
                for f in s.fields:
                    if f.kind == "row":
                        for _ in range(poly_eval(hlen(f), env)):
                            see(f.name, take())
                    else:
                        see(f.name, take()) if f.kind == "elem" else take()
        elif s.kind == "loop":
            for _ in range(poly_eval(s.length, env)):
                if s.subs[0][0] is None:
                    pos = simulate(s.subs[0][1], toks, pos, env, types)
                    continue
                t = take()
                sub = [b for v, b in s.subs if str(v) == t]
                if not sub:
                    raise SimError(f"クエリの種類 {t} が書式に無い")
                pos = simulate(sub[0], toks, pos, env, types)
    return pos


def hlen(f: Field) -> dict:
    return poly_add(poly_sub(parse_poly(f.last), parse_poly(f.first)), {(): 1})


# ---------------------------------------------------------------- コードを書く

RESERVED = set(
    """alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t char32_t class
    compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield decltype default
    delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long
    mutable namespace new noexcept not not_eq nullptr operator or or_eq private protected public register
    reinterpret_cast requires return short signed sizeof static static_assert static_cast struct switch template this
    thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while xor
    xor_eq ll rep main std cin cout cerr endl vector string pair map set y0 y1 yn j0 j1 jn max min abs swap gcd lcm
    sort size count find index next prev hash less greater array queue stack deque list tuple get begin end data
    exp log pow sqrt floor ceil round div rank time move""".split()
)


def all_names(stmts: list[Stmt]) -> list[str]:
    out = []
    for s in stmts:
        for f in s.fields if s.kind != "loop" else []:  # loop の fields は query_i そのもの (変数ではない)
            if f.name:
                out.append(f.name)
        for _, sub in s.subs:
            out += all_names(sub)
    return out


def make_names(names: list[str]) -> dict:
    return {n: n + "_" if n in RESERVED else n for n in set(names)}


class Gen:
    def __init__(self, names: dict, types: dict, strings: set):
        self.names, self.types, self.strings = names, types, strings
        self.out: list[str] = []
        self.used = set(names.values())

    def fresh(self, *cands: str) -> str:
        for c in cands + tuple(f"{cands[0]}{k}" for k in range(2, 100)):
            if c not in self.used:
                self.used.add(c)
                return c
        raise AssertionError

    def release(self, v: str) -> None:
        self.used.discard(v)

    def type_of(self, f: Field) -> str:
        if f.kind in ("str", "rowstr"):
            return "string"
        if f.name in LENGTH_NAMES:
            return "ll"
        if f.name in self.strings:
            return "string"
        return self.types.get(f.name, "ll")

    def emit(self, depth: int, s: str) -> None:
        self.out.append("    " * depth + s)

    def decl(self, depth: int, decls: list[tuple[str, str]]) -> None:
        """[(型, 宣言子)] を、型ごとにまとめて宣言する (出てきた順)。"""
        order: dict = {}
        for t, d in decls:
            order.setdefault(t, []).append(d)
        for t, ds in order.items():
            self.emit(depth, f"{t} {', '.join(ds)};")

    def stmts(self, stmts: list[Stmt], depth: int) -> None:
        for s in stmts:
            getattr(self, s.kind)(s, depth)

    def line(self, s: Stmt, depth: int) -> None:
        pending: list[Field] = []

        def flush() -> None:
            if pending:
                self.decl(depth, [(self.type_of(f), self.names[f.name]) for f in pending])
                self.emit(depth, "cin >> " + " >> ".join(self.names[f.name] for f in pending) + ";")
                pending.clear()

        for f in s.fields:
            if f.kind in ("scalar", "str"):
                pending.append(f)
            else:  # harr
                flush()
                n, ln = self.names[f.name], poly_cpp(hlen(f), self.names)
                i = self.fresh("i", "j", "k")
                self.emit(depth, f"vector<{self.type_of(f)}> {n}({ln});")
                self.emit(depth, f"rep({i}, {ln}) cin >> {n}[{i}];")
                self.release(i)
        flush()

    def vgroup(self, s: Stmt, depth: int) -> None:
        ln = poly_cpp(s.length, self.names)
        decls = []
        for f in s.fields:
            n = self.names[f.name]
            if f.kind == "row":
                t = self.type_of(f)
                decls.append((f"vector<vector<{t}>>", f"{n}({ln}, vector<{t}>({poly_cpp(hlen(f), self.names)}))"))
            else:
                decls.append((f"vector<{self.type_of(f)}>", f"{n}({ln})"))
        self.decl(depth, decls)
        i = self.fresh("i", "j", "k")
        parts: list[str] = []
        chain: list[str] = []
        for f in s.fields:
            n = self.names[f.name]
            if f.kind == "row":
                if chain:
                    parts.append("cin >> " + " >> ".join(chain) + ";")
                    chain = []
                j = self.fresh("j", "k", "l")
                parts.append(f"rep({j}, {poly_cpp(hlen(f), self.names)}) cin >> {n}[{i}][{j}];")
                self.release(j)
            else:
                chain.append(f"{n}[{i}]")
        if chain:
            parts.append("cin >> " + " >> ".join(chain) + ";")
        if len(parts) == 1:
            self.emit(depth, f"rep({i}, {ln}) {parts[0]}")
        else:
            self.emit(depth, f"rep({i}, {ln}) {{")
            for p in parts:
                self.emit(depth + 1, p)
            self.emit(depth, "}")
        self.release(i)

    def loop(self, s: Stmt, depth: int) -> None:
        typed = s.subs[0][0] is not None
        is_case = s.fields[0].name.lower() in ("case", "testcase", "test")
        i = self.fresh("tc" if is_case else "qi", "qj", "tc2")
        self.emit(depth, f"rep({i}, {poly_cpp(s.length, self.names)}) {{")
        if not typed:
            self.stmts(s.subs[0][1], depth + 1)
        else:
            t = self.fresh("t", "type", "kind")
            self.emit(depth + 1, f"int {t};")
            self.emit(depth + 1, f"cin >> {t};")
            for k, (v, sub) in enumerate(s.subs):
                self.emit(depth + 1, ("if" if k == 0 else "} else if") + f" ({t} == {v}) {{")
                self.stmts(sub, depth + 2)
            self.emit(depth + 1, "}")
            self.release(t)
        self.emit(depth, "}")
        self.release(i)


# ---------------------------------------------------------------- 全体


def generate(page: str) -> tuple[list[str], list[str]]:
    """(コード, 警告) を返す。"""
    ja = japanese_part(page)
    pres = input_pres(ja)
    if not pres:
        raise SystemExit("error: 入力の書式 (<pre>) が見つかりません")
    KNOWN_NAMES.clear()
    LENGTH_NAMES.clear()
    # 添字の式で NM を N*M と読むために、単独で出てくる変数名を先に集める
    for p in pres:
        for ln in p.split("\n"):
            for it in line_items(ln):
                if it.kind == "scalar":
                    KNOWN_NAMES.add(it.name)
    try:
        stmts, rest = parse_format(pres[0], pres[1:])
    except Unsupported:
        stmts, rest = [], [strip_tags(x) for x in pres[0].split("\n") if x.strip()]
    warnings = []
    types: dict = {}
    for k, sample in enumerate(samples(ja), 1):
        toks = sample.split()
        try:
            pos = simulate(stmts, toks, 0, {}, types)
            if pos < len(toks) and not rest:
                raise SimError(f"サンプルの入力が {len(toks) - pos} 個余る")
        except (SimError, Unsupported) as e:
            warnings.append(f"入力例 {k} が書式と合いませんでした ({e})。型が違うかもしれません")
    names = make_names(all_names(stmts))
    gen = Gen(names, types, string_names(ja))
    gen.stmts(stmts, 0)
    code = gen.out
    if rest:
        code += ["// TODO: ここから下の入力は自動で作れなかったので手で書く"] + [f"//   {x}" for x in rest]
        warnings.append("書式の一部を読めませんでした。コメントにした所は手で書いてください")
    return code, warnings


def problem_url(src: Path) -> str:
    first = src.read_text(encoding="utf-8").split("\n", 1)[0]
    m = re.search(r"https://atcoder\.jp/contests/\S+/tasks/\S+", first)
    if m:
        return m.group(0)
    prob = ROOT / ".cph" / f".{src.name}_{hashlib.md5(str(src).encode()).hexdigest()}.prob"
    if prob.is_file():
        url = json.loads(prob.read_text(encoding="utf-8")).get("url", "")
        if "atcoder.jp" in url:
            return url
    raise SystemExit(f"error: {src.name} の問題の URL がわかりません (1 行目のコメントにも CPH の記録にもない)")


def insert(src: Path, code: list[str]) -> bool:
    lines = src.read_text(encoding="utf-8").split("\n")
    try:
        # いまのテンプレートは solve の中に書く。古いテンプレートの解答は main の中 (setprecision の行の後)
        solve = next((i for i, ln in enumerate(lines) if re.match(r"void\s+solve\s*\(", ln)), None)
        if solve is not None:
            start = solve
            end = next(i for i in range(start, len(lines)) if lines[i].startswith("}"))
        else:
            start = next(i for i, ln in enumerate(lines) if re.match(r"\s*int\s+main\s*\(", ln))
            end = next(i for i in range(start, len(lines)) if re.match(r"\s*return\s+0\s*;", lines[i]))
    except StopIteration:
        return False
    at = start + 1
    if solve is None:
        for i in range(start + 1, end):
            if re.search(r"sync_with_stdio|cin\.tie|setprecision", lines[i]):
                at = i + 1
    if any(ln.strip() for ln in lines[at:end]):
        return False  # もう何か書いてある
    lines[at:end] = ["    " + c for c in code] + ([] if solve is not None else [""])
    src.write_text("\n".join(lines), encoding="utf-8")
    return True


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__, file=sys.stderr)
        return 2
    arg = sys.argv[1]
    src = None
    if arg.startswith("https://"):
        url = arg
    else:
        src = Path(arg).resolve()
        if not src.is_file():
            print(f"error: {arg} がありません", file=sys.stderr)
            return 1
        url = problem_url(src)
    code, warnings = generate(fetch(url.split("?")[0] + "?lang=ja"))
    for w in warnings:
        print(f"warning: {w}", file=sys.stderr)
    if src is None:
        print("\n".join(code))
        return 0
    if insert(src, code):
        print(f"{src.name} に入力のコードを書きました ({url})")
        print("\n".join(code))
        return 0
    print(f"{src.name} にもう何か書いてあるので、差し込まずに出力だけします:", file=sys.stderr)
    print("\n".join(code))
    return 1


if __name__ == "__main__":
    sys.exit(main())
