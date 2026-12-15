#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class BongoCat : public CCNode {
public:
	enum class Paw {
		Both = 0,
		Left = 1,
		Right = 2
	};

	static BongoCat* create();
	static BongoCat* get();

	void checkScreenBounds();

	static std::string getFontFile(int font);
	static std::string getPawModeStr(Paw paw);

	void bongo();
	void stopBongo();

	void setCatSpr(const char* sprFrameName);
	void setHatSpr(const char* sprFrameName);
	void setDecoSpr(const char* sprFrameName);
	void setBGSpr(const char* sprFrameName);

	CCSprite* getCat() { return m_catSpr; };
	CCSprite* getHat() { return m_hatSpr; };
	CCSprite* getDeco() { return m_decoSpr; };
	CCSprite* getBG() { return m_bgSpr; };
	Label* getBGLabel() { return m_bgLabel; };
	CCScale9Sprite* getBox() { return m_box; };
	Label* getCounter() { return m_counter; };

	void setHatVisible(bool visible) { m_hatSpr->setVisible(visible); };
	void setDecoVisible(bool visible) { m_decoSpr->setVisible(visible); };
	void setBGVisible(bool visible) { m_bgSpr->setVisible(visible); };
	void setBoxVisible(bool visible);

	void setPawMode(Paw paw) { m_pawMode = paw; };

protected:
	bool init();

	CCSprite* getCatSpr(Paw paw);
	CCSprite* getHatSpr();
	CCSprite* getDecoSpr();
	CCSprite* getBGSpr();
	CCSpriteFrame* getCatFrame(Paw paw);

private:
	int m_count;

	Paw m_pawMode;
	bool m_alternatePaw;

	CCScale9Sprite* m_box;
	Label* m_counter;

	CCSprite* m_catSpr;
	CCSprite* m_hatSpr;
	CCSprite* m_decoSpr;
	CCSprite* m_bgSpr;
	Label* m_bgLabel;

	CCSize m_tempWinSize;
};