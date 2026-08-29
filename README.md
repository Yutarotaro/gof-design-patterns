# GoFの23パターン

GoF のデザインパターン23個を「困りごと」から引ける読み物にしたもの。
各パターンを **意図 → こう困っているときに → 最小のコード → 落とし穴** の順で並べてある。

📖 **https://yutarotaro.github.io/gof-design-patterns/**

## 中身

- `index.html` — 読み物本体。単一ファイルで完結（外部依存は Google Fonts のみ）。
  上部のトグルで全サンプルが Python / C++ 一斉に切り替わる。
- `samples/python/` — ページ中の Python サンプル23本
- `samples/cpp/` — ページ中の C++ サンプル23本
- `samples/run_all.sh` — 全サンプルを実行して落ちないか確認する

`index.html` と `samples/` の中身は同一。ページを直したらサンプルも直す（逆も同じ）。

## サンプルの動かし方

```sh
# 個別に
python3 samples/python/observer.py
c++ -std=c++17 -o /tmp/observer samples/cpp/observer.cpp && /tmp/observer

# まとめて
./samples/run_all.sh
```

必要な環境:

| | バージョン | 備考 |
|---|---|---|
| Python | 3.10 以上 | `builder.py` と `chain.py` が `str \| None` を使う。他は 3.9 でも動く |
| C++ | C++17 | `clang++ -std=c++17` / `g++ -std=c++17` で確認済み |

23本 + 23本すべて、実行して期待どおりの出力になることを確認してある。

## 構成

パターンは GoF の3分類のまま並べてある。ページ上では分類ごとに色が振ってあり、
生成=錆朱 / 構造=碧 / 振る舞い=葡萄 で、左のインデックスと見出しが対応している。

- **生成** (5) — Abstract Factory, Builder, Factory Method, Prototype, Singleton
- **構造** (7) — Adapter, Bridge, Composite, Decorator, Facade, Flyweight, Proxy
- **振る舞い** (11) — Chain of Responsibility, Command, Interpreter, Iterator,
  Mediator, Memento, Observer, State, Strategy, Template Method, Visitor

末尾に「紛らわしい組の見分け方」の表と、「言語が追いついて薄くなったパターン」の節がある。
