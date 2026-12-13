#pragma once

#include <Geode/Geode.hpp>
#include "Settings.hpp"

using namespace geode::prelude;

class BongoSettings : public SettingV3 {
public:
    static Result<std::shared_ptr<SettingV3>> parse(std::string const& key, std::string const& modID, matjson::Value const& json) {
        auto res = std::make_shared<BongoSettings>();
        auto root = checkJson(json, "BongoSettings");

        res->init(key, modID, root);
        res->parseNameAndDescription(root);
        res->parseEnableIf(root);

        root.checkUnknownKeys();
        return root.ok(std::static_pointer_cast<SettingV3>(res));
    }

    bool load(matjson::Value const& json) override {
        return true;
    }
    bool save(matjson::Value& json) const override {
        return true;
    }

    bool isDefaultValue() const override {
        return true;
    }
    void reset() override {}

    SettingNodeV3* createNode(float width) override;
};

class BongoSettingsNode : public SettingNodeV3 {
protected:
    ButtonSprite* m_buttonSprite;
    Button* m_button;

    bool init(std::shared_ptr<BongoSettings> setting, float width) {
        if (!SettingNodeV3::init(setting, width)) return false;

        m_buttonSprite = ButtonSprite::create("Open", "goldFont.fnt", "GJ_button_05.png", .8f);
        m_buttonSprite->setScale(.7f);
		m_button = Button::createWithNode(m_buttonSprite, [this](auto*) {
			Settings::create(nullptr)->show();
		});
        this->getButtonMenu()->addChildAtPosition(m_button, Anchor::Center);
        this->getButtonMenu()->setContentWidth(60);
        this->getButtonMenu()->updateLayout();

        this->updateState(nullptr);

        return true;
    }

    void onCommit() override {}
    void onResetToDefault() override {}

public:
    static BongoSettingsNode* create(std::shared_ptr<BongoSettings> setting, float width) {
        auto ret = new BongoSettingsNode();
        if (ret->init(setting, width)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool hasUncommittedChanges() const override {
        return false;
    }
    bool hasNonDefaultValue() const override {
        return false;
    }
};

SettingNodeV3* BongoSettings::createNode(float width) {
    return BongoSettingsNode::create(
        std::static_pointer_cast<BongoSettings>(shared_from_this()),
        width
    );
}