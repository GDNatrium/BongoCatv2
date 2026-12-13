#include "CustomizeMenu.hpp"
#include "Settings.hpp"
#include <Geode/ui/Toggler.hpp>

CustomizeMenu* CustomizeMenu::create(BongoCat* cat) {
    auto ret = new CustomizeMenu();
    ret->m_cat = cat;
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool CustomizeMenu::init() {
    if (!Popup::init(320.f, 250.f)) return false;

    this->setTitle("Bongo Cat Customization");

    auto menu = m_mainLayer->getChildByType<CCMenu>();

    rebuildScroll(Pages::Cats);

    auto bg = CCLayerColor::create(ccc4(0,0,0,50), 300, 200);
    bg->ignoreAnchorPointForPosition(false);
    m_mainLayer->addChildAtPosition(bg, Anchor::Center, ccp(0, -13));

    auto borders = ListBorders::create();
    borders->setContentSize({300, 200});
    borders->setZOrder(2);
    m_mainLayer->addChildAtPosition(borders, Anchor::Center, ccp(0, -13));

    auto pageMenu = CCMenu::create();
    pageMenu->setLayout(RowLayout::create()
        ->setGap(15)
        ->setAutoScale(false)
    );

    for(int i = 0; i < m_designs.size(); i++) {
        auto toggler = Toggler::createWithSpriteFrameNames(
            "gj_navDotBtn_off_001.png",
            "gj_navDotBtn_on_001.png",
            [this, i, pageMenu](auto* sender, auto isToggled) {
                auto children = pageMenu->getChildrenExt<Toggler>();

                for(auto btn : children) {
                    btn->setToggled(btn->getTag() == i);
                }

                m_page = static_cast<Pages>(i);
                rebuildScroll(m_page);
            }
        );

        toggler->setTag(i);
        if(i == static_cast<int>(m_page)) toggler->setToggled(true);

        pageMenu->addChild(toggler);
    }
    pageMenu->updateLayout();
    m_mainLayer->addChildAtPosition(pageMenu, Anchor::Bottom, ccp(0, -15));

    menu->addChildAtPosition(Button::createWithSpriteFrameName("GJ_arrow_01_001.png", [this, pageMenu](auto*) {
        m_page = static_cast<Pages>((static_cast<int>(m_page) + m_designs.size() - 1) % m_designs.size());

        auto children = pageMenu->getChildrenExt<Toggler>();
        for(auto btn : children) btn->setToggled(btn->getTag() == static_cast<int>(m_page));

        rebuildScroll(m_page);
    }), Anchor::Left, ccp(-30, 0));

    auto nextPageSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
    nextPageSpr->setFlipX(true);
    menu->addChildAtPosition(Button::createWithNode(nextPageSpr, [this, pageMenu](auto*) {
        m_page = static_cast<Pages>((static_cast<int>(m_page) + 1) % m_designs.size());

        auto children = pageMenu->getChildrenExt<Toggler>();
        for(auto btn : children) btn->setToggled(btn->getTag() == static_cast<int>(m_page));

        rebuildScroll(m_page);
    }), Anchor::Right, ccp(30, 0));

    menu->addChildAtPosition(Button::createWithSpriteFrameName("GJ_optionsBtn02_001.png", [this](auto*) {
        Settings::create(m_cat)->show();
    }), Anchor::TopRight, ccp(-5, -5));

    auto randomSpr = CircleButtonSprite::createWithSpriteFrameName("particle_295_001.png");
    randomSpr->setScale(0.75);
    menu->addChildAtPosition(Button::createWithNode(randomSpr, [this](auto*) {
        auto catID = random::generate<int>(0, m_catDesigns.size());
        auto hatID = random::generate<int>(0, m_hatDesigns.size());
        auto decoID = random::generate<int>(0, m_decoDesigns.size());
        auto bgID = random::generate<int>(0, m_bgDesigns.size());

        Mod::get()->setSavedValue<int>("cat", catID + 1);
        m_cat->setCatSpr(fmt::format("cat{}_2.png"_spr, catID).c_str());

        Mod::get()->setSavedValue<int>("hat", hatID + 1);
        m_cat->setHatVisible(hatID != 0);
        m_cat->setHatSpr(fmt::format("hat{}.png"_spr, hatID).c_str());

        Mod::get()->setSavedValue<int>("deco", decoID + 1);
        m_cat->setDecoVisible(decoID != 0);
        m_cat->setDecoSpr(fmt::format("deco{}.png"_spr, decoID).c_str());

        Mod::get()->setSavedValue<int>("background", bgID + 1);
        m_cat->setBGVisible(bgID != 0);
        m_cat->setBGSpr(fmt::format("bg{}.png"_spr, bgID).c_str());
        m_cat->getBGLabel()->setVisible(bgID == 2);
    }), Anchor::BottomLeft, ccp(5, 5));

    return true;
}

ScrollLayer* CustomizeMenu::createScroll(Pages page) {
    auto items = m_designs[static_cast<int>(page)];

    auto scroll = ScrollLayer::create({ 295, 195 });
    scroll->m_contentLayer->setLayout(
        ColumnLayout::create()
        ->setAxisReverse(true)
        ->setAxisAlignment(AxisAlignment::End)
        ->setAutoGrowAxis(scroll->getContentHeight())
        ->setAutoScale(false)
        ->setPadding({0, 5, 0, 10})
    );

    auto title = Label::create(items.title, "bigFont.fnt");
    title->setScale(0.6);
    scroll->m_contentLayer->addChild(title);

    auto menu = CCMenu::create();
    menu->setLayout(
        RowLayout::create()
        ->setGap(15)
        ->setAutoScale(false)
        ->setGrowCrossAxis(true)
        ->setCrossAxisOverflow(true)
    );
    menu->setContentWidth(scroll->getContentWidth());
    scroll->m_contentLayer->addChild(menu);


    for(int i = 0; i < items.designs.size(); i++) {
        auto design = items.designs[i];

        auto bg = NineSlice::create("square02_small.png");
        bg->setOpacity(50);
        bg->setContentSize({ 75, 75 });
        menu->addChild(bg);

        auto sprName = fmt::format("cat{}_2.png"_spr, i + 1);
        if(m_page == Pages::Hats) sprName = fmt::format("hat{}.png"_spr, i);
        if(m_page == Pages::Decos) sprName = fmt::format("deco{}.png"_spr, i);
        if(m_page == Pages::BGs) {
            sprName = fmt::format("bg{}.png"_spr, i);
            if(i == 2) {
                auto input = TextInput::create(70, "Text", "gjFont39.fnt");
                input->setZOrder(10);
                input->setScale(0.725);
                input->setSkewY(-4);
                input->setSkewX(4);

                auto current = Mod::get()->getSavedValue<std::string>("text", "");
                if(!current.empty()) input->setString(current);
                input->getBGSprite()->setVisible(false);
                input->setTextColor(ccc4(255,0,0,255));
                input->setCallback([this](std::string text) {
                    Mod::get()->setSavedValue<std::string>("text", text);
                    m_cat->getBGLabel()->setText(text);
                });

                bg->addChildAtPosition(input, Anchor::TopRight, ccp(-30, -13));
            }
        }

        auto spr = CCSprite::createWithSpriteFrameName(sprName.c_str());
        auto btn = Button::createWithNode(spr, [this, i, design](auto* sender) {
            if(m_page == Pages::Cats) {
                Mod::get()->setSavedValue<int>("cat", i + 1);
                m_cat->setCatSpr(fmt::format("cat{}_2.png"_spr, i).c_str());
            }

            if(m_page == Pages::Hats) {
                Mod::get()->setSavedValue<int>("hat", i + 1);
                m_cat->setHatVisible(i != 0);
                m_cat->setHatSpr(fmt::format("hat{}.png"_spr, i).c_str());
            }

            if(m_page == Pages::Decos) {
                Mod::get()->setSavedValue<int>("deco", i + 1);
                m_cat->setDecoVisible(i != 0);
                m_cat->setDecoSpr(fmt::format("deco{}.png"_spr, i).c_str());
            }

            if(m_page == Pages::BGs) {
                Mod::get()->setSavedValue<int>("background", i + 1);
                m_cat->setBGVisible(i != 0);
                m_cat->setBGSpr(fmt::format("bg{}.png"_spr, i).c_str());
                m_cat->getBGLabel()->setVisible(i == 2);
            }
        });

        if(page != Pages::Cats) {
            auto defaultSpr = CCSprite::createWithSpriteFrameName("locked.png"_spr);
            defaultSpr->setZOrder(-1);
            btn->addChildAtPosition(defaultSpr, Anchor::Center);

            if(i == 0) spr->setVisible(false);
        }

        auto name = Label::create(design, "goldFont.fnt");
        name->setLimitLabelWidth(55, 0.5, 0.1);
        bg->addChildAtPosition(name, Anchor::Bottom, ccp(0, 15));

        bg->addChildAtPosition(btn, Anchor::Center);
    }

    menu->updateLayout();

    scroll->m_contentLayer->updateLayout();
    scroll->scrollToTop();

    return scroll;
}

void CustomizeMenu::rebuildScroll(Pages page) {
    if(auto scroll = m_mainLayer->getChildByType<ScrollLayer>()) scroll->removeFromParentAndCleanup(true);
    if(auto scrollbar = m_mainLayer->getChildByType<Scrollbar>()) scrollbar->removeFromParentAndCleanup(true);

    auto scroll = createScroll(page);
    scroll->setZOrder(1);
    m_mainLayer->addChildAtPosition(scroll, Anchor::Center, { 0, -13 });

    auto bar = Scrollbar::create(scroll);
    bar->setZOrder(1);
    m_mainLayer->addChildAtPosition(bar, Anchor::Center, { scroll->getContentWidth() / 2 - 5, -13 });
}