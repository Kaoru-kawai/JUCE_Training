cmake_minimum_required(VERSION 3.15)

project(JUCE_Training)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory("../JUCE" "JUCE")

juce_add_gui_app(JUCE_Training
    PRODUCT_NAME "JUCE Training"
    VERSION      "1.0.0"
    COMPANY_NAME "Kaoru_Kawai"
)

target_compile_definitions(JUCE_Training PRIVATE
    JUCE_USE_CURL=0
)

juce_generate_juce_header(JUCE_Training)

target_sources(JUCE_Training PRIVATE
    Source/Main.cpp
    Source/MainContentComponent.cpp
)

target_link_libraries(JUCE_Training PRIVATE
    juce::juce_core
    juce::juce_gui_basics
    juce::juce_events
    juce::juce_graphics
    juce::juce_audio_basics
    juce::juce_audio_devices
)