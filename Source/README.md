# JUCE Training プロジェクト - コード解説

このドキュメントは `Main.cpp` の各コンポーネントと機能について解説します。

## プロジェクト概要

プルダウンメニュー（ComboBox）で選択した項目をラベルに表示するシンプルなGUIアプリケーションです。

---

## ファイル構成

### `Main.cpp`

JUCEアプリケーションのエントリーポイントとなるファイルで、以下の3つのクラスで構成されています：

1. `MainContentComponent` - メインのUIコンポーネント
2. `MainWindow` - アプリケーションウィンドウ
3. `MyApplication` - アプリケーションのライフサイクル管理

---

## クラス詳細

### 1. MainContentComponent

```cpp
class MainContentComponent : public juce::Component,
                             private juce::ComboBox::Listener
```

#### 継承関係

- **`juce::Component`**: すべてのJUCE UIコンポーネントの基底クラス
- **`juce::ComboBox::Listener`**: ComboBoxの選択変更イベントを受け取るためのインターフェース（private継承でカプセル化）

#### 主要メンバ変数

```cpp
juce::ComboBox comboBox;     // プルダウンメニュー
juce::Label displayLabel;    // 選択結果を表示するラベル
```

#### コンストラクタ `MainContentComponent()`

初期化処理を行います：

```cpp
// ComboBoxの設定
addAndMakeVisible(comboBox);                              // コンポーネントを可視化
comboBox.addItem("Option 1", 1);                          // 項目追加（テキスト, ID）
comboBox.addItem("Option 2", 2);
comboBox.addItem("Option 3", 3);
comboBox.setTextWhenNothingSelected("Select an option"); // 未選択時の表示
comboBox.addListener(this);                               // イベントリスナー登録

// Labelの設定
addAndMakeVisible(displayLabel);
displayLabel.setText("Display selected option here", juce::dontSendNotification);
displayLabel.setJustificationType(juce::Justification::centred);  // 中央揃え
displayLabel.setColour(juce::Label::backgroundColourId, juce::Colours::white);
displayLabel.setColour(juce::Label::textColourId, juce::Colours::black);
displayLabel.setColour(juce::Label::outlineColourId, juce::Colours::grey);

setSize(400, 300);  // ウィンドウサイズ設定
```

#### `paint(juce::Graphics& g)` メソッド

**目的**: コンポーネントの描画処理

**呼び出しタイミング**:
- 初回表示時
- ウィンドウが再描画される必要があるとき
- `repaint()` が呼ばれたとき

```cpp
void paint(juce::Graphics& g) override
{
    g.fillAll(juce::Colours::lightblue);  // 背景を明るい青で塗りつぶし
}
```

#### `resized()` メソッド

**目的**: サイズ変更時の子コンポーネントのレイアウト調整

**呼び出しタイミング**:
- コンポーネントが作成されたとき
- ウィンドウがリサイズされたとき

```cpp
void resized() override
{
    auto area = getLocalBounds().reduced(20);      // 20pxの余白を確保
    comboBox.setBounds(area.removeFromTop(30));    // 上部30pxをComboBoxに割り当て
    area.removeFromTop(20);                        // 20pxのスペーサー
    displayLabel.setBounds(area.removeFromTop(50)); // 次の50pxをLabelに割り当て
}
```

**レイアウトの仕組み**:
- `getLocalBounds()`: コンポーネント全体の矩形領域を取得
- `reduced(20)`: 四辺から20pxずつ縮小（余白作成）
- `removeFromTop(n)`: 上部からn pxを切り取って返し、残りの領域を更新

#### `comboBoxChanged(juce::ComboBox* box)` メソッド

**目的**: ComboBoxの選択が変わったときのイベントハンドラ

```cpp
void comboBoxChanged(juce::ComboBox* box) override
{
    if (box == &comboBox)  // 自分のComboBoxかチェック
    {
        auto selectedText = comboBox.getText();  // 選択されたテキストを取得
        displayLabel.setText(selectedText, juce::dontSendNotification);  // Labelに表示
    }
}
```

**`juce::dontSendNotification`**: テキスト変更時に通知イベントを発生させない（無限ループ防止）

---

### 2. MainWindow

```cpp
class MainWindow : public juce::DocumentWindow
```

#### 継承関係

- **`juce::DocumentWindow`**: タイトルバー、閉じるボタン、リサイズ機能を持つウィンドウクラス

#### コンストラクタ `MainWindow(juce::String name)`

```cpp
MainWindow(juce::String name) : DocumentWindow(name,
                                               juce::Colours::lightblue,
                                               DocumentWindow::allButtons)
```

**初期化リストの引数**:
1. `name`: ウィンドウタイトル
2. `juce::Colours::lightblue`: ウィンドウの背景色
3. `DocumentWindow::allButtons`: すべてのウィンドウボタン（最小化、最大化、閉じる）を表示

**処理内容**:
```cpp
setUsingNativeTitleBar(true);                    // OSネイティブのタイトルバーを使用
setContentOwned(new MainContentComponent(), true); // コンテンツコンポーネントを設定・所有権移譲
setResizable(true, true);                        // リサイズ可能に設定
centreWithSize(getWidth(), getHeight());         // 画面中央に配置
setVisible(true);                                // ウィンドウを表示
```

#### `closeButtonPressed()` メソッド

**目的**: ウィンドウの閉じるボタンが押されたときの処理

```cpp
void closeButtonPressed() override
{
    juce::JUCEApplication::getInstance()->systemRequestedQuit();  // アプリケーション終了
}
```

---

### 3. MyApplication

```cpp
class MyApplication : public juce::JUCEApplication
```

#### 継承関係

- **`juce::JUCEApplication`**: JUCEアプリケーションのライフサイクルを管理する基底クラス

#### 必須オーバーライドメソッド

```cpp
const juce::String getApplicationName() override
{
    return "JUCE Build Training";  // アプリケーション名
}

const juce::String getApplicationVersion() override
{
    return "1.0.0";  // バージョン番号
}

void initialise(const juce::String&) override
{
    mainWindow.reset(new MainWindow(getApplicationName()));  // ウィンドウ作成
}

void shutdown() override
{
    mainWindow = nullptr;  // ウィンドウを破棄（メモリ解放）
}
```

#### メンバ変数

```cpp
std::unique_ptr<MainWindow> mainWindow;  // ウィンドウのスマートポインタ（自動メモリ管理）
```

---

## アプリケーションエントリーポイント

```cpp
START_JUCE_APPLICATION(MyApplication)
```

**役割**: JUCEマクロで、`main()` 関数を自動生成し、`MyApplication` のインスタンスを起動します。

**内部動作**:
1. アプリケーションインスタンスを作成
2. `initialise()` を呼び出し
3. イベントループを開始
4. 終了時に `shutdown()` を呼び出し

---

## 重要なJUCEの概念

### 1. **コンポーネントツリー構造**

```
MyApplication
  └─ MainWindow (DocumentWindow)
       └─ MainContentComponent (Component)
            ├─ ComboBox
            └─ Label
```

### 2. **イベント駆動アーキテクチャ**

- ユーザーのアクション（クリック、選択など）がイベントとして通知される
- リスナーパターンでイベントを受け取り、処理を実行

### 3. **自動メモリ管理**

- `setContentOwned()`: 子コンポーネントの所有権を親に移譲
- `std::unique_ptr`: スコープを抜けると自動的にメモリ解放

### 4. **オーバーライドパターン**

- `override` キーワードで基底クラスのメソッドを上書き
- フレームワークが適切なタイミングで自動呼び出し

---

## ビルドと実行

### ビルド

```bash
cd build
cmake --build .
```

### 実行

```bash
./JUCE_Training_artefacts/JUCE\ Training
```

---

## UI動作フロー

1. **アプリケーション起動**
   - `MyApplication::initialise()` が呼ばれる
   - `MainWindow` が作成される
   - `MainContentComponent` が作成され、ウィンドウに設定される

2. **画面表示**
   - `MainContentComponent::paint()` で背景描画
   - `MainContentComponent::resized()` でレイアウト計算
   - ComboBoxとLabelが配置される

3. **ユーザーインタラクション**
   - ユーザーがComboBoxから項目を選択
   - `comboBoxChanged()` が自動的に呼ばれる
   - 選択されたテキストがLabelに表示される

4. **アプリケーション終了**
   - 閉じるボタンがクリックされる
   - `MainWindow::closeButtonPressed()` が呼ばれる
   - `MyApplication::shutdown()` でクリーンアップ

---

## カスタマイズのヒント

### 色を変更する

```cpp
// paint()メソッド内
g.fillAll(juce::Colours::skyblue);  // または Colours::lightcyan など
```

### 項目を追加する

```cpp
// コンストラクタ内
comboBox.addItem("Option 4", 4);
comboBox.addItem("Option 5", 5);
```

### レイアウトを調整する

```cpp
// resized()メソッド内
auto area = getLocalBounds().reduced(30);      // 余白を増やす
comboBox.setBounds(area.removeFromTop(40));    // ComboBoxを大きく
```

---

## 参考資料

- [JUCE公式ドキュメント](https://docs.juce.com/)
- [JUCE Tutorials](https://juce.com/learn/tutorials)
- [JUCE API Reference](https://docs.juce.com/master/index.html)
