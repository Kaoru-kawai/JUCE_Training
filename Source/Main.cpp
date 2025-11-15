#include <JuceHeader.h>
#include "MainContentComponent.h"

// アプリケーションのメインウィンドウ
class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow(juce::String name) : DocumentWindow(name,
                                                   juce::Colours::lightblue,
                                                   DocumentWindow::allButtons)
    {
        setUsingNativeTitleBar(true);

        setContentOwned(new MainContentComponent(), true);

        setResizable(true, true);
        centreWithSize(getWidth(), getHeight());
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
};

// アプリケーションのエントリーポイント
class MyApplication : public juce::JUCEApplication
{
public:
    MyApplication() {}
    const juce::String getApplicationName() override { return "JUCE Build Training"; }
    const juce::String getApplicationVersion() override { return "1.0.0"; }
    void initialise(const juce::String &) override { mainWindow.reset(new MainWindow(getApplicationName())); }
    void shutdown() override { mainWindow = nullptr; }

private:
    std::unique_ptr<MainWindow> mainWindow;
};

// アプリケーションインスタンスを生成
START_JUCE_APPLICATION(MyApplication)