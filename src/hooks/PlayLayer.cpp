#include <Geode/Geode.hpp>
#include "../BongoCat.hpp"
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PlayLayer) {
	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (!PlayLayer::init(level, dontCreateObjects)) return false;

		auto shouldHide = Mod::get()->getSavedValue<bool>("hideLevel");

		if (shouldHide) {
			if(auto cat = BongoCat::get()) {
				cat->setVisible(false);
			}
		}

		return true;
	}
};