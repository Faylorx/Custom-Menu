#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        CCSprite* sprite = nullptr;

        auto customPath = Mod::get()->getSettingValue<std::filesystem::path>("custom-image");
        if (!customPath.empty() && std::filesystem::exists(customPath)) {
            sprite = CCSprite::create(customPath.string().c_str());
        } else {
            sprite = CCSprite::create("logo.png"_spr);
        }

        if (sprite) {
            sprite->setPosition({winSize.width / 2, winSize.height / 2});
            auto s = sprite->getContentSize();
            sprite->setScaleX(winSize.width / s.width);
            sprite->setScaleY(winSize.height / s.height);
            sprite->setZOrder(-10);
            this->addChild(sprite);

            if (auto bg = this->getChildByID("background")) {
                bg->setVisible(false);
            }
        }

        return true;
    }
};
