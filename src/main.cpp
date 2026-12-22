#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto path = Mod::get()->getConfigDir() / "custom_menu.png";
        if (std::filesystem::exists(path)) {
            if (auto bg = this->getChildByID("background")) {
                bg->setVisible(false);
            }
            auto sprite = CCSprite::create(path.string().c_str());
            if (sprite) {
                auto size = CCDirector::sharedDirector()->getWinSize();
                sprite->setPosition({size.width / 2, size.height / 2});
                auto sprSize = sprite->getContentSize();
                sprite->setScaleX(size.width / sprSize.width);
                sprite->setScaleY(size.height / sprSize.height);
                sprite->setZOrder(-10);
                this->addChild(sprite);
            }
        }
        return true;
    }
};
