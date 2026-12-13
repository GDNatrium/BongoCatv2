#include <Geode/Geode.hpp>
#include "../BongoCat.hpp"
#include <Geode/modify/CCTouchDispatcher.hpp>

using namespace geode::prelude;

class $modify(CCTouchDispatcher) {
    void touchesBegan(CCSet * touches, CCEvent * event) {
        CCTouchDispatcher::touchesBegan(touches, event);

        if(auto cat = BongoCat::get()) {
            cat->bongo();
        }
    }

    void touchesEnded(CCSet * touches, CCEvent * event) {
        CCTouchDispatcher::touchesEnded(touches, event);

        if(auto cat = BongoCat::get()) {
            cat->stopBongo();
        }
    }
};