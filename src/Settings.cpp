#include "Settings.hpp"
#include <Geode/ui/Toggler.hpp>

Settings* Settings::create(BongoCat* cat) {
    auto ret = new Settings();

    if(cat) ret->m_cat = cat;
    else ret->m_cat = BongoCat::get();

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool Settings::init() {
    if (!Popup::init(320.f, 250.f)) return false;

    this->setTitle("Bongo Cat Settings");

    auto scroll = createScroll();
    scroll->setZOrder(1);
    m_mainLayer->addChildAtPosition(scroll, Anchor::Center, { 0, -13 });

    auto bar = Scrollbar::create(scroll);
    bar->setZOrder(1);
    m_mainLayer->addChildAtPosition(bar, Anchor::Center, { scroll->getContentWidth() / 2 - 5, -13 });

    auto bg = CCLayerColor::create(ccc4(0,0,0,50), 300, 200);
    bg->ignoreAnchorPointForPosition(false);
    m_mainLayer->addChildAtPosition(bg, Anchor::Center, ccp(0, -13));

    auto borders = ListBorders::create();
    borders->setContentSize({300, 200});
    borders->setZOrder(2);
    m_mainLayer->addChildAtPosition(borders, Anchor::Center, ccp(0, -13));

    return true;
}

ScrollLayer* Settings::createScroll() {
    m_scroll = ScrollLayer::create({ 295, 195 });
    m_scroll->m_contentLayer->setLayout(
        ColumnLayout::create()
        ->setAxisReverse(true)
        ->setAxisAlignment(AxisAlignment::End)
        ->setAutoGrowAxis(m_scroll->getContentHeight())
        ->setAutoScale(false)
        ->setGap(-0.5)
    );

    auto winSize = CCDirector::sharedDirector()->getWinSize();

    auto id = Mod::get()->getSavedValue<int>("bongoSFX", 0);
    auto currentText = id == 0 ? "None" : fmt::format("ID: {}", id);
    auto sfxSpr = CCSprite::createWithSpriteFrameName("GJ_musicOnBtn_001.png");
    sfxSpr->setScale(0.6);
    auto sfxBtn = Button::createWithNode(sfxSpr, [](auto*) {
        auto id = Mod::get()->getSavedValue<int>("bongoSFX", 0);
        auto browser = SFXBrowser::create(id, 0);
        browser->m_delegate = new BongoSFXBrowser();
        browser->show();
    }); 
    m_sfxLabel = addMenuOption("Bongo SFX", currentText, sfxBtn, [this]() {
        m_sfxLabel->setText("None");
        Mod::get()->setSavedValue<int>("bongoSFX", 0);
    });

    addSliderOption("Scale", 0.25, 4, m_cat->getScale(), 1, [this](auto val) {
        m_cat->setScale(val);
        Mod::get()->setSavedValue<float>("scale", val);
    });

    addSliderOption("Pos X", 0, winSize.width, m_cat->getPositionX(), winSize.width - 45, [this](auto val) {
        m_cat->setPositionX(val);
        Mod::get()->setSavedValue<float>("posX", val);
    });

    addSliderOption("Pos Y", 0, winSize.height, m_cat->getPositionY(), 45, [this](auto val) {
        m_cat->setPositionY(val);
        Mod::get()->setSavedValue<float>("posY", val);
    });

    addToggleOption("Flip X", Mod::get()->getSavedValue<bool>("isFlipped"), [this](auto isToggled) {
        m_cat->getCat()->setFlipX(isToggled);
        m_cat->getHat()->setFlipX(isToggled);
        m_cat->getDeco()->setFlipX(isToggled);
        m_cat->getBG()->setFlipX(isToggled);

        if(isToggled) {
            auto newLayout = AnchorLayoutOptions::create();
            newLayout->setAnchor(Anchor::TopLeft);
            newLayout->setOffset(ccp(32, 2));
            m_cat->getBGLabel()->setSkewX(-4);
            m_cat->getBGLabel()->setSkewY(4);
            m_cat->getBGLabel()->setLayoutOptions(newLayout);
        } else {
            auto newLayout = AnchorLayoutOptions::create();
            newLayout->setAnchor(Anchor::TopRight);
            newLayout->setOffset(ccp(-32, 2));
            m_cat->getBGLabel()->setSkewX(4);
            m_cat->getBGLabel()->setSkewY(-4);
            m_cat->getBGLabel()->setLayoutOptions(newLayout);
        }

        Mod::get()->setSavedValue<bool>("isFlipped", isToggled);
    });

    addToggleOption("Hide in Level", Mod::get()->getSavedValue<bool>("hideLevel"), [this](auto isToggled) {
        if(PlayLayer::get()) {
            m_cat->setVisible(!isToggled);
        }
        
        Mod::get()->setSavedValue<bool>("hideLevel", isToggled);
    });

    addToggleOption("Hide Counter", Mod::get()->getSavedValue<bool>("hideCounter"), [this](auto isToggled) {
        m_cat->setBoxVisible(!isToggled);

        auto warningShown = Mod::get()->getSavedValue<bool>("hideCounterWarning");
        if(!warningShown && isToggled) {
            createQuickPopup(
                "Settings Info",
                "You are about to <cr>hide</c> the <cy>settings menu button</c>.\n"
                "<cj>To access it again, check the</c> <cg>mod settings</c> <cj>through the Geode menu.</c>",
                "OK"
            );

            Mod::get()->setSavedValue<bool>("hideCounterWarning", true);
        }
        
        Mod::get()->setSavedValue<bool>("hideCounter", isToggled);
    });

    addToggleOption("Disable Milestone Particles", Mod::get()->getSavedValue<bool>("disableParticles"), [this](auto isToggled) {        
        Mod::get()->setSavedValue<bool>("disableParticles", isToggled);
    });

    auto pawMode = static_cast<BongoCat::Paw>(Mod::get()->getSavedValue<int>("pawMode", 0));
    auto pawLabel = Label::create(BongoCat::getPawModeStr(pawMode), "goldFont.fnt");
    pawLabel->setLimitLabelWidth(90, 0.75, 0.01);
    addSelectOption("Paws To Use", pawLabel, [this, pawLabel](auto next) {
        auto current = Mod::get()->getSavedValue<int>("pawMode", 0);
        auto newPawMode = (current + (next ? 1 : -1) + 3) % 3;

        switch (newPawMode) {
        case 1:
            pawLabel->setString("Only Left");
            break;
        case 2:
            pawLabel->setString("Only Right");
            break;
        default:
            pawLabel->setString("Both");
        }

        m_cat->setPawMode(static_cast<BongoCat::Paw>(newPawMode));

        Mod::get()->setSavedValue("pawMode", newPawMode);
    });

    auto bgID = Mod::get()->getSavedValue<int>("bg", 1);
    auto texture = fmt::format("GJ_square{:02d}.png", bgID);
    auto bg = CCScale9Sprite::create(texture.c_str());
    bg->setContentSize({ 160, 44 });
    addSelectOption("Background", bg, [this, bg](auto next) {
        auto current = Mod::get()->getSavedValue<int>("bg", 1);
        auto newBG = ((current - 1 + (next ? 1 : -1) + 5) % 5) + 1;

        auto texture = fmt::format("GJ_square{:02d}.png", newBG);
        auto sprFrame = CCSpriteFrame::create(texture.c_str(), {0, 0, 80, 80});
        bg->setSpriteFrame(sprFrame);
        bg->setContentSize({160, 44});

        m_cat->getBox()->setSpriteFrame(sprFrame);
        m_cat->getBox()->setContentSize({160, 44});

        Mod::get()->setSavedValue("bg", newBG);
    });

    auto font = Mod::get()->getSavedValue<int>("font", 0);
    auto fntFile = BongoCat::getFontFile(font);
    auto fntLabel = Label::create(fmt::format("Font {}", font + 1).c_str(), fntFile.c_str());
    fntLabel->setLimitLabelWidth(90, 0.75, 0.01);
    addSelectOption("Font", fntLabel, [this, fntLabel](auto next) {
        auto current = Mod::get()->getSavedValue<int>("font", 0);
        auto newFont = (current + (next ? 1 : -1) + 62) % 62;

        auto fntFile = BongoCat::getFontFile(newFont);

        fntLabel->setText(fmt::format("Font {}", newFont + 1));
        fntLabel->setFont(fntFile);
        m_cat->getCounter()->setFont(fntFile);

        Mod::get()->setSavedValue("font", newFont);
    });

    m_scroll->m_contentLayer->updateLayout();
    m_scroll->scrollToTop();

    return m_scroll;
}

void Settings::addSliderOption(std::string title, float min, float max, float current, float dflt, std::function<void(float value)> callback) {
    auto node = CCLayerColor::create(ccc4(0,0,0, m_colSwitch ? 50 : 90), m_scroll->getContentWidth(), 35);
    node->ignoreAnchorPointForPosition(false);

    auto menu = CCMenu::create();
    menu->setContentSize(node->getContentSize());
    node->addChildAtPosition(menu, Anchor::Center);

    auto txt = Label::create(title, "bigFont.fnt");
    txt->setLimitLabelWidth(100, 0.5, 0.01);
    txt->setAnchorPoint({0, 0.5});
    node->addChildAtPosition(txt, Anchor::Left, ccp(7, 0));

    auto input = TextInput::create(75, std::to_string(current).substr(0, 5));
    input->setCommonFilter(CommonFilter::Float);
    input->setMaxCharCount(6);
    input->setScale(0.6);
    node->addChildAtPosition(input, Anchor::Center, ccp(-10, 0));

    auto slider = SliderNode::create([input, min, max, callback](auto*, auto val) {
        if(input->isFocused()) return;

        input->setString(std::to_string(val).substr(0, 5));

        if(callback) callback(val);
    });

    slider->setMin(min);
    slider->setMax(max);
    slider->setValue(current);
    slider->setAnchorPoint({1, 0.5});
    slider->setScale(0.5);
    slider->setContentWidth(160);
    node->addChildAtPosition(slider, Anchor::Right, ccp(-45, 0));

    input->setCallback([slider, min, max, callback](auto val) {
        auto scale = numFromString<float>(val).unwrapOr(min);
        scale = std::clamp(scale, min, max);
        slider->setValue(scale);

        if(callback) callback(scale);
    });

    auto spr = CCSprite::createWithSpriteFrameName("GJ_getSongInfoBtn_001.png");
    spr->setScale(0.5);
    auto reset = Button::createWithNode(spr, [dflt, min, max, input, slider, callback](auto*) {
        slider->setValue(dflt);
        input->setString(std::to_string(dflt).substr(0, 5));

        if(callback) callback(dflt);
    });

    menu->addChildAtPosition(reset, Anchor::Right, ccp(-25, 0));

    m_scroll->m_contentLayer->addChild(node);
    m_colSwitch = !m_colSwitch;
}

void Settings::addToggleOption(std::string title, bool toggled, std::function<void(bool toggled)> callback) {
    auto node = CCLayerColor::create(ccc4(0,0,0, m_colSwitch ? 50 : 90), m_scroll->getContentWidth(), 35);
    node->ignoreAnchorPointForPosition(false);

    auto menu = CCMenu::create();
    menu->setContentSize(node->getContentSize());
    node->addChildAtPosition(menu, Anchor::Center);

    auto txt = Label::create(title, "bigFont.fnt");
    txt->setLimitLabelWidth(225, 0.5, 0.01);
    txt->setAnchorPoint({0, 0.5});
    node->addChildAtPosition(txt, Anchor::Left, ccp(7, 0));

    auto toggler = Toggler::createWithStandardSprites(0.6, [callback](auto*, auto isToggled) {
        if(callback) callback(isToggled);
    });
    toggler->setToggled(toggled);

    menu->addChildAtPosition(toggler, Anchor::Right, ccp(-25, 0));

    m_scroll->m_contentLayer->addChild(node);
    m_colSwitch = !m_colSwitch;
}

void Settings::addSelectOption(std::string title, CCNode* display, std::function<void(bool right)> callback) {
    auto node = CCLayerColor::create(ccc4(0,0,0, m_colSwitch ? 50 : 90), m_scroll->getContentWidth(), 35);
    node->ignoreAnchorPointForPosition(false);

    auto menu = CCMenu::create();
    menu->setContentSize(node->getContentSize());
    node->addChildAtPosition(menu, Anchor::Center);

    auto txt = Label::create(title, "bigFont.fnt");
    txt->setLimitLabelWidth(100, 0.5, 0.01);
    txt->setAnchorPoint({0, 0.5});
    node->addChildAtPosition(txt, Anchor::Left, ccp(7, 0));

    auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
    nextSpr->setScale(0.5);
    nextSpr->setFlipX(true);
    auto next = Button::createWithNode(nextSpr, [callback](auto*) {
        if(callback) callback(true);
    });
    menu->addChildAtPosition(next, Anchor::Right, ccp(-25, 0));

    auto backSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
    backSpr->setScale(0.5);
    auto back = Button::createWithNode(backSpr, [callback](auto*) {
        if(callback) callback(false);
    });
    menu->addChildAtPosition(back, Anchor::Center, ccp(-15, 0));

    limitNodeWidth(display, 90, 0.75, 0.001);
    node->addChildAtPosition(display, Anchor::Center, ccp(53.5, 0));

    m_scroll->m_contentLayer->addChild(node);
    m_colSwitch = !m_colSwitch;
}

Label* Settings::addMenuOption(std::string title, std::string current, Button* button, std::function<void()> callback) {
    auto node = CCLayerColor::create(ccc4(0,0,0, m_colSwitch ? 50 : 90), m_scroll->getContentWidth(), 35);
    node->ignoreAnchorPointForPosition(false);

    auto menu = CCMenu::create();
    menu->setContentSize(node->getContentSize());
    node->addChildAtPosition(menu, Anchor::Center);

    auto txt = Label::create(title, "bigFont.fnt");
    txt->setLimitLabelWidth(225, 0.5, 0.01);
    txt->setAnchorPoint({0, 0.5});
    node->addChildAtPosition(txt, Anchor::Left, ccp(7, 0));

    auto sfxTXT = Label::create(current, "goldFont.fnt");
    sfxTXT->setLimitLabelWidth(225, 0.5, 0.01);
    sfxTXT->setAnchorPoint({1, 0.5});
    node->addChildAtPosition(sfxTXT, Anchor::Right, ccp(-70, 0));

    auto deleteSpr = CCSprite::createWithSpriteFrameName("GJ_trashBtn_001.png");
    deleteSpr->setScale(0.5);
    auto deleteBtn = Button::createWithNode(deleteSpr, [callback](auto*) {
        if(callback) callback();
    });

    menu->addChildAtPosition(button, Anchor::Right, ccp(-50, 0));
    menu->addChildAtPosition(deleteBtn, Anchor::Right, ccp(-25, 0));

    m_scroll->m_contentLayer->addChild(node);
    m_colSwitch = !m_colSwitch;

    return sfxTXT;
}