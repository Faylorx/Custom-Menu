#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        bool enabled = mod->getSettingValue<bool>("enabled");
        std::string imagePath = mod->getSettingValue<std::string>("custom-image");

        if (enabled && !imagePath.empty()) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();

            auto myBg = CCSprite::create(imagePath.c_str());
            if (myBg) {
                myBg->setPosition(winSize / 2);
                float scale = std::max(
                    winSize.width / myBg->getContentSize().width,
                    winSize.height / myBg->getContentSize().height
                );
                myBg->setScale(scale);
                myBg->setZOrder(1);
                this->addChild(myBg);

                // Apagamos el fondo morado, bro
                CCObject* obj;
                CCARRAY_FOREACH(this->getChildren(), obj) {
                    if (auto spr = typeinfo_cast<CCSprite*>(obj)) {
                        auto size = spr->getContentSize();
                        if (size.width > 500 && size.height > 300) {
                            spr->setVisible(false);
                        }
                    }
                }
            }
        }

        return true;
    }
};
