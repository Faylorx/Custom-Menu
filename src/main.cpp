#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        bool enabled = mod->getSettingValue<bool>("enabled");
        std::string imagePath = mod->getSettingValue<std::string>("custom-image");

        if (enabled && !imagePath.empty() && std::filesystem::exists(imagePath)) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();

            auto myBg = CCSprite::create(imagePath.c_str());
            if (myBg) {
                myBg->setPosition(winSize / 2);
                float scale = std::max(
                    winSize.width / myBg->getContentSize().width,
                    winSize.height / myBg->getContentSize().height
                );
                myBg->setScale(scale);
                // Atras de todo, bro. Botones enfrente, bro
                myBg->setZOrder(-1);
                this->addChild(myBg);

                if (auto oldBg = this->getChildByID("background")) {
                    oldBg->setVisible(false);
                }
            }
        }

        return true;
    }
};
