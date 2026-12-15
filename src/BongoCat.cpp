#include "BongoCat.hpp"
#include "CustomizeMenu.hpp"

BongoCat* BongoCat::create() {
	auto ret = new BongoCat();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}

	delete ret;
	return nullptr;
}

BongoCat* BongoCat::get() {
	return OverlayManager::get()->getChildByType<BongoCat>();
}

bool BongoCat::init() {
	if(!CCNode::init()) return false;

	if(auto cat = BongoCat::get()) cat->removeFromParentAndCleanup(true);

	auto winSize = CCDirector::sharedDirector()->getWinSize();
	m_tempWinSize = winSize;

	this->addEventListener(KeyboardInputEvent(), [this](KeyboardInputData& event) {
		// arrow keys for some reason all emit -1 along their normal code, so skipping these
		if(event.key == enumKeyCodes::KEY_Unknown) return;

		if(event.action == KeyboardInputData::Action::Press) bongo();
		if(event.action == KeyboardInputData::Action::Release) stopBongo();
	});
	
	m_count = Mod::get()->getSavedValue<int>("count", 0);
	m_pawMode = static_cast<Paw>(Mod::get()->getSavedValue<int>("pawMode", 0));

	auto scale = Mod::get()->getSavedValue<float>("scale", 1);
	auto posX = Mod::get()->getSavedValue<float>("posX", winSize.width - 45);
	auto posY = Mod::get()->getSavedValue<float>("posY", 45);
	auto flipX = Mod::get()->getSavedValue<bool>("isFlipped", false);

	auto bg = Mod::get()->getSavedValue<int>("bg", 1);
	auto font = Mod::get()->getSavedValue<int>("font", 0);

	this->setAnchorPoint({0.5, 0.5});
	this->setContentSize({80, 47});
	this->setID("Bongo Cat"_spr);

	this->setScale(scale);
	this->setPosition(posX, posY);

	checkScreenBounds();

	auto boxTexture = fmt::format("GJ_square{:02d}.png", bg);
	m_box = CCScale9Sprite::create(boxTexture.c_str());
	m_box->setContentSize({this->getContentWidth() * 2, 44});
	m_box->setScale(0.5);
	m_box->setID("box"_spr);
	this->addChildAtPosition(m_box, Anchor::Bottom);

	auto shadow = NineSlice::create("square02_small.png");
	shadow->setOpacity(100);
	shadow->setContentSize({m_box->getContentWidth() - 44, m_box->getContentHeight() - 14});
	shadow->setScale(0.5);
	shadow->setID("box-shadow"_spr);
	this->addChildAtPosition(shadow, Anchor::Bottom, {-8.25, 0});

	auto boxMenu = CCMenu::create();
	boxMenu->setContentSize(m_box->getScaledContentSize());
	boxMenu->setID("settings-menu"_spr);
	this->addChildAtPosition(boxMenu, Anchor::Bottom);

	auto settingsSpr = CCSprite::createWithSpriteFrameName("accountBtn_settings_001.png");
	settingsSpr->setScale(0.375);
	auto settingsBtn = Button::createWithNode(settingsSpr, [this](auto* sender) {
		if (CCDirector::sharedDirector()->getRunningScene()->getChildByType<CustomizeMenu>(0)) return;
		CustomizeMenu::create(this)->show();
	});
	boxMenu->addChildAtPosition(settingsBtn, Anchor::Center, {29.5, 0});

	auto fntFile = getFontFile(font);

	m_counter = Label::create(std::to_string(m_count), fntFile);
	m_counter->setLimitLabelSize({56, 15}, 0.5, 0.1);
	m_counter->setAnchorPoint({0, 0.45});
	m_counter->setID("counter"_spr);
	this->addChildAtPosition(m_counter, Anchor::BottomLeft, {4, 0});

	m_bgSpr = getBGSpr();
	m_bgSpr->setFlipX(flipX);
	m_bgSpr->setID("bg"_spr);
	this->addChildAtPosition(m_bgSpr, Anchor::Center);

	m_bgLabel = Label::create(Mod::get()->getSavedValue<std::string>("text", ""), "gjFont39.fnt");
	m_bgLabel->setLimitLabelWidth(45, 0.5, 0.001);
	m_bgLabel->setColor(ccc3(255, 0, 0));
	m_bgLabel->setID("bg-text"_spr);
	m_bgLabel->setSkewX(4);
	m_bgLabel->setSkewY(-4);
	m_bgLabel->setVisible(Mod::get()->getSavedValue("background", 1) == 3);
	this->addChildAtPosition(m_bgLabel, Anchor::TopRight, ccp(-32, 2));

	if(flipX) {
		auto newLayout = AnchorLayoutOptions::create();
		newLayout->setAnchor(Anchor::TopLeft);
		newLayout->setOffset(ccp(32, 2));
		m_bgLabel->setSkewX(-4);
		m_bgLabel->setSkewY(4);
		m_bgLabel->setLayoutOptions(newLayout);
	}

	m_catSpr = getCatSpr(Paw::Both);
	m_catSpr->setFlipX(flipX);
	m_catSpr->setID("cat"_spr);
	this->addChildAtPosition(m_catSpr, Anchor::Center);

	m_hatSpr = getHatSpr();
	m_hatSpr->setFlipX(flipX);
	m_hatSpr->setID("hat"_spr);
	this->addChildAtPosition(m_hatSpr, Anchor::Center);

	m_decoSpr = getDecoSpr();
	m_decoSpr->setFlipX(flipX);
	m_decoSpr->setID("deco"_spr);
	this->addChildAtPosition(m_decoSpr, Anchor::Center);


	OverlayManager::get()->addChild(this);
	
	return true;
}

CCSprite* BongoCat::getCatSpr(Paw paw) {
	auto cat = Mod::get()->getSavedValue<int>("cat", 1);

	auto spr = CCSprite::createWithSpriteFrameName(fmt::format("cat{}_{}.png"_spr, cat, static_cast<int>(paw) + 1).c_str());
	if(spr) return spr;

	// invalid cat ID, should never happen under normal circumstances 
	// but who knows someone might change their mod data manually
	Mod::get()->setSavedValue("cat", 1);
	return CCSprite::createWithSpriteFrameName(fmt::format("cat1_{}.png"_spr, static_cast<int>(paw) + 1).c_str());
}

CCSprite* BongoCat::getHatSpr() {
	auto hat = Mod::get()->getSavedValue<int>("hat", 1);

	auto spr = CCSprite::createWithSpriteFrameName(fmt::format("hat{}.png"_spr, hat - 1).c_str());
	if(spr) {
		if(hat == 1) spr->setVisible(false);
		return spr;
	}

	Mod::get()->setSavedValue("hat", 1);
	spr = CCSprite::createWithSpriteFrameName(fmt::format("hat0.png"_spr).c_str());
	spr->setVisible(false);
	return spr;
}

CCSprite* BongoCat::getDecoSpr() {
	auto deco = Mod::get()->getSavedValue<int>("deco", 1);

	auto spr = CCSprite::createWithSpriteFrameName(fmt::format("deco{}.png"_spr, deco - 1).c_str());
	if(spr) {
		if(deco == 1) spr->setVisible(false);
		return spr;
	}

	Mod::get()->setSavedValue("deco", 1);
	spr = CCSprite::createWithSpriteFrameName(fmt::format("deco0.png"_spr).c_str());
	spr->setVisible(false);
	return spr;
}

CCSprite* BongoCat::getBGSpr() {
	auto bg = Mod::get()->getSavedValue<int>("background", 1);

	auto spr = CCSprite::createWithSpriteFrameName(fmt::format("bg{}.png"_spr, bg - 1).c_str());
	if(spr) {
		if(bg == 1) spr->setVisible(false);
		return spr;
	}

	Mod::get()->setSavedValue("background", 1);
	spr = CCSprite::createWithSpriteFrameName(fmt::format("bg0.png"_spr).c_str());
	spr->setVisible(false);
	return spr;
}

CCSpriteFrame* BongoCat::getCatFrame(Paw paw) {
	auto cat = Mod::get()->getSavedValue<int>("cat", 1);
	return CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(fmt::format("cat{}_{}.png"_spr, cat, static_cast<int>(paw) + 1).c_str());
}


void BongoCat::bongo() {
	m_count++;

	m_counter->setString(std::to_string(m_count).c_str());
	Mod::get()->setSavedValue<int>("count", m_count);

	auto frame = m_alternatePaw ? getCatFrame(Paw::Left) : getCatFrame(Paw::Right);
	if(m_pawMode != Paw::Both) frame = getCatFrame(m_pawMode);
	m_catSpr->setDisplayFrame(frame);

	m_alternatePaw = !m_alternatePaw;

	if(m_count % 10000 == 0 && !Mod::get()->getSavedValue<bool>("disableParticles")) {
		auto particle = GameToolbox::particleFromString("40a0.25a1a0.39a-1a90a45a116a52a40a12a0a-180a0a10a0a10a2a1a0a360a1a1a0a1a0a1a1a1a1a1a0a360a0a1a1a1a0.890196a1a1a0a0a0a0.1a0.05a0a0a0a0a0a0a0a2a1a0a0a0a0a0a0a0a0a0a0a0a0a0a0a0a0a0a0;", nullptr, false);
		this->addChildAtPosition(particle, Anchor::Bottom);
	}

	auto id = Mod::get()->getSavedValue<int>("bongoSFX", 0);
	if(id != 0) {
		auto path = MusicDownloadManager::sharedState()->pathForSFX(id);
		FMODAudioEngine::sharedEngine()->playEffect(path);
	}
}

void BongoCat::stopBongo() {
	m_catSpr->setDisplayFrame(getCatFrame(Paw::Both));
}

void BongoCat::setCatSpr(const char* sprFrameName) {
	auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(sprFrameName);
	if(!frame) return;

	m_catSpr->setDisplayFrame(frame);
}

void BongoCat::setHatSpr(const char* sprFrameName) {
	auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(sprFrameName);
	if(!frame) return;

	m_hatSpr->setDisplayFrame(frame);
}

void BongoCat::setDecoSpr(const char* sprFrameName) {
	auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(sprFrameName);
	if(!frame) return;

	m_decoSpr->setDisplayFrame(frame);
}

void BongoCat::setBGSpr(const char* sprFrameName) {
	auto frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(sprFrameName);
	if(!frame) return;

	m_bgSpr->setDisplayFrame(frame);
}

std::string BongoCat::getFontFile(int font) {
    if (font == 60) return "goldFont.fnt";
    if (font == 61) return "chatFont.fnt";
    if (font > 0 && font < 60) return fmt::format("gjFont{:02d}.fnt", font);

    return "bigFont.fnt";
}

std::string BongoCat::getPawModeStr(Paw paw) {
	switch (paw) {
		case Paw::Left:
			return "Only Left";
		case Paw::Right:
			return "Only Right";
		default:
			return "Both";
    }
}

void BongoCat::setBoxVisible(bool visible) {
	this->getChildByID("box"_spr)->setVisible(visible);
	this->getChildByID("box-shadow"_spr)->setVisible(visible);
	this->getChildByID("settings-menu"_spr)->setVisible(visible);
	this->getChildByID("counter"_spr)->setVisible(visible);
}

// in an ideal world this would account for resizes from the window resize mod but i dont think its worth the effort 
void BongoCat::checkScreenBounds() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();
	auto pos = this->getPosition();

	if(winSize.width <= 0 || winSize.height <= 0) return;

	auto relX = std::clamp(pos.x / m_tempWinSize.width, 0.f, 1.f);
	auto relY = std::clamp(pos.y / m_tempWinSize.height, 0.f, 1.f);

	this->setPosition(relX * winSize.width, relY * winSize.height);

	m_tempWinSize = winSize;

	Mod::get()->setSavedValue<float>("posX", this->getPositionX());
    Mod::get()->setSavedValue<float>("posY", this->getPositionY());
}