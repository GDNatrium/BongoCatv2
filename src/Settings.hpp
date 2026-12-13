#pragma once

#include <Geode/Geode.hpp>
#include "BongoCat.hpp"

using namespace geode::prelude;

class Settings : public Popup {
public:
    static Settings* create(BongoCat* cat);

    Label* m_sfxLabel;

protected:
    bool init();
    ScrollLayer* createScroll();

private:
    BongoCat* m_cat;
    ScrollLayer* m_scroll;

    bool m_colSwitch = false;

    void addSliderOption(std::string title, float min, float max, float startValue, float deflt, std::function<void(float value)> callback);
    void addToggleOption(std::string title, bool toggled, std::function<void(bool toggled)> callback);
    void addSelectOption(std::string title, CCNode* node, std::function<void(bool right)> callback);
    Label* addMenuOption(std::string title, std::string current, Button* button, std::function<void()> deleteCallback);
};

class BongoSFXBrowser : public SFXBrowserDelegate {
public:
	void sfxBrowserClosed(SFXBrowser* browser) override {
        auto settings = CCDirector::sharedDirector()->getRunningScene()->getChildByType<Settings>();
        if(!settings) return;

        auto id = browser->getSelectedCellIdx();
        auto currentText = id == 0 ? "None" : fmt::format("ID: {}", id);
        settings->m_sfxLabel->setText(currentText);

        Mod::get()->setSavedValue<int>("bongoSFX", id);
    }
};