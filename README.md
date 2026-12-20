# atcoder

Competitive Companion + CPH で AtCoder をやるための VS Code ワークスペース。解いている最中の解答はコミットしない (gitignore 済み)。コミットするのはテンプレート、スニペット、ライブラリ、設定と、解き終えた問題の記録 (`log/`)。

## 構成

```
atcoder/
├── template.cpp              # CPH が新しい問題を作るときのテンプレート
├── lib/
│   └── ac-library/           # AtCoder Library (git submodule)。#include <atcoder/all>
├── .vscode/
│   ├── settings.json         # CPH / clangd / デバッグの設定 (パスに依存しないもの)
│   ├── cp.code-snippets      # C++ スニペット。全部 _ 始まり (_bfs, _dijkstra, _uf, _memo1 など)。_ を打つと一覧が出る
│   └── extensions.json       # 推奨拡張 (CPH, Vim, clangd, CodeLLDB, Tasks)
├── tools/
│   ├── setup.sh              # マシンに依存する設定 (CPH のパス、g++、.clangd) を書く (clone 後に 1 回)
│   ├── cph_input.py          # デバッグ用に CPH のテストケースを in.txt に書き出す
│   ├── gen_input.py          # 問題ページの入力の書式から、入力を読むコードを作って main に差し込む
│   ├── contest_guard.py      # コンテスト開催中は Claude Code を止めるフック
│   └── practice.py           # 練習の記録を扱う (対象の特定、問題文と解説の取得、記録、復習期限)。/hint と /done が呼ぶ
├── CLAUDE.md                 # Claude Code への決まり (コンテスト開催中は何もしない)
├── .claude/settings.json     # フックの登録 (コンテスト開催中のガード、起動時の復習リマインド)
├── .claude/skills/
│   ├── next/                 # Claude Code の /next (次に解く問題を決める。復習が先)
│   ├── hint/                 # Claude Code の /hint (詰まったときの相談。段階的にヒントを出す)
│   └── done/                 # Claude Code の /done (解いた直後の振り返り)
├── log/
│   ├── attempts.jsonl        # 練習の記録。1 回解くごとに 1 行
│   ├── code/abc326_a/2026-12-15.cpp   # そのときの解答
│   ├── problems.json         # 記録した問題の名前と配点 (AtCoder の問題ページから取る)
│   ├── habits.md             # 繰り返しているミスと対策。/hint が相談のときに見て、/done が再発を書き足す
│   ├── tags.json             # 問題ごとの分野タグ (記録したときと、/next が問題文から見立てたときに貯まる)
│   ├── assigned.json         # /next が類題として出した問題と、その復習の元になった問題
│   ├── config.json           # AtCoder のユーザー ID (提出履歴を取るのに使う)
│   └── .cache/               # AtCoder Problems から取れた diff と提出履歴 (gitignore)
├── compile_flags.txt         # clangd 用 (補完・診断)。clangd 本体は WSL は ~/.local/opt/clangd_* (公式バイナリ、sudo 不要)、Mac は Xcode のもの
├── .clangd                   # clangd に g++ のヘッダを使わせる。setup.sh が書く (gitignore)
├── abc326a.cpp ...           # 解答。CPH がルートに作る (gitignore)
└── .cph/                     # サンプルとバイナリ (gitignore)
```

## セットアップ (WSL)

```sh
git clone --recursive <this repo> ~/atcoder
sudo apt install g++-15             # g++-15 は ubuntu-toolchain-r/test PPA
code ~/atcoder                      # WSL 拡張で開く。推奨拡張を入れる
./tools/setup.sh                    # リポジトリの場所に依存する CPH の設定をマシン設定に書く
```

## セットアップ (Mac)

```sh
git clone --recursive <this repo> ~/atcoder
brew install gcc                    # g++-16 など。bits/stdc++.h があるのは GCC だけ (Apple の clang には無い)
code ~/atcoder                      # 推奨拡張を入れる
./tools/setup.sh                    # ~/Library/Application Support/Code/User/settings.json に書く
```

## 共通

Chrome に [Competitive Companion](https://github.com/jmerle/competitive-companion) を入れる。ポートは既定のまま (CPH の 27121 が含まれている)。

CPH はテンプレートの場所や `-I` を絶対パスでしか受け付けない (変数展開なし、相対パスの基準も拡張ホストの作業ディレクトリ) ので、その 3 つと g++ のパス (PATH 上で一番新しい `g++-NN`。`GXX=g++-15 ./tools/setup.sh` で指定もできる) だけ `tools/setup.sh` が埋めて書く。書き先は WSL ではマシン設定 (`~/.vscode-server/data/Machine/settings.json`)、Mac ではユーザー設定。デバッグ用ビルド (`tasks.json`) も同じ g++ を使う。リポジトリを動かしたり g++ を上げたりしたら実行し直す。

## 使い方

- コンテスト・過去問どちらも同じ。問題ページで Competitive Companion のアイコンを押すと、`abc326a.cpp` がテンプレートから作られて開く
- 入力を読むコードは `Ctrl+Shift+P` →「Tasks: Run Task」→「gen input」で `solve` に差し込める (`python3 tools/gen_input.py abc326a.cpp` と同じ)。問題ページの「入力」の書式を規則どおりに読むだけで、生成 AI は使わない。変数名は書式のまま (`N`, `A`)、型は問題文とサンプルから決める (整数は `ll`)。`query_i` の形式は種類ごとの `if` に、`case_i` の形式はテストケースのループになる。読めない書式 (三角形に並ぶ行列など) はその行から下を書式のコメントで残す。`solve` に何か書いた後は差し込まずに表示だけする
- 解は `solve` の中に書く。引数の名前が `cin` / `cout` なので、main に書くのと同じ書き方でよい。途中で終わるときは `return;`。グローバル変数と `static` は使わない (ランダムテストで `solve` を何度も呼ぶため)
- テンプレートは `endl` を `'\n'` に置き換えている (毎回の flush を避けるため)。インタラクティブな問題では `#define endl` の行を消すか、`cout << flush` を書く
- 書いたら CPH のジャッジビュー (`Ctrl+Alt+B`) で Run All。サンプルの追加や編集もそこでできる
- 提出はブラウザで。ファイルをコピーして貼り付ける (CPH は AtCoder への提出に未対応)
- 同じ問題をもう一度受け取ると、既存の `abc326a.cpp` がそのまま開く (上書きされない)
- ACL を使うときは template の `// #include <atcoder/all>` のコメントを外す
- 自作のライブラリは `.vscode/cp.code-snippets` にスニペットとして持つ (エディタの内容をそのままコピペで提出できるように、自作ヘッダの `#include` は使わない)。追加・編集は JSON を直接編集する (1 件は prefix と body の 2 行)

## ランダムテスト

WA の原因がわからないときは、愚直解と突き合わせる。テンプレートに枠が入っている。

1. `naive` に愚直解を書く (`solve` と同じように `cin` から読んで `cout` に出す)。`naive` は `solve` より上にあるので、書いている間は `solve` の先頭に `return naive(cin, cout);` と書けば、CPH のサンプルで `naive` を試せる (終わったら消す)
2. `gen` に小さい入力の生成を書く。`rnd(l, r)` は l 以上 r 以下の乱数。`cout` に入力の書式どおりに出す
3. 解答の `.cpp` を開いて、ステータスバー (画面の一番下) の「stress」ボタンを押す。`Ctrl+Shift+B` でも同じ (「stress」タスク。ボタンは Tasks 拡張が出す。CPH と同じフラグでビルドして、環境変数 `STRESS` を付けて実行する)。手で打つなら `g++-15 -std=gnu++23 -O2 abc326a.cpp && STRESS=1 ./a.out`

seed 0〜999 で `solve` と `naive` の出力を比べ、食い違ったら入力と両方の出力を表示して止まる。全部合えば `ok`。`gen` が何も出力しなかったら `gen is empty` と出て止まる。`STRESS` が無い実行 (CPH、ジャッジ) はふつうに `solve` だけが動くので、そのまま提出できる。

## 練習の記録

解けなかった問題の復習を後回しにしないための仕組み。Claude Code (`claude`) をこのリポジトリで起動して使う。

- 何を解くか決めるときは `/next`。期限が来た復習を先に、残りの枠に新しい問題を入れた 3 問までのメニューが出る。復習が 3 問以上たまっている間は新しい問題は出ない。`/next DP` のように分野を書くと、その分野の集中トレーニングになる
- Claude Code を起動したとき、期限が来た復習があれば問題数が表示される
- 詰まったら `/hint`。どこまで考えたかを聞かれ、答えではなくヒントが 1 つずつ返ってくる (ヒント 1 問いかけ → ヒント 2 着眼点 → ヒント 3 解法)。「この方針で合ってる?」「どこが悪い?」のような質問もそのまま書ける
- 解き終えたら (諦めたときも) 同じ会話で `/done`。最後に保存した解答が対象になる。相談していた場合は、その会話から「どこまでヒントが要ったか」「次に活かせる気づき」を抜き出すので、感想は聞かれない。相談なしで解いたときは `/done 自力。境界で 1 回 WA` のように結果と感想を書いてもよい
- Claude が解答と解説を読み、結果・ヒントの段階・分野タグ・つまずきの種類・気づき・分析を `log/attempts.jsonl` に足して、コミットして push する
- 解答は `log/code/` に移る (ルートから消える)。同じ問題をもう一度受け取ると、テンプレートから白紙で始まる
- 次の復習日はその場で決まる。解説 AC と未解決は 3 日後に解き直し、通れば 3 週間後に類題。自力でも時間がかかったら 2 週間後に類題。素直に AC なら復習なし
- 期限が来ている復習は `python3 tools/practice.py due` でも見られる
- 記録せずに解答を片づけたいときは `python3 tools/practice.py archive abc326a` (`log/code/` に移るだけで、復習の対象にはならない)
- 難しさの目安は配点 (AtCoder の問題ページから取る)。AC したかどうかは `/done` のときに答える
- [AtCoder Problems](https://kenkoooo.com/atcoder/) の diff と提出履歴は、取れたときだけ記録に足す。止まっていても更新が遅れていても、記録と復習はそのまま動く

## コンテスト開催中は Claude Code を使えない

AtCoder は開催中のコンテストで生成 AI を使うことを禁じているので、うっかり使わないように機械的に止めている。

- このリポジトリで起動した Claude Code は、AtCoder のコンテストが開催中の間、入力もツール実行も受け付けない (`tools/contest_guard.py` をフックにしている)。相談、解答の作成、ライブラリの編集、どれも同じ
- 対象は ABC だけ。出るコンテストが増えたら、`tools/contest_guard.py` の `TARGETS` に足す (コンテスト ID に当てる正規表現。例: `r"arc\d+"`)
- 予定は 6 時間ごとに取り直して `log/.cache/contests.json` に貯める。7 日以上取れていないときは、開催中でないと確かめられないので止める
- いまの判定と手元の予定は `python3 tools/contest_guard.py status` で見られる
- 止まるのはこのリポジトリで起動した Claude Code だけ。ブラウザの claude.ai や、別のディレクトリで起動した Claude Code は止まらない

## デバッグ

デバッガは CodeLLDB 拡張 (lldb 同梱。gdb は不要)

1. 解答の `.cpp` を開いてブレークポイントを置き、`F5` (「Debug (CPH testcase)」)
2. ケース番号を聞かれるので答える (1 始まり)。`tools/cph_input.py` が CPH の保存データからその入力を `in.txt` に書き出し、期待する出力をターミナルに表示する
3. `-O0 -g -D_GLIBCXX_DEBUG` でビルドされるので、vector の範囲外アクセスはその場で止まる

自分で入力を書きたいときは `in.txt` (gitignore 済み) を編集して「Debug (stdin = in.txt)」、手で打ちたいときは「Debug (stdin = terminal)」を選ぶ。
