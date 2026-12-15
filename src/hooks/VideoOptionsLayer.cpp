#ifndef GEODE_IS_IOS

#include <Geode/Geode.hpp>
#include "../BongoCat.hpp"
#include <Geode/modify/VideoOptionsLayer.hpp>

using namespace geode::prelude;

class $modify(VideoOptionsLayer) {
    void updateResolution(int resolution) {
        VideoOptionsLayer::updateResolution(resolution);

        if(auto cat = BongoCat::get()) {
            cat->checkScreenBounds();
        }
    }
};

#endif