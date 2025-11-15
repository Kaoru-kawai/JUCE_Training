# JUCE Training

JUCEフレームワークを使用した基本的なGUIアプリケーションの学習プロジェクトです。

## 概要

このプロジェクトは、JUCEフレームワークの基本的な使い方を学ぶためのシンプルなGUIアプリケーションです。CMakeを使用してビルドシステムを構築し、クロスプラットフォームなデスクトップアプリケーションを作成します。

## プロジェクト情報

- **プロジェクト名**: JUCE Training
- **バージョン**: 1.0.0
- **開発者**: Kaoru_Kawai
- **使用フレームワーク**: JUCE
- **ビルドシステム**: CMake
- **C++標準**: C++17

## 機能

- 基本的なGUIウィンドウの表示
- ネイティブタイトルバーの使用
- ウィンドウのリサイズ可能
- クローズボタンによるアプリケーション終了

## 必要な環境

### システム要件

- Linux (Ubuntu/Debian系)
- CMake 3.15以上
- C++17対応コンパイラ (GCC/Clang)
- JUCE フレームワーク

### 依存ライブラリ

以下の開発ライブラリとビルドツールが必要です：

```bash
sudo apt update
sudo apt install \
    ninja-build \
    libgtk-3-dev \
    libwebkit2gtk-4.1-dev \
    libfreetype-dev \
    libasound2-dev \
    libjack-jackd2-dev
```

各ライブラリの役割：
- `ninja-build`: 高速ビルドシステム
- `libgtk-3-dev`: GTK+3 GUI ツールキット
- `libwebkit2gtk-4.1-dev`: WebKitベースのブラウザコンポーネント
- `libfreetype-dev`: フォントレンダリング
- `libasound2-dev`: ALSA オーディオサポート
- `libjack-jackd2-dev`: JACK オーディオサーバー

## ディレクトリ構成

```
JUCE_Training/
├── CMakeLists.txt          # CMakeビルド設定ファイル
├── README.md               # このファイル
├── Source/
│   └── Main.cpp            # メインアプリケーションコード
└── build/                  # ビルドディレクトリ（生成される）
    └── JUCE_Training_artefacts/
        └── JUCE Training   # 実行ファイル
```

## ビルド方法

### 1. 依存ライブラリのインストール

```bash
# パッケージリストの更新
sudo apt update

# 必要な開発ライブラリとビルドツールをインストール
sudo apt install ninja-build libgtk-3-dev libwebkit2gtk-4.1-dev libfreetype-dev libasound2-dev libjack-jackd2-dev
```

### 2. プロジェクトのビルド

```bash
# プロジェクトディレクトリに移動
cd /home/kaorukawai/JUCE_Dev/JUCE_Training

# ビルドディレクトリを作成（既にある場合は削除して再作成）
rm -rf build
mkdir build
cd build

# CMakeでプロジェクトを設定（Ninjaビルドシステムを使用）
cmake -G Ninja ..

# プロジェクトをビルド
cmake --build .
```

### 3. アプリケーションの実行

```bash
# ビルドディレクトリから実行
./JUCE_Training_artefacts/JUCE\ Training

# または、フルパスで実行
/home/kaorukawai/JUCE_Dev/JUCE_Training/build/JUCE_Training_artefacts/JUCE\ Training
```

## クリーンビルド

ビルドをやり直したい場合は、buildディレクトリを削除して再度ビルドします：

```bash
cd /home/kaorukawai/JUCE_Dev/JUCE_Training
rm -rf build
mkdir build
cd build
cmake -G Ninja ..
cmake --build .
```

## トラブルシューティング

### GTK+ ヘッダーファイルが見つからないエラー

```
fatal error: gtk/gtk.h: No such file or directory
```

**解決法**: GTK+開発ライブラリをインストールしてください。

```bash
sudo apt install libgtk-3-dev
```

### cURL リンクエラー

cURL関連のリンクエラーが発生する場合は、CMakeLists.txtで以下の設定により無効化しています：

```cmake
target_compile_definitions(JUCE_Training PRIVATE
    JUCE_USE_CURL=0
)
```

### CMakeキャッシュの問題

CMakeの設定がうまくいかない場合は、ビルドディレクトリを削除してクリーンビルドを試してください。

## 使用しているJUCEモジュール

このプロジェクトでは以下のJUCEモジュールを使用しています：

- `juce_core`: コア機能（文字列、ファイルI/O、メモリ管理など）
- `juce_gui_basics`: 基本的なGUIコンポーネント
- `juce_events`: イベント処理システム
- `juce_graphics`: 2D描画機能

## やりたかったこと

1. **JUCEフレームワークの基本を学ぶ**
   - CMakeを使用したJUCEプロジェクトのセットアップ方法
   - 基本的なGUIアプリケーションの構造理解

2. **Linux環境でのJUCE開発環境構築**
   - 必要な依存ライブラリの特定とインストール
   - ビルドシステムの設定とトラブルシューティング

3. **シンプルなデスクトップアプリケーションの作成**
   - ウィンドウの表示と基本的なイベント処理
   - クロスプラットフォームなコードの記述方法

## 今後の拡張案

- カスタムコンポーネントの追加
- オーディオ機能の実装
- より複雑なGUIレイアウトの作成
- プラグイン形式（VST3/AU）への対応

## 参考リンク

- [JUCE公式サイト](https://juce.com/)
- [JUCE チュートリアル](https://docs.juce.com/master/tutorial_new_projucer_project.html)
- [JUCE GitHub リポジトリ](https://github.com/juce-framework/JUCE)

## ライセンス

このプロジェクトは学習目的で作成されています。JUCEフレームワークのライセンスについては、[JUCE公式サイト](https://juce.com/juce-7-licence)を参照してください。
# JUCE_Training
