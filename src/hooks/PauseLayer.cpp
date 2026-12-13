#include <Geode/Geode.hpp>
#include "../BongoCat.hpp"
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(PauseLayer) {
	void onEdit(CCObject * sender) {
		PauseLayer::onEdit(sender);

		if(auto cat = BongoCat::get()) {
			cat->setVisible(true);
		}
	}

	void onQuit(CCObject* sender) {
		PauseLayer::onQuit(sender);

		if(auto cat = BongoCat::get()) {
			cat->setVisible(true);
		}
	}
};