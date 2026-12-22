#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        if (!Mod::get()->getSettingValue<bool>("enabled")) {
            return true;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        CCSprite* sprite = nullptr;

        auto customPathStr = Mod::get()->getSettingValue<std::string>("custom-image");
        if (!customPathStr.empty()) {
            std::filesystem::path customPath = customPathStr;
            if (std::filesystem::exists(customPath)) {
                sprite = CCSprite::create(customPath.string().c_str());
            }
        }
        if (!sprite) {
            sprite = CCSprite::create("logo.png"_spr);
        }
        if (!sprite) {
            sprite = CCSprite::create("logo.jpg"_spr);
        }
        if (!sprite) {
            sprite = CCSprite::create("logo.jpeg"_spr);
        }

        if (sprite) {
            sprite->setPosition({winSize.width / 2, winSize.height / 2});
            auto s = sprite->getContentSize();
            if (s.width > 0 && s.height > 0) {
                sprite->setScaleX(winSize.width / s.width);
                sprite->setScaleY(winSize.height / s.height);
            }
            sprite->setZOrder(100);
            this->addChild(sprite);

            if (auto bg = this->getChildByID("background")) {
                bg->setVisible(false);
            }
            for (auto child : this->getChildren()) {
                if (child != sprite) {
                    if (auto sp = typeinfo_cast<CCSprite*>(child)) {
                        if (sp->getContentSize().width > 300) {
                            sp->setVisible(false);
                        }
                    }
                }
            }
        }

        return true;
    }
};
