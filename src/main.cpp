#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        bool enabled = mod->getSettingValue<bool>("enabled");
        auto imagePath = mod->getSettingValue<std::filesystem::path>("custom-image");

        if (enabled && !imagePath.empty() && std::filesystem::exists(imagePath)) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();

            auto myBg = CCSprite::create(imagePath.string().c_str());
            if (myBg) {
                // Lo ponemos al centro, bro
                myBg->setPosition(winSize / 2);
                // Que cubra solo el fondo, bro, sin estirarse feo
                float scale = std::max(
                    winSize.width / myBg->getContentSize().width,
                    winSize.height / myBg->getContentSize().height
                );
                myBg->setScale(scale);
                // Atras de todo, bro. Los botones quedan enfrente, bro
                myBg->setZOrder(-1);
                this->addChild(myBg);

                // Tapamos el fondo morado original, bro
                if (auto oldBg = this->getChildByID("background")) {
                    oldBg->setVisible(false);
                }
            }
        }

        return true;
    }
};
